#include "util/Settings.h"

#include "util/ScopedFileLock.h"

#include <shlobj.h> // SHGetKnownFolderPath, FOLDERID_*

#include <cerrno>
#include <cmath>
#include <cstring>
#include <cwchar>
#include <filesystem>
#include <map>
#include <string_view>
#include <vector>

// Always the error_code overloads below: the throwing ones would turn an
// ordinary "the file is not there" into an exception on paths that have to
// degrade quietly (a save at teardown has no UI left to report through).
namespace fs = std::filesystem;

namespace {

constexpr PCWSTR kWindowSection = L"window";
constexpr PCWSTR kSyncSection = L"sync";
constexpr PCWSTR kDefaultsSection = L"defaults";
constexpr PCWSTR kMruFilesSection = L"mru-files";
constexpr PCWSTR kMruPairsSection = L"mru-pairs";
constexpr PCWSTR kSyncPointsSection = L"sync-points";
constexpr PCWSTR kSynctexSection = L"synctex";
constexpr PCWSTR kFindSection = L"find";

// A sane virtual-desktop bound for the saved placement. Extremes from a
// corrupted or hand-edited file must not overflow the rectangle arithmetic into
// a placement that is nonsense rather than merely wrong.
constexpr int kCoordLimit = 1'000'000;

// GetFullPathNameW and not fs::absolute/canonical, same rationale as the other
// sanctioned site (see CLAUDE.md conventions): lexical, collapses "..", unifies
// separators, and never touches the disk - Normalize must not stat anything.
// Too long or unresolvable: returned as-is, the same degradation every caller
// of the MainWindow twin accepts.
std::wstring RootedPath(const std::wstring& path) {
    wchar_t buffer[1024];
    const DWORD n = GetFullPathNameW(path.c_str(), ARRAYSIZE(buffer), buffer, nullptr);
    return (n == 0 || n >= ARRAYSIZE(buffer)) ? path : std::wstring(buffer, n);
}

// ------------------------------------------------------- list merge (Save)

// Paths compare case-insensitively, as everywhere else the app keys on one.
bool SamePath(const std::wstring& a, const std::wstring& b) {
    return lstrcmpiW(a.c_str(), b.c_str()) == 0;
}
bool SameKey(const std::wstring& a, const std::wstring& b) { return SamePath(a, b); }
// Both tuple-keyed lists key on the SAME thing: one path per slot, the centre
// included (it is empty in a two-pane entry, which then only matches another
// two-pane one - a pair and a trio over the same outer documents are different
// arrangements and must not collapse into each other).
bool SameKey(const PerPane<std::wstring>& a, const PerPane<std::wstring>& b) {
    for (size_t i = 0; i < a.size(); ++i)
        if (!SamePath(a[i], b[i]))
            return false;
    return true;
}
bool SameKey(const MruSession& a, const MruSession& b) { return SameKey(a.path, b.path); }
bool SameKey(const SavedSyncPoints& a, const SavedSyncPoints& b) {
    return SameKey(a.path, b.path);
}
// Payload = everything that is not the key. Only the sync-point memory has
// one; for the two MRU lists the entry IS its key, so they never differ.
bool SamePayload(const std::wstring&, const std::wstring&) { return true; }
bool SamePayload(const MruSession&, const MruSession&) { return true; }
bool SamePayload(const SavedSyncPoints& a, const SavedSyncPoints& b) {
    return a.hadAuto == b.hadAuto && a.manual == b.manual;
}

template <typename T> const T* FindByKey(const std::vector<T>& v, const T& wanted) {
    for (const T& e : v)
        if (SameKey(e, wanted))
            return &e;
    return nullptr;
}

// `mine` and what the file holds, three-way merged against `base` (the lists
// this process last agreed with the file), keyed, capped, most-recent-first.
//
// The baseline is what makes it a MERGE and not a union. It classifies every
// entry on either side:
//   - in mine, not in base       -> MY addition (this window recorded it)
//   - in theirs, not in base     -> THEIR addition (another window did)
//   - in base, missing from mine -> MY removal: never taken back from theirs
//   - in base, missing from theirs, and mine still holds it UNCHANGED (same
//     payload as the baseline) -> THEIR removal: dropped here too. Without this
//     rule a Clear the Recent Lists, an MRU entry dropped for a missing file or
//     an emptied sync map ("FORGET the session") done in one window would be
//     resurrected by any sibling that merely loaded the same lists earlier and
//     closes later. If mine DID change that entry, my edit wins over their
//     deletion, the same tie-break as below.
//   - on both sides -> MY payload, except where mine still equals the baseline
//     and theirs differs: then I never touched it and whoever did keeps the
//     edit. Nothing here has a timestamp, so that is as close to "newest wins"
//     as the format gets.
//
// ORDER matters because the cap is 9 and any live MRU sits at it: additions
// (mine, then theirs) come FIRST and only then the entries everybody already
// had, in mine's order. Appending theirs after all of mine would let a window
// that never touched its full list evict, at the cap, the very entries the
// other window just recorded - the sync points it placed, the document it just
// opened - which is the one loss the merge exists to prevent.
//
// `theirsKnown` = the file was really read: a missing or unreadable file yields
// EMPTY lists, and treating that as "they removed everything" would wipe this
// window's lists on the very first save of a fresh profile.
template <typename T>
std::vector<T> MergeList(const std::vector<T>& mine, const std::vector<T>& theirs,
                         const std::vector<T>& base, bool theirsKnown) {
    std::vector<T> additions;
    std::vector<T> common;
    for (const T& entry : mine) {
        const T* wasMine = FindByKey(base, entry);
        const T* theirEntry = FindByKey(theirs, entry);
        if (!wasMine) {
            additions.push_back(entry); // my addition
            continue;
        }
        const bool untouched = SamePayload(entry, *wasMine);
        if (!theirEntry) {
            if (theirsKnown && untouched)
                continue; // their removal of an entry I never changed
            common.push_back(entry);
            continue;
        }
        common.push_back(untouched && !SamePayload(*theirEntry, *wasMine) ? *theirEntry
                                                                            : entry);
    }
    for (const T& entry : theirs) {
        if (FindByKey(mine, entry) || FindByKey(base, entry))
            continue; // already mine, or mine because I dropped it
        additions.push_back(entry); // their addition
    }
    // For the payload-less lists ORDER is the only edit there is: re-opening
    // an old entry moves it to the head. If this window did nothing to the
    // common entries - they stand in exactly the order the baseline had them -
    // then any difference in the FILE's order is the other window's doing and
    // is adopted; a window that did reorder keeps its own order, the same
    // "untouched side yields" rule as the payload above.
    if (!common.empty()) {
        std::vector<const T*> baseOrder;
        for (const T& b : base)
            if (FindByKey(common, b))
                baseOrder.push_back(&b);
        bool untouchedOrder = baseOrder.size() == common.size();
        for (size_t i = 0; untouchedOrder && i < common.size(); ++i)
            untouchedOrder = SameKey(common[i], *baseOrder[i]);
        if (untouchedOrder) {
            std::vector<T> reordered;
            for (const T& t : theirs)
                if (const T* c = FindByKey(common, t))
                    reordered.push_back(*c);
            for (T& c : common) // common entries the file no longer orders (kept: mine changed)
                if (!FindByKey(theirs, c))
                    reordered.push_back(std::move(c));
            common = std::move(reordered);
        }
    }
    std::vector<T> out = std::move(additions);
    for (T& entry : common)
        out.push_back(std::move(entry));
    if (out.size() > kMruMaxEntries)
        out.resize(kMruMaxEntries);
    return out;
}

// --------------------------------------------------------------- locations

// Dynamically sized: an environment value longer than a fixed buffer must NOT
// read as absent. A silently ignored PSV_SETTINGS_DIR would send a test suite
// at the user's REAL settings.ini, which is exactly how their MRU lists once
// got wiped.
std::wstring EnvVar(PCWSTR name) {
    const DWORD size = GetEnvironmentVariableW(name, nullptr, 0);
    if (size == 0)
        return {}; // unset: the caller decides what that means
    std::wstring value(size, L'\0');
    const DWORD len = GetEnvironmentVariableW(name, value.data(), size);
    if (len == 0 || len >= size)
        return {};
    value.resize(len);
    return value;
}

// Reports whether the directory EXISTS afterwards: a failed creation must
// surface as "no settings directory", never as a path nothing can be written
// to. create_directory, NOT create_directories: the parent is either the
// account's profile or a directory the tester named, and silently building a
// tree under a mistyped one is worse than failing closed.
bool EnsureDirectory(const std::wstring& path) {
    std::error_code ec;
    return fs::create_directory(path, ec) || fs::is_directory(path, ec);
}

// The account's real profile folder, resolved through the shell rather than
// the APPDATA/LOCALAPPDATA environment variables: those are process-local (a
// parent process can point them anywhere) while the known folder follows the
// account's actual, possibly redirected, profile.
std::wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR raw = nullptr;
    if (FAILED(SHGetKnownFolderPath(id, KF_FLAG_CREATE, nullptr, &raw)))
        return {};
    std::wstring path = raw ? raw : L"";
    CoTaskMemFree(raw);
    return path;
}

std::wstring SettingsPath() {
    const std::wstring dir = SettingsDirectory();
    return dir.empty() ? std::wstring() : dir + L"\\settings.ini";
}

// The writer lock for the settings FILE lives beside the file itself: that is
// the resource it guards, and two copies pointed at different directories
// write different files and must not contend. (The HKCU shell verbs are the
// opposite case - one resource per user, wherever the settings live - and use
// UserLockDirectory() instead.)
std::wstring SettingsLockPath() {
    const std::wstring dir = SettingsDirectory();
    return dir.empty() ? std::wstring() : dir + L"\\settings.lock";
}

// -------------------------------------------------------------- INI model

using IniSection = std::map<std::wstring, std::wstring>;
using IniData = std::map<std::wstring, IniSection>;

// Case-insensitive on ASCII, like the profile APIs this replaced (every
// section and key name in this file is an ASCII literal).
std::wstring FoldKey(const std::wstring& s) {
    std::wstring out = s;
    for (wchar_t& c : out)
        if (c >= L'A' && c <= L'Z')
            c = static_cast<wchar_t>(c - L'A' + L'a');
    return out;
}

// Spaces and tabs ONLY, which is also why the search set is spelled out rather
// than left to iswspace: that one is locale-dependent and would eat vertical
// tabs and form feeds the profile API kept.
std::wstring TrimAscii(std::wstring_view s) {
    constexpr std::wstring_view kBlank = L" \t";
    const size_t begin = s.find_first_not_of(kBlank);
    return begin == std::wstring_view::npos
               ? std::wstring()
               : std::wstring(s.substr(begin, s.find_last_not_of(kBlank) - begin + 1));
}

// Reads the shape GetPrivateProfileString wrote, so every settings.ini this
// app has ever produced loads unchanged: ';' comments, [sections], key=value,
// values trimmed of spaces and tabs and unwrapped from ONE matched pair of
// quotes, first occurrence of a key wins.
// It is NOT a bit-exact reimplementation of the profile API, and only files
// the app itself wrote are guaranteed identical. Known differences on
// hand-edited input: repeated [sections] merge here (the API looks in the
// first one), a UTF-16BE file is not recognized (the API did not read it
// either - it came out as mojibake), the section name ends at the FIRST ']',
// and only spaces and tabs count as surrounding whitespace.
IniData ParseIni(const std::wstring& text) {
    IniData data;
    IniSection* current = nullptr;
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t end = text.find_first_of(L"\r\n", pos);
        if (end == std::wstring::npos)
            end = text.size();
        const std::wstring line = TrimAscii(std::wstring_view(text).substr(pos, end - pos));
        pos = end + 1;
        if (line.empty() || line.front() == L';')
            continue;
        if (line.front() == L'[') {
            const size_t close = line.find(L']');
            if (close != std::wstring::npos)
                current = &data[FoldKey(TrimAscii(line.substr(1, close - 1)))];
            continue;
        }
        const size_t eq = line.find(L'=');
        if (eq == std::wstring::npos || !current)
            continue;
        std::wstring key = FoldKey(TrimAscii(line.substr(0, eq)));
        std::wstring value = TrimAscii(line.substr(eq + 1));
        if (value.size() >= 2 && (value.front() == L'"' || value.front() == L'\'') &&
            value.back() == value.front())
            value = value.substr(1, value.size() - 2);
        if (!key.empty())
            current->emplace(std::move(key), std::move(value)); // emplace: first wins
    }
    return data;
}

const std::wstring* Find(const IniData& ini, PCWSTR section, const std::wstring& key) {
    const auto s = ini.find(FoldKey(section));
    if (s == ini.end())
        return nullptr;
    const auto k = s->second.find(FoldKey(key));
    return k == s->second.end() ? nullptr : &k->second;
}

std::wstring ReadString(const IniData& ini, PCWSTR section, const std::wstring& key) {
    const std::wstring* value = Find(ini, section, key);
    return value ? *value : std::wstring();
}

int ReadInt(const IniData& ini, PCWSTR section, const std::wstring& key, int fallback) {
    const std::wstring* value = Find(ini, section, key);
    if (!value || value->empty())
        return fallback;
    wchar_t* end = nullptr;
    errno = 0;
    const long parsed = std::wcstol(value->c_str(), &end, 10);
    // Digits followed by junk keep the digits (GetPrivateProfileIntW's
    // documented behaviour); a value with no digits at all falls back to the
    // default instead of reading as 0, which is what the profile API did.
    // Out of range falls back too, rather than SATURATING at LONG_MAX: a
    // saturated coordinate is a plausible-looking number that then overflows
    // the arithmetic reconstructing the window rectangle.
    if (end == value->c_str() || errno == ERANGE ||
        parsed != static_cast<long>(static_cast<int>(parsed)))
        return fallback;
    return static_cast<int>(parsed);
}

float ReadFloat(const IniData& ini, PCWSTR section, const std::wstring& key, float fallback) {
    const std::wstring* value = Find(ini, section, key);
    if (!value || value->empty())
        return fallback;
    wchar_t* end = nullptr;
    const float parsed = std::wcstof(value->c_str(), &end);
    // wcstof parses "nan"/"inf", and NaN slides through std::clamp and every
    // range guard downstream (the unclamped zoom/scroll readers would poison
    // the layout): a hand-edited value must fall back here, centrally.
    return end != value->c_str() && std::isfinite(parsed) ? parsed : fallback;
}

// Builds the WHOLE file in memory, sections in insertion order. A key that
// should not exist is simply never written - the previous in-place writer had
// to delete keys one by one, and every one of those deletes was an unchecked
// call that could half-succeed.
class IniWriter {
public:
    void Set(PCWSTR section, const std::wstring& key, const std::wstring& value) {
        Section(section).push_back({key, Sanitize(value)});
    }
    void SetInt(PCWSTR section, const std::wstring& key, int value) {
        Set(section, key, std::to_wstring(value));
    }
    void SetBool(PCWSTR section, const std::wstring& key, bool value) {
        SetInt(section, key, value ? 1 : 0);
    }
    void SetFloat(PCWSTR section, const std::wstring& key, float value) {
        wchar_t buffer[64];
        swprintf_s(buffer, L"%.4f", value);
        Set(section, key, buffer);
    }
    std::wstring Text() const {
        std::wstring out;
        for (const auto& section : m_sections) {
            if (section.second.empty())
                continue; // an empty section is an absent section
            out += L"[" + section.first + L"]\r\n";
            for (const auto& entry : section.second)
                out += entry.first + L"=" + entry.second + L"\r\n";
        }
        return out;
    }

private:
    using Entries = std::vector<std::pair<std::wstring, std::wstring>>;

    Entries& Section(PCWSTR name) {
        for (auto& section : m_sections)
            if (section.first == name)
                return section.second;
        m_sections.push_back({name, {}});
        return m_sections.back().second;
    }
    // A value can never contain a line break: it would inject a line into the
    // file. Paths cannot hold one and the SyncTeX template is a single-line
    // edit box, so this keeps the file well formed BY CONSTRUCTION rather
    // than by luck about what the inputs happen to allow.
    static std::wstring Sanitize(std::wstring value) {
        std::erase_if(value, [](wchar_t c) { return c < L' ' && c != L'\t'; });
        return value;
    }

    std::vector<std::pair<std::wstring, Entries>> m_sections;
};

// --------------------------------------------------------------- file I/O

// Shared by the reader and the writer, in bytes.
constexpr size_t kMaxSettingsBytes = 8u << 20;

// The whole file through ONE handle. Load must see a single coherent
// snapshot, and dozens of independent GetPrivateProfile* calls do not promise
// one: each is coherent alone, but a writer replacing the file between two of
// them hands back a HYBRID (a paneCount from the old file, its splitter ratios
// from the new one), which the next SaveSession would then make permanent.
// FILE_SHARE_DELETE so this read never blocks a concurrent atomic swap - the
// handle keeps referring to the file it opened, whatever happens to the name.
std::wstring ReadWholeFile(const std::wstring& path) {
    const HANDLE handle =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
        return {};
    std::string bytes;
    LARGE_INTEGER size{};
    // A settings.ini is a few KB; whatever else may be sitting under that name
    // must not be slurped into memory wholesale. ONE ceiling shared with the
    // writer, in BYTES, so the largest file that can be written is never one
    // the reader then refuses.
    if (GetFileSizeEx(handle, &size) && size.QuadPart > 0 &&
        size.QuadPart <= static_cast<LONGLONG>(kMaxSettingsBytes)) {
        bytes.resize(static_cast<size_t>(size.QuadPart));
        size_t done = 0;
        while (done < bytes.size()) {
            DWORD read = 0;
            if (!ReadFile(handle, bytes.data() + done, static_cast<DWORD>(bytes.size() - done),
                          &read, nullptr) ||
                read == 0) {
                bytes.clear(); // a partial read is not a settings file
                break;
            }
            done += read;
        }
    }
    CloseHandle(handle);
    const auto byteAt = [&bytes](size_t i) { return static_cast<unsigned char>(bytes[i]); };
    if (bytes.size() >= 2 && byteAt(0) == 0xFF && byteAt(1) == 0xFE) {
        const size_t payload = bytes.size() - 2;
        if (payload % sizeof(wchar_t) != 0)
            return {}; // a truncated code unit: not a settings file this app wrote
        std::wstring text(payload / sizeof(wchar_t), L'\0');
        std::memcpy(text.data(), bytes.data() + 2, payload); // copied, not reinterpreted
        return text;
    }
    // BOM-less: an ANSI file from a build before the BOM seeding, or an
    // editor that re-saved it as UTF-8 (which used to turn every accented
    // path into mojibake, since the profile APIs read it as ANSI).
    UINT codePage = CP_ACP;
    size_t offset = 0;
    if (bytes.size() >= 3 && byteAt(0) == 0xEF && byteAt(1) == 0xBB && byteAt(2) == 0xBF) {
        codePage = CP_UTF8;
        offset = 3;
    }
    if (bytes.size() <= offset)
        return {};
    const int chars = MultiByteToWideChar(codePage, 0, bytes.data() + offset,
                                          static_cast<int>(bytes.size() - offset), nullptr, 0);
    if (chars <= 0)
        return {};
    std::wstring text(static_cast<size_t>(chars), L'\0');
    MultiByteToWideChar(codePage, 0, bytes.data() + offset,
                        static_cast<int>(bytes.size() - offset), text.data(), chars);
    return text;
}

// Highest counter a temp name can carry. It bounds the names CreateUniqueTemp
// tries AND the ones the sweep below reconstructs, which is what lets the two
// agree without a grammar to describe them.
constexpr unsigned long kMaxTempCounter = 63;

// A temp file with a name nothing else can hold: CREATE_NEW never opens an
// existing file, so a crashed save's leftover - or a REUSED process id - can
// be neither modified nor promoted over the real settings.
//
// SECURITY MODEL, stated because the promotion below depends on it: the
// settings DIRECTORY is the boundary, not the file. This temp is created with
// default security, so it carries the directory's inherited DACL, and the
// rename does not bring the old file's own descriptor across. A per-file DACL
// or per-file EFS state that somebody set BY HAND therefore does NOT survive a
// save. That is a deliberate choice, not an oversight:
//   - the app never sets either one; both are external actions on a file it
//     rewrites on every exit;
//   - the policy DELIBERATELY trusts every principal the directory lets create
//     files, and does not try to be stricter per file. (Windows does keep
//     FILE_ADD_FILE, the target's DELETE and the parent's FILE_DELETE_CHILD
//     separate, so a creator is not automatically able to replace a protected
//     file - the point is that this app does not attempt that distinction.)
//   - Microsoft's own EFS guidance is to encrypt the FOLDER precisely because
//     rename-based saves are how applications write files.
// The consequence is worth naming: settings are TRUSTED input ([synctex]
// inverse becomes a command line), so whoever can write settings.ini can run
// code as the user. Protecting the directory works and is inherited by every
// replacement; protecting only the file does not.
HANDLE CreateUniqueTemp(const std::wstring& base, std::wstring& path) {
    for (unsigned long n = 0; n <= kMaxTempCounter; ++n) {
        std::wstring candidate = base + L"." + std::to_wstring(GetCurrentProcessId()) + L"." +
                                 std::to_wstring(n) + L".tmp";
        const HANDLE handle = CreateFileW(candidate.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                          FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle != INVALID_HANDLE_VALUE) {
            path = std::move(candidate);
            return handle;
        }
        if (GetLastError() != ERROR_FILE_EXISTS)
            break; // not a name clash: creation genuinely failed
    }
    return INVALID_HANDLE_VALUE;
}

// Every step checked, exact byte counts required, flushed before the caller
// closes: a disk-full or I/O failure must never leave a truncated temp that
// the promotion below would then swap over a perfectly good settings.ini.
bool WriteWholeFile(HANDLE handle, const std::wstring& text) {
    const WORD bom = 0xFEFF; // UTF-16LE, so Unicode paths round-trip
    // Divided, not multiplied: the product could in principle wrap past the
    // comparison before the cast below narrows it.
    if (text.size() > (kMaxSettingsBytes - sizeof(bom)) / sizeof(wchar_t))
        return false; // the reader's ceiling, BOM included; also keeps the cast exact
    DWORD written = 0;
    if (!WriteFile(handle, &bom, sizeof(bom), &written, nullptr) || written != sizeof(bom))
        return false;
    const DWORD bytes = static_cast<DWORD>(text.size() * sizeof(wchar_t));
    written = 0;
    if (!WriteFile(handle, text.data(), bytes, &written, nullptr) || written != bytes)
        return false;
    return FlushFileBuffers(handle) != FALSE;
}

// Leftovers from a crashed save hold document and MRU paths and would otherwise
// linger forever. Only THIS process's own temps are swept, and by RECONSTRUCTING
// the names a save can produce instead of matching what is on disk: no name
// grammar to write, no wildcard handed to the filesystem (the API's trailing
// ".*" matches a user's own settings.ini.something, and settings.ini itself
// through 8.3 aliasing), and no clock deciding when a file somebody else wrote
// has been abandoned. A live process cannot share our id, so each of these
// names belongs to us or to a dead run: there is no writer to race, and the
// "wait an hour before touching a foreign temp" rule that guarded that race is
// gone with the reason for it.
// The cost, stated: a temp left by a run whose id is never reused stays for
// good. It is inert litter holding what settings.ini already holds.
void SweepOwnTemps(const std::wstring& target) {
    // Nothing is swept while the canonical file is ABSENT. In that state a
    // retained temp can be the only complete copy of the settings left (see
    // PromoteFile), and litter a user can rename by hand beats deleting the
    // last snapshot. The protection lasts exactly that long: once any run
    // recreates settings.ini (from defaults, if that is all it had), the temp
    // is ordinary residue again. It is short-lived forensic residue, not a
    // durable recovery slot.
    std::error_code ec;
    if (!fs::exists(target, ec))
        return;
    const std::wstring stem = target + L"." + std::to_wstring(GetCurrentProcessId()) + L".";
    for (unsigned long n = 0; n <= kMaxTempCounter; ++n)
        fs::remove(stem + std::to_wstring(n) + L".tmp", ec);
}

// Swaps the finished temp in with ONE same-volume namespace rename.
// Deliberately not ReplaceFileW: that call exists to carry the target's
// descriptor, attributes and streams onto the replacement - which the security
// model above declares out of scope - and in exchange it has two documented
// PARTIAL failure states in which the canonical name is left deleted, or
// renamed to something else. A rename has neither: on the local NTFS volume
// this file lives on, settings.ini resolves either to the old file or to the
// new one, never to nothing. (That is the proven property here, and the reason
// the source and the target are always siblings and no cross-volume copy flag
// is passed; the API does not promise rollback or power-loss semantics for
// every redirected or third-party provider.) Everything that used to exist to
// survive ReplaceFileW's partial states - a backup sibling, its recovery on
// the next start, its own cleanup rules - is gone with them.
bool PromoteFile(const std::wstring& temp, const std::wstring& target) {
    if (MoveFileExW(temp.c_str(), target.c_str(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    // The orphan is dropped only with the previous file VERIFIED in place. On
    // a local volume a failed rename cannot have removed the target, but that
    // is a property of the filesystem, not a promise of the API: on a provider
    // where it did, this temp would be the only complete copy left, so it is
    // kept (and the sweep leaves it alone while the canonical name is absent).
    // It is deliberately NOT adopted automatically on the next start: a temp
    // that a crash truncated mid-write is indistinguishable from a complete
    // one without a second file state to mark it, and silently loading half a
    // settings file is worse than starting from defaults. That case degrades
    // to manual rescue - rename it - and is documented as such.
    std::error_code ec;
    if (fs::exists(target, ec))
        fs::remove(temp, ec);
    return false;
}

// ------------------------------------------------------------- pane slots

PaneSettings LoadPane(const IniData& ini, PCWSTR section) {
    PaneSettings pane;
    pane.path = ReadString(ini, section, L"path");
    pane.zoom = ReadFloat(ini, section, L"zoom", 1.0f);
    pane.scrollX = ReadFloat(ini, section, L"scrollX", 0);
    pane.scrollY = ReadFloat(ini, section, L"scrollY", 0);
    pane.zoomMode = ReadInt(ini, section, L"zoomMode", 2); // range: AppSettings::Normalize
    return pane;
}

void SavePane(IniWriter& ini, PCWSTR section, const PaneSettings& pane) {
    ini.Set(section, L"path", pane.path);
    ini.SetFloat(section, L"zoom", pane.zoom);
    ini.SetFloat(section, L"scrollX", pane.scrollX);
    ini.SetFloat(section, L"scrollY", pane.scrollY);
    ini.SetInt(section, L"zoomMode", pane.zoomMode);
}

} // namespace

std::wstring SettingsDirectory() {
    // Test isolation hook: E2E suites point this at a scratch directory so
    // they can never wipe or overwrite the user's real settings.ini (which
    // has happened: a suite window plus a concurrent user launch empties the
    // MRU lists the user then persists on close). Set but unusable FAILS
    // CLOSED - falling back to the real profile would defeat the sandbox.
    const std::wstring sandbox = EnvVar(L"PSV_SETTINGS_DIR");
    if (!sandbox.empty())
        return EnsureDirectory(sandbox) ? sandbox : std::wstring();
    std::wstring roaming = KnownFolder(FOLDERID_RoamingAppData);
    if (roaming.empty())
        roaming = EnvVar(L"APPDATA"); // only if the shell cannot answer
    if (roaming.empty())
        return {};
    const std::wstring dir = roaming + L"\\PdfSideViewer";
    return EnsureDirectory(dir) ? dir : std::wstring();
}

std::wstring UserLockDirectory() {
    // Canonical, override-INDEPENDENT and local. What it guards (the HKCU
    // shell verbs) is one resource per USER wherever the settings happen to
    // live, so two copies running with different PSV_SETTINGS_DIR or APPDATA
    // values must still meet on the same lock file - a lock whose identity
    // moves with process-local environment protects nothing. Local rather
    // than roaming app data because roaming is the one that is redirected on
    // purpose; local app data can be redirected too, so this REDUCES the odds
    // of a network path under the lock, it does not remove them.
    const std::wstring local = KnownFolder(FOLDERID_LocalAppData);
    if (local.empty())
        return {};
    const std::wstring dir = local + L"\\PdfSideViewer";
    return EnsureDirectory(dir) ? dir : std::wstring();
}

void AppSettings::Normalize() {
    if (!hasPlacement) {
        normalRect = {}; // no placement, no rectangle: never carried, never written
    } else {
        // Widened BEFORE anything is subtracted: the edges are LONG and their
        // difference is not representable for every pair the caller may hold.
        const long long left = std::clamp<long long>(normalRect.left, -kCoordLimit, kCoordLimit);
        const long long top = std::clamp<long long>(normalRect.top, -kCoordLimit, kCoordLimit);
        // Bounded as a width and a height rather than as edges, which is also
        // the shape the file stores (x/y/w/h).
        const long long w = std::clamp<long long>(
            static_cast<long long>(normalRect.right) - normalRect.left, 0, kCoordLimit);
        const long long h = std::clamp<long long>(
            static_cast<long long>(normalRect.bottom) - normalRect.top, 0, kCoordLimit);
        normalRect = {static_cast<LONG>(left), static_cast<LONG>(top),
                      static_cast<LONG>(left + w), static_cast<LONG>(top + h)};
    }
    splitRatio = std::clamp(splitRatio, 0.1f, 0.9f);
    splitRatio3Left = std::clamp(splitRatio3Left, 0.1f, 0.8f);
    splitRatio3Center = std::clamp(splitRatio3Center, 0.1f, 0.8f);
    // Two shares must leave room for the third; a pair that does not falls back
    // to equal thirds rather than collapsing a pane.
    if (splitRatio3Left + splitRatio3Center > 0.9f) {
        splitRatio3Left = 1.0f / 3.0f;
        splitRatio3Center = 1.0f / 3.0f;
    }
    paneCount = std::clamp(paneCount, 2, kPaneSlots);
    if (dpi == 0)
        dpi = 96; // zero is not a DPI: everything divides by it
    scrollMode = std::clamp(scrollMode, 0, 1);
    wheelLines = std::clamp(wheelLines, 0, 100);
    outlineWidth = std::clamp(outlineWidth, 120, 600);
    toolbarText = std::clamp(toolbarText, 0, 2);
    defPaneCount = std::clamp(defPaneCount, 2, kPaneSlots);
    defScrollMode = std::clamp(defScrollMode, 0, 1);
    defZoomMode = std::clamp(defZoomMode, 0, 2);
    if (language.empty())
        language = L"en";
    if (synctexInverse.empty())
        synctexInverse = kDefaultSynctexInverse; // cleared in the dialog = back to the default
    for (PaneSettings& pane : panes)
        pane.zoomMode = std::clamp(pane.zoomMode, 0, 2);
    // Both MRU lists and the sync-point memory cap at the digit mnemonics, so
    // the cap belongs to the type rather than to each loop that walks them.
    if (mruFiles.size() > kMruMaxEntries)
        mruFiles.resize(kMruMaxEntries);
    if (mruSessions.size() > kMruMaxEntries)
        mruSessions.resize(kMruMaxEntries);
    if (syncPoints.size() > kMruMaxEntries)
        syncPoints.resize(kMruMaxEntries);
    // Every persisted path is ROOTED - a range like the numeric ones above: a
    // relative path only means something against the directory of the launch
    // that typed it. New paths arrive absolute (every entry point absolutizes
    // since the relative-argument fix), so on Save this is a no-op re-check;
    // on Load it is the MIGRATION of a settings.ini an older build wrote with
    // relative paths, which until then broke the "already in the saved
    // session" branch of a cold forward search (the sibling pane was silently
    // dropped) and left the sync-point memory keyed by strings no rooted
    // CurrentSession would ever match again. Load runs before anything can
    // move the working directory, so a legacy entry resolves against the same
    // base its own fs::exists probe would have used. Empty stays empty: "" is
    // "no document/slot", and GetFullPathNameW would turn it into the
    // directory itself.
    const auto root = [](std::wstring& p) {
        if (!p.empty())
            p = RootedPath(p);
    };
    for (PaneSettings& pane : panes)
        root(pane.path);
    for (std::wstring& file : mruFiles)
        root(file);
    for (MruSession& entry : mruSessions)
        for (std::wstring& p : entry.path)
            root(p);
    for (SavedSyncPoints& entry : syncPoints)
        for (std::wstring& p : entry.path)
            root(p);
}

AppSettings AppSettings::Load() {
    bool unused = false;
    return Load(unused);
}

AppSettings AppSettings::Load(bool& fileRead) {
    fileRead = false;
    AppSettings s;
    const std::wstring path = SettingsPath();
    if (path.empty())
        return s;
    // NO lock on the read, by design: Save() builds the whole file aside and
    // swaps it in atomically, and this reads it whole through a single
    // handle, so what lands here is ALWAYS one coherent snapshot (the
    // previous file or the new one, never a mixture). A torn read would
    // otherwise be re-persisted by the next SaveSession and turn permanent -
    // which is why coherence lives in the writer plus this one read, not in a
    // reader-side lock that could time out.
    const std::wstring raw = ReadWholeFile(path);
    fileRead = !raw.empty(); // a settings.ini this app wrote is never empty (BOM + keys)
    const IniData ini = ParseIni(raw);
    s.hasPlacement = ReadInt(ini, kWindowSection, L"hasPlacement", 0) != 0;
    // The four keys are clamped INDIVIDUALLY here, before they are added: the
    // range itself is Normalize's, but the sums below have to be defined first.
    const int x = std::clamp(ReadInt(ini, kWindowSection, L"x", 0), -kCoordLimit, kCoordLimit);
    const int y = std::clamp(ReadInt(ini, kWindowSection, L"y", 0), -kCoordLimit, kCoordLimit);
    const int w = std::clamp(ReadInt(ini, kWindowSection, L"w", 0), 0, kCoordLimit);
    const int h = std::clamp(ReadInt(ini, kWindowSection, L"h", 0), 0, kCoordLimit);
    s.normalRect = {x, y, x + w, y + h};
    s.maximized = ReadInt(ini, kWindowSection, L"maximized", 0) != 0;
    s.splitRatio = ReadFloat(ini, kWindowSection, L"splitRatio", 0.5f);
    s.paneCount = ReadInt(ini, kWindowSection, L"paneCount", 2);
    s.splitRatio3Left = ReadFloat(ini, kWindowSection, L"splitRatio3Left", 1.0f / 3.0f);
    s.splitRatio3Center = ReadFloat(ini, kWindowSection, L"splitRatio3Center", 1.0f / 3.0f);
    // Negatives are excluded HERE, not by Normalize: they would reach an
    // unsigned field as a value near its maximum, which is not out of range.
    s.dpi = static_cast<UINT>(std::max(0, ReadInt(ini, kWindowSection, L"dpi", 96)));
    s.toolbar = ReadInt(ini, kWindowSection, L"toolbar", 1) != 0;
    s.statusbar = ReadInt(ini, kWindowSection, L"statusbar", 1) != 0;
    s.outline = ReadInt(ini, kWindowSection, L"outline", 0) != 0;
    s.language = ReadString(ini, kWindowSection, L"language");
    s.scrollSync = ReadInt(ini, kSyncSection, L"scroll", 1) != 0;
    s.zoomSync = ReadInt(ini, kSyncSection, L"zoom", 1) != 0;
    s.showGaps = ReadInt(ini, kSyncSection, L"showGaps", 1) != 0;
    s.showAnchors = ReadInt(ini, kSyncSection, L"showAnchors", 1) != 0;
    s.showTicks = ReadInt(ini, kSyncSection, L"showTicks", 1) != 0;
    s.scrollMode = ReadInt(ini, kWindowSection, L"scrollMode", 0);
    s.restoreSession = ReadInt(ini, kWindowSection, L"restoreSession", 1) != 0;
    s.singleInstance = ReadInt(ini, kWindowSection, L"singleInstance", 0) != 0;
    s.wheelLines = ReadInt(ini, kWindowSection, L"wheelLines", 0);
    s.outlineWidth = ReadInt(ini, kWindowSection, L"outlineWidth", 260);
    s.rebarLocked = ReadInt(ini, kWindowSection, L"rebarLocked", 1) != 0;
    s.rebarBands = ReadString(ini, kWindowSection, L"rebarBands");
    s.toolbarText = ReadInt(ini, kWindowSection, L"toolbarText", 1);
    s.fsToolbar = ReadInt(ini, kWindowSection, L"fsToolbar", 0) != 0;
    s.fsStatus = ReadInt(ini, kWindowSection, L"fsStatusbar", 0) != 0;
    s.showHeader = ReadInt(ini, kWindowSection, L"header", 1) != 0;
    s.headerShowPath = ReadInt(ini, kWindowSection, L"headerPath", 0) != 0;
    s.findMatchCase = ReadInt(ini, kFindSection, L"matchCase", 0) != 0;
    s.findWholeWord = ReadInt(ini, kFindSection, L"wholeWord", 0) != 0;
    s.findRegex = ReadInt(ini, kFindSection, L"regex", 0) != 0;
    s.defPaneCount = ReadInt(ini, kDefaultsSection, L"paneCount", 2);
    s.defScrollMode = ReadInt(ini, kDefaultsSection, L"scrollMode", 0);
    s.defZoomMode = ReadInt(ini, kDefaultsSection, L"zoomMode", 2);
    s.defScrollSync = ReadInt(ini, kDefaultsSection, L"scrollSync", 1) != 0;
    s.defZoomSync = ReadInt(ini, kDefaultsSection, L"zoomSync", 1) != 0;
    s.synctexInverse = ReadString(ini, kSynctexSection, L"inverse"); // empty: see Normalize
    for (size_t i = 0; i < kMruMaxEntries; ++i) {
        std::wstring f = ReadString(ini, kMruFilesSection, L"file" + std::to_wstring(i));
        if (f.empty())
            break;
        s.mruFiles.push_back(std::move(f));
    }
    // The outer slots are what makes an entry exist; the centre is optional, so
    // a two-pane entry written by any earlier version still loads unchanged.
    for (size_t i = 0; i < kMruMaxEntries; ++i) {
        const std::wstring n = std::to_wstring(i);
        MruSession entry;
        for (int slot = 0; slot < kPaneSlots; ++slot)
            entry.path[static_cast<size_t>(slot)] =
                ReadString(ini, kMruPairsSection, kSlotKeys[slot] + n);
        if (entry.path[kSlotLeft].empty() || entry.path[kSlotRight].empty())
            break;
        s.mruSessions.push_back(std::move(entry));
    }
    for (size_t i = 0; i < kMruMaxEntries; ++i) {
        const std::wstring n = std::to_wstring(i);
        SavedSyncPoints entry;
        for (int slot = 0; slot < kPaneSlots; ++slot)
            entry.path[static_cast<size_t>(slot)] =
                ReadString(ini, kSyncPointsSection, kSlotKeys[slot] + n);
        if (entry.path[kSlotLeft].empty() || entry.path[kSlotRight].empty())
            break;
        entry.manual = ReadString(ini, kSyncPointsSection, L"manual" + n);
        entry.hadAuto = ReadInt(ini, kSyncPointsSection, L"auto" + n, 0) != 0;
        s.syncPoints.push_back(std::move(entry));
    }
    // Every slot section is read, ACTIVE or NOT: a [center] left by a parked
    // three-pane session must seed the fallback even when the session itself
    // reopens as two panes, or the park would not survive a restart.
    for (int slot = 0; slot < kPaneSlots; ++slot)
        s.panes[static_cast<size_t>(slot)] = LoadPane(ini, kSlotKeys[slot]);
    // ONE pass over everything the file could have said, instead of a clamp
    // wrapped around each read: no caller ever sees a value outside its range.
    s.Normalize();
    return s;
}

bool AppSettings::Save(const ListSnapshot& base) const {
    const std::wstring target = SettingsPath();
    if (target.empty())
        return false;
    // Serialization is best-effort and deliberately short: the whole-file swap
    // below makes even an unserialized save safe (each writer builds its own
    // complete file, so the rename wins or loses wholesale and no interleaving
    // is possible), so failing to acquire the lock does not discard the save.
    // What it DOES buy, now that two live windows are ordinary, is the merge
    // below: the re-read and the rename that follows it are one critical
    // section against other writers, so no addition can land in between and be
    // overwritten. Everything outside those three lists stays last-writer-wins.
    const ScopedFileLock lock(SettingsLockPath(), 1000);
    // Normalized on a COPY: what the file receives obeys the same ranges Load
    // enforces, so no save can persist a value the next start would refuse,
    // while the caller's own object is left exactly as it handed it over.
    AppSettings s = *this;
    s.Normalize();
    // The reader takes no lock by design; here it is the WRITER's own read,
    // inside its critical section, so the symmetry stated on Load still holds.
    // An unacquired lock leaves this a plain best-effort merge - still better
    // than the wholesale rollback it replaces.
    // A missing file (first save of a profile, or one wiped by hand) - or one
    // that could not be read in full right now (a sharing violation, an ACL) -
    // yields empty lists, which the merge must NOT take for "the other side
    // removed everything": theirsKnown comes from the SAME read, so there is
    // no gap between "does it exist" and "what did we get".
    bool theirsKnown = false;
    const AppSettings onDisk = Load(theirsKnown);
    s.mruFiles = MergeList(s.mruFiles, onDisk.mruFiles, base.mruFiles, theirsKnown);
    s.mruSessions = MergeList(s.mruSessions, onDisk.mruSessions, base.mruSessions, theirsKnown);
    s.syncPoints = MergeList(s.syncPoints, onDisk.syncPoints, base.syncPoints, theirsKnown);
    // Trade-off, accepted: a whole-file rewrite drops keys this build does
    // not know, so a DOWNGRADE round-trip loses a newer version's additions
    // (they are versionless safe-default keys by contract).
    IniWriter ini;
    ini.SetBool(kWindowSection, L"hasPlacement", s.hasPlacement);
    ini.SetInt(kWindowSection, L"x", s.normalRect.left);
    ini.SetInt(kWindowSection, L"y", s.normalRect.top);
    ini.SetInt(kWindowSection, L"w", s.normalRect.right - s.normalRect.left);
    ini.SetInt(kWindowSection, L"h", s.normalRect.bottom - s.normalRect.top);
    ini.SetBool(kWindowSection, L"maximized", s.maximized);
    ini.SetFloat(kWindowSection, L"splitRatio", s.splitRatio);
    ini.SetInt(kWindowSection, L"paneCount", s.paneCount);
    ini.SetFloat(kWindowSection, L"splitRatio3Left", s.splitRatio3Left);
    ini.SetFloat(kWindowSection, L"splitRatio3Center", s.splitRatio3Center);
    ini.SetInt(kWindowSection, L"dpi", static_cast<int>(s.dpi));
    ini.SetBool(kWindowSection, L"toolbar", s.toolbar);
    ini.SetBool(kWindowSection, L"statusbar", s.statusbar);
    ini.SetBool(kWindowSection, L"outline", s.outline);
    ini.Set(kWindowSection, L"language", s.language);
    ini.SetInt(kWindowSection, L"scrollMode", s.scrollMode);
    ini.SetBool(kWindowSection, L"restoreSession", s.restoreSession);
    ini.SetBool(kWindowSection, L"singleInstance", s.singleInstance);
    ini.SetInt(kWindowSection, L"wheelLines", s.wheelLines);
    ini.SetInt(kWindowSection, L"outlineWidth", s.outlineWidth);
    ini.SetBool(kWindowSection, L"rebarLocked", s.rebarLocked);
    ini.Set(kWindowSection, L"rebarBands", s.rebarBands);
    ini.SetInt(kWindowSection, L"toolbarText", s.toolbarText);
    ini.SetBool(kWindowSection, L"fsToolbar", s.fsToolbar);
    ini.SetBool(kWindowSection, L"fsStatusbar", s.fsStatus);
    ini.SetBool(kWindowSection, L"header", s.showHeader);
    ini.SetBool(kWindowSection, L"headerPath", s.headerShowPath);
    ini.SetBool(kFindSection, L"matchCase", s.findMatchCase);
    ini.SetBool(kFindSection, L"wholeWord", s.findWholeWord);
    ini.SetBool(kFindSection, L"regex", s.findRegex);
    ini.SetInt(kDefaultsSection, L"paneCount", s.defPaneCount);
    ini.SetInt(kDefaultsSection, L"scrollMode", s.defScrollMode);
    ini.SetInt(kDefaultsSection, L"zoomMode", s.defZoomMode);
    ini.SetBool(kDefaultsSection, L"scrollSync", s.defScrollSync);
    ini.SetBool(kDefaultsSection, L"zoomSync", s.defZoomSync);
    ini.SetBool(kSyncSection, L"scroll", s.scrollSync);
    ini.SetBool(kSyncSection, L"zoom", s.zoomSync);
    ini.SetBool(kSyncSection, L"showGaps", s.showGaps);
    ini.SetBool(kSyncSection, L"showAnchors", s.showAnchors);
    ini.SetBool(kSyncSection, L"showTicks", s.showTicks);
    ini.Set(kSynctexSection, L"inverse", s.synctexInverse);
    // The kMruMaxEntries cap the three loops below used to repeat is Normalize's
    // now, so each one simply walks its list.
    for (size_t i = 0; i < s.mruFiles.size(); ++i)
        ini.Set(kMruFilesSection, L"file" + std::to_wstring(i), s.mruFiles[i]);
    // A slot that is empty in an entry gets no key at all, rather than a blank
    // one, so an entry that shrank from three documents to two leaves no stale
    // centre path behind. (Rebuilding the file from scratch is what makes
    // "absent" and "deleted" the same thing here.)
    const auto writeSlots = [&ini](PCWSTR section, const std::wstring& n,
                                   const PerPane<std::wstring>& paths) {
        for (int slot = 0; slot < kPaneSlots; ++slot) {
            const std::wstring& value = paths[static_cast<size_t>(slot)];
            if (!value.empty())
                ini.Set(section, kSlotKeys[slot] + n, value);
        }
    };
    for (size_t i = 0; i < s.mruSessions.size(); ++i)
        writeSlots(kMruPairsSection, std::to_wstring(i), s.mruSessions[i].path);
    for (size_t i = 0; i < s.syncPoints.size(); ++i) {
        const std::wstring n = std::to_wstring(i);
        writeSlots(kSyncPointsSection, n, s.syncPoints[i].path);
        ini.Set(kSyncPointsSection, L"manual" + n, s.syncPoints[i].manual);
        ini.SetBool(kSyncPointsSection, L"auto" + n, s.syncPoints[i].hadAuto);
    }
    for (int slot = 0; slot < kPaneSlots; ++slot) {
        // Active slots always; an inactive centre only while it PARKS a
        // document, so the park survives restarts. Anything else leaves the
        // section out entirely: a pristine two-pane settings.ini never grows a
        // [center], and a park that was wiped (Close Session, Ctrl+W) does not
        // linger in the file to resurrect.
        const PaneSettings& pane = s.panes[static_cast<size_t>(slot)];
        if (SlotActive(slot, s.paneCount) || !pane.path.empty())
            SavePane(ini, kSlotKeys[slot], pane);
    }

    SweepOwnTemps(target);
    std::wstring temp;
    const HANDLE handle = CreateUniqueTemp(target, temp);
    if (handle == INVALID_HANDLE_VALUE)
        return false;
    const bool written = WriteWholeFile(handle, ini.Text());
    const bool closed = CloseHandle(handle) != FALSE;
    if (!written || !closed) {
        std::error_code ec;
        fs::remove(temp, ec); // never promote a partial file
        return false;
    }
    return PromoteFile(temp, target);
}
