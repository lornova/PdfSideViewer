#include "MainWindow.h"
#include "framework.h"
#include "util/IpcXml.h"
#include "util/ScopedFileLock.h"
#include "util/Settings.h" // UserLockDirectory, and the single-instance answer
#include "util/ShellIntegration.h"

#include <commctrl.h>
#include <shellapi.h>

#include <algorithm>
#include <vector>

namespace {

std::wstring Absolutize(PCWSTR path) {
    wchar_t full[1024];
    const DWORD n = GetFullPathNameW(path, ARRAYSIZE(full), full, nullptr);
    return (n == 0 || n >= ARRAYSIZE(full)) ? std::wstring() : std::wstring(full, n);
}

// One send for every XML IPC payload (util/IpcXml). An empty payload (builder
// failure) reads as unhandled, so the caller's cold-start fallback kicks in.
bool SendIpcPayload(HWND target, const std::vector<BYTE>& payload, DWORD timeoutMs = 5000) {
    if (payload.empty())
        return false;
    COPYDATASTRUCT cds{};
    cds.dwData = IpcXml::kCopyDataId;
    cds.cbData = static_cast<DWORD>(payload.size());
    cds.lpData = const_cast<BYTE*>(payload.data());

    // Grant the receiver the right to come to the foreground when it flashes
    // the target position.
    DWORD pid = 0;
    GetWindowThreadProcessId(target, &pid);
    AllowSetForegroundWindow(pid);

    DWORD_PTR handled = 0;
    return SendMessageTimeoutW(target, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cds),
                               SMTO_ABORTIFHUNG, timeoutMs, &handled) != 0 &&
           handled != 0;
}

// Hand the forward search to the running instance; like the open verbs, the
// caller cold-starts on failure, so the request always lands somewhere.
bool SendForwardSearch(HWND target, const ForwardSearchRequest& req) {
    return SendIpcPayload(target, IpcXml::BuildForward(req.tex, req.line, req.pdf));
}

// Offer the forward search to every window in z-order, taken only by one that
// ALREADY shows that pdf. With a single window this changes nothing: it either
// holds the document (and would have picked the same pane anyway) or declines
// invisibly and the caller's ordinary send retargets it exactly as before.
// With several, it stops a build from replacing the document of whichever
// window happened to be on top - which, since the delivery raises that window,
// would then keep winning every following build.
// The per-send timeout is short (this is a query) and the whole round is capped
// as well: a per-window timeout alone multiplies, and 32 wedged windows would
// hold the editor for over half a minute before the ordinary handoff had even
// started. Past the budget the round gives up and the normal path runs, which
// is no worse than not having probed at all. A build older than forwardprobe
// rejects the unknown element and is simply skipped here.
bool ClaimForwardSearch(const ForwardSearchRequest& req) {
    constexpr int kMaxWindows = 32;       // a runaway enumeration is not worth serving
    constexpr ULONGLONG kBudgetMs = 2000; // total, across every window probed
    const ULONGLONG deadline = GetTickCount64() + kBudgetMs;
    HWND w = nullptr;
    for (int i = 0; i < kMaxWindows; ++i) {
        w = MainWindow::FindLiveFrame(w); // a closing frame is not a candidate
        if (!w)
            return false;
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline)
            return false;
        const DWORD left = static_cast<DWORD>(std::min<ULONGLONG>(1000, deadline - now));
        if (SendIpcPayload(w, IpcXml::BuildForwardProbe(req.tex, req.line, req.pdf), left))
            return true;
    }
    return false;
}

// Hand an Explorer-verb open ("-open-left/right/center FILE") to the running
// instance; the caller cold-starts on failure so the verb always lands.
bool SendOpenDocument(HWND target, int slot, const std::wstring& path) {
    return SendIpcPayload(target, IpcXml::BuildOpen(slot, path));
}

// Offer a PLAIN relaunch (no switch: nothing, or up to three positional paths)
// to the running window as ONE command. Whether it is served is the receiver's
// call - the [window] singleInstance setting lives there, and only its LIVE
// copy is current: the file holds whichever answer was last WRITTEN (a change
// is written immediately, but a save can fail, and with several windows up the
// last writer need not be the window this request reaches). A build older than
// <session/> rejects the unknown element, so the degradation is the same cold
// start as a decline, and the default (several instances) needs no special
// case at all.
//
// Absolutizing here is the PAYLOAD's own guarantee, not the only one: the
// positional arguments were already absolutized where they were read, and the
// receiver resolves nothing (it has its own working directory). Keeping it
// makes that a property of the message rather than of one caller. If a path
// cannot be resolved the handoff is skipped whole - a partial pane set is not
// what the user asked for, and the cold start still opens what it was given.
bool SendSession(HWND target, const PerPane<std::wstring>& files) {
    PerPane<std::wstring> absolute;
    for (int slot = 0; slot < kPaneSlots; ++slot) {
        const std::wstring& path = files[static_cast<size_t>(slot)];
        if (path.empty())
            continue;
        absolute[static_cast<size_t>(slot)] = Absolutize(path.c_str());
        if (absolute[static_cast<size_t>(slot)].empty())
            return false;
    }
    return SendIpcPayload(target, IpcXml::BuildSession(absolute));
}

} // namespace

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ LPWSTR, _In_ int nCmdShow) {
    try {
        // Launched FROM VS Code (its debug launcher, or an extension such as
        // LaTeX Workshop starting an external viewer) this process inherits
        // ELECTRON_RUN_AS_NODE=1. Every process we start inherits our block in
        // turn - including the one the shell starts for a "vscode://" inverse
        // search - and Electron reading that variable boots as plain Node,
        // rejects "--open-url" and exits: Ctrl+click silently does nothing, and
        // ShellExecuteW cannot report it because the process DID start. The
        // variable means nothing to us, so drop it before anything can be
        // spawned. Only this one: the VSCODE_* variables are harmless (verified
        // by clearing this one alone and watching the handler go from exit 9,
        // "bad option: --open-url", to exit 0).
        SetEnvironmentVariableW(L"ELECTRON_RUN_AS_NODE", nullptr);
        INITCOMMONCONTROLSEX icc{sizeof(icc),
                                 ICC_TREEVIEW_CLASSES | ICC_BAR_CLASSES | ICC_COOL_CLASSES |
                                 ICC_LISTVIEW_CLASSES};
        InitCommonControlsEx(&icc);
        MainWindow::RegisterWindowClass(hInstance);
        PaneWindow::RegisterWindowClass(hInstance);

        // Indexed by PaneSlot. The POSITIONAL order is Beyond Compare's
        // (left, right, then center), which is why it needs a table: it is
        // deliberately not the visual left-to-right order.
        constexpr int kCliSlotOrder[] = {kSlotLeft, kSlotRight, kSlotCenter};
        PerPane<std::wstring> files;
        std::optional<ForwardSearchRequest> forward;
        bool startEmpty = false; // -new-window, see the branch below
        // No switch at all: the launch the single-instance handoff is about.
        // A failure to read the command line leaves it false on purpose - a
        // launch whose arguments are unknown must not be handed over as one
        // that named no documents.
        bool plainLaunch = false;
        int argc = 0;
        if (LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc)) {
            std::wstring first = argc > 1 ? argv[1] : L"";
            while (!first.empty() && first.front() == L'-')
                first.erase(first.begin());
            if (lstrcmpiW(first.c_str(), L"register-shell") == 0 ||
                lstrcmpiW(first.c_str(), L"unregister-shell") == 0 ||
                lstrcmpiW(first.c_str(), L"unregister-shell-owned") == 0) {
                // Headless: used by the Options dialog docs, scripts and the
                // uninstaller. Labels are written in the default (English)
                // language on this path. The -owned variant removes only the
                // verbs whose command launches THIS exe (the uninstaller's
                // scope), under the same per-user lock file as the app.
                const bool ok =
                    lstrcmpiW(first.c_str(), L"register-shell") == 0
                        ? ShellIntegration::Register()
                        : lstrcmpiW(first.c_str(), L"unregister-shell") == 0
                              ? ShellIntegration::Unregister()
                              : ShellIntegration::UnregisterOwned();
                LocalFree(argv);
                return ok ? 0 : 1;
            }
            // The switches are recognized by NAME, before any arity check: a
            // missing operand must degrade to a plain cold start, never fall
            // through to positional parsing where the switch itself would be
            // opened as the left "PDF".
            if (lstrcmpiW(first.c_str(), L"open-left") == 0 ||
                lstrcmpiW(first.c_str(), L"open-right") == 0 ||
                lstrcmpiW(first.c_str(), L"open-center") == 0) {
                // Explorer context-menu verbs. Reuse a running instance via
                // WM_COPYDATA; otherwise fall through to a cold start with
                // the file on that side (a verb must always land somewhere).
                const int slot = lstrcmpiW(first.c_str(), L"open-right") == 0  ? kSlotRight
                                 : lstrcmpiW(first.c_str(), L"open-center") == 0 ? kSlotCenter
                                                                                 : kSlotLeft;
                std::wstring path = argc >= 3 ? Absolutize(argv[2]) : std::wstring();
                if (!path.empty()) {
                    if (HWND running = MainWindow::FindLiveFrame()) {
                        if (SendOpenDocument(running, slot, path)) {
                            LocalFree(argv);
                            return 0;
                        }
                    }
                    files[static_cast<size_t>(slot)] = std::move(path);
                }
            } else if (lstrcmpiW(first.c_str(), L"forward-search") == 0) {
                // PdfSideViewer.exe -forward-search TEX LINE PDF (SumatraPDF
                // argument order, what LaTeX Workshop templates expect).
                if (argc >= 5) {
                    ForwardSearchRequest req;
                    req.tex = Absolutize(argv[2]);
                    req.line = _wtoi(argv[3]);
                    req.pdf = Absolutize(argv[4]);
                    if (req.line >= 1 && !req.tex.empty() && !req.pdf.empty()) {
                        // First the window that already shows this pdf, then
                        // (nobody claimed it) the plain handoff to the topmost.
                        if (ClaimForwardSearch(req)) {
                            LocalFree(argv);
                            return 0;
                        }
                        if (HWND running = MainWindow::FindLiveFrame()) {
                            if (SendForwardSearch(running, req)) {
                                LocalFree(argv);
                                return 0;
                            }
                        }
                        // No receiver, or the handoff failed (hung instance,
                        // unknown protocol version across a mixed-version
                        // pair): cold-start with the request parked, so
                        // forward search degrades to a new window exactly
                        // like the open verbs instead of dying with an exit
                        // code the editor can only surface as a generic
                        // error.
                        forward = std::move(req);
                    }
                }
            } else if (lstrcmpiW(first.c_str(), L"new-window") == 0) {
                // File > New Window spawns us with this and nothing else. It is
                // a LAUNCH-scoped suppression of the session restore, never the
                // persisted preference: a second window must not come up on the
                // documents the first one is already showing. No operands, so
                // the positional branch below is skipped entirely.
                startEmpty = true;
            } else {
                // Positional arguments (Beyond Compare's left right [center]).
                // Absolutized HERE, exactly like the verbs' and forward
                // search's operands: a relative path only means something
                // against the directory THIS launch started in, and this is
                // the last moment that directory is reliably it. Every
                // consumer wants the rooted form long before any save - the
                // pane's own path feeds the forward-search claim
                // (PaneShowingDocument), the MRU and sync-point keys, and the
                // single-instance payload. AppSettings::Normalize also roots
                // every path it loads or saves (that is the LEGACY-file
                // migration), but a save necessarily runs later, against
                // whatever the directory is by then. Absolutize returns empty
                // when it cannot (an over-long path), where the raw argument
                // is still the best guess and fails no worse than before.
                for (int i = 0; i < static_cast<int>(std::size(kCliSlotOrder)); ++i) {
                    if (argc <= i + 1)
                        continue;
                    std::wstring full = Absolutize(argv[i + 1]);
                    files[static_cast<size_t>(kCliSlotOrder[i])] =
                        full.empty() ? std::wstring(argv[i + 1]) : std::move(full);
                }
                // A plain launch - the one the single-instance handoff is
                // about - is a bare relaunch (argc == 1) or documents ONLY.
                // An argv[1] that starts with '-' is an UNKNOWN switch (a
                // typo, "--help", a flag from some future build): it has
                // always degraded to a cold start that opens it as the left
                // "PDF" (an open error) and still opens the arguments after
                // it, and that is kept - what it must NOT become is a plain
                // launch handed to the running window as
                // <session left="...\--help"/>, replacing the document that
                // window is showing. So it cold-starts exactly as before, it
                // is merely never OFFERED. A file name that really begins
                // with a dash pays the same: no handoff, ordinary open.
                plainLaunch = argc == 1 || argv[1][0] != L'-';
            }
            LocalFree(argv);
        }

        // ONE probe, two questions - it cannot see us either way, our own
        // window is created below. LIVE frames only: one that is closing
        // would neither serve a handoff (its thread has stopped pumping) nor
        // still be on screen by the time we are, so it must not count as "a
        // viewer is up" for the restore suppression below either.
        HWND running = MainWindow::FindLiveFrame();

        // The preference, read ONCE by the sender and for two things only:
        // whether to offer a plain relaunch at all, and whether to serialize
        // its own cold start. Whether an offer is SERVED stays the receiving
        // window's live call. Reading it here is what keeps the DEFAULT free:
        // with several instances allowed, a launch never pays a synchronous
        // SendMessageTimeout to a window whose thread may be busy (a save on
        // the writer lock, a wedged worker) just to be told no. The file is
        // current enough for that: a change is written the moment it is made,
        // and the one stale case (a save that failed) costs an offer that is
        // declined, or a wait, never a mis-served handoff.
        const bool singleInstance = plainLaunch && AppSettings::Load().singleInstance;

        // First: does that window want this launch? Only a plain relaunch is
        // offered (the verbs and forward search have handoffs of their own,
        // and -new-window is a demand for a second window).
        if (running && singleInstance && SendSession(running, files))
            return 0;

        // Nobody to ask - but a COLD start is not atomic: the probe above and
        // the CreateWindowExW inside Create are hundreds of milliseconds
        // apart, so launches that overlap (three PDFs selected in Explorer and
        // opened together) all see no window and all start one, which is
        // precisely the duplicate single instance exists to prevent. The
        // losers are made to WAIT: the lock is held across Create, where the
        // frame appears, and the re-probe under it then finds the winner's
        // window and hands over as usual. A timeout degrades to the
        // unserialized behaviour, which is what every build did before.
        //
        // Scoped to the setting: the default arrangement never pays for a lock
        // it has no use for.
        std::optional<ScopedFileLock> launchLock;
        if (singleInstance && !running) {
            const std::wstring lockDir = UserLockDirectory();
            if (!lockDir.empty())
                launchLock.emplace(lockDir + L"\\launch.lock", 3000);
            running = MainWindow::FindLiveFrame();
            if (running && SendSession(running, files))
                return 0;
        }

        // Otherwise we are starting a window, and a viewer already up makes the
        // session restore a DUPLICATION: what it would reopen is on screen in
        // that window already. So every launch that finds one suppresses the
        // restore exactly like -new-window, whatever started us - Explorer, the
        // Start menu, a file association, or a verb / forward search / session
        // handoff that was declined or failed (hung instance, mixed protocol
        // version, elevated receiver behind UIPI). Documents on the command
        // line do not change the answer: they name the panes they name, and
        // restoring the ones they do not would duplicate those just as well.
        //
        // LAUNCH-scoped, like every producer of this flag: the persisted
        // preference is MainWindow::m_restoreSession, which SaveSession writes
        // back, so nothing here may reach it.
        if (running)
            startEmpty = true;

        MainWindow window;
        if (!window.Create(hInstance, nCmdShow, std::move(files), std::move(forward), startEmpty))
            return 1;
        // The frame exists now, so a launch waiting on the lock can see it.
        // Released HERE and not by scope: the message loop below runs for the
        // lifetime of the window, and holding it that long would turn the
        // serialization into "one launch per session".
        launchLock.reset();

        const ACCEL accels[] = {
            {FCONTROL | FVIRTKEY, 'O', IDC_OPEN_LEFT},
            {FCONTROL | FSHIFT | FVIRTKEY, 'O', IDC_OPEN_RIGHT},
            // NEVER Ctrl+Alt+letter: AltGr IS Ctrl+Alt, and among the UI
            // languages several layouts type letters with it (Polish AltGr+O
            // = o-acute) - the accelerator would eat ordinary text input.
            {FCONTROL | FSHIFT | FVIRTKEY, 'M', IDC_OPEN_CENTER},
            {FCONTROL | FVIRTKEY, 'N', IDC_NEW_WINDOW},
            {FCONTROL | FVIRTKEY, 'W', IDC_CLOSE_DOC},
            {FVIRTKEY, VK_TAB, IDC_FOCUS_NEXT_PANE},
            {FVIRTKEY, VK_F7, IDC_TOGGLE_SCROLL_SYNC},
            {FCONTROL | FVIRTKEY, VK_F7, IDC_TOGGLE_ZOOM_SYNC},
            {FSHIFT | FVIRTKEY, VK_F7, IDC_ADD_SYNC_POINT},
            {FCONTROL | FSHIFT | FVIRTKEY, VK_F7, IDC_CLEAR_SYNC_POINTS},
            {FCONTROL | FVIRTKEY, 'F', IDC_FIND_SHOW},
            {FCONTROL | FVIRTKEY, 'G', IDC_GOTO_PAGE},
            {FVIRTKEY, VK_F8, IDC_SWAP_PANES},
            {FSHIFT | FVIRTKEY, VK_F8, IDC_SWAP_PANES_BACK},
            {FVIRTKEY, VK_F3, IDC_FIND_NEXT},
            {FSHIFT | FVIRTKEY, VK_F3, IDC_FIND_PREV},
            {FVIRTKEY, VK_F9, IDC_TOGGLE_OUTLINE},
            {FVIRTKEY, VK_F11, IDC_FULLSCREEN},
            {FALT | FVIRTKEY, VK_RETURN, IDC_FULLSCREEN},
        };
        HACCEL haccel =
            CreateAcceleratorTableW(const_cast<ACCEL*>(accels), ARRAYSIZE(accels));

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0)) {
            // Esc leaves full screen, but the find bar keeps its Esc (its
            // subclass closes the bar). No VK_ESCAPE accelerator: it would
            // also steal the pane-local Esc that clears text selections.
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE &&
                window.IsFullScreen() && !window.FindBarHasFocus()) {
                PostMessageW(window.Hwnd(), WM_COMMAND, IDC_FULLSCREEN, 0);
                continue;
            }
            // Tab inside the find bar cycles its WS_TABSTOP controls instead
            // of firing IDC_FOCUS_NEXT_PANE. VK_TAB only: a blanket
            // IsDialogMessage would eat the Enter/Esc the find box handles.
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_TAB &&
                window.FindBarHasFocus() && IsDialogMessageW(window.FindBarHwnd(), &msg))
                continue;
            if (!haccel || !TranslateAcceleratorW(window.Hwnd(), haccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        if (haccel)
            DestroyAcceleratorTable(haccel);
        return static_cast<int>(msg.wParam);
    } catch (const std::exception& e) {
        MessageBoxA(nullptr, e.what(), "PDF Side Viewer - fatal error", MB_ICONERROR);
        return 1;
    }
}
