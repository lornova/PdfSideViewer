#pragma once

#include "PaneSlots.h"
#include "framework.h"

#include <optional>
#include <vector>

// XML-over-WM_COPYDATA protocol between PdfSideViewer instances: the Explorer
// verbs, -forward-search and a plain relaunch spawn a short-lived second
// instance that hands the request to the running one. One dwData magic covers
// every command; the payload is a small UTF-16 XML document built and parsed
// with XmlLite (in the OS since Vista, no COM init required, DTD processing
// prohibited):
//
//   <psv v="1"><open slot="center" path="C:\doc\b.pdf"/></psv>
//   <psv v="1"><forward tex="C:\doc\a.tex" line="123" pdf="C:\doc\a.pdf"/></psv>
//   <psv v="1"><forwardprobe tex="…" line="123" pdf="…"/></psv>
//   <psv v="1"><session left="C:\doc\a.pdf" right="C:\doc\b.pdf"/></psv>
//
// The third is the multi-window claim form of the second (see ForwardCommand).
// Adding it as an ELEMENT rather than an attribute is what makes it safe
// against older builds: they reject the unknown element, so the sender falls
// through to <forward>, while an unknown attribute would have been ignored and
// the probe would have been served as a real request. The fourth is a whole
// LAUNCH (see SessionCommand) and is a new element for the same reason.
//
// The slot travels as a WORD (kSlotKeys), never a PaneSlot integer: a word
// cannot be reinterpreted if the enum ever renumbers. v versions the whole
// protocol: a receiver REJECTS unknown versions and commands, WM_COPYDATA
// comes back unhandled, and the sender falls back to a cold start - a
// mixed-version handoff degrades to a new window instead of mis-slotting.
// The payload arrives from arbitrary processes: Parse enforces shape and
// caps, and the grammar is CLOSED except in exactly one direction - elements,
// namespaces (none allowed) and character content are strict, while unknown
// ATTRIBUTES are ignored, which is v1's designated extension point (optional
// fields can be added without a version bump). The SEMANTIC checks (rooted
// paths, line range, active-set slot handling) stay with the receiver.
// Delivery is AT-LEAST-ONCE: on a SendMessageTimeout timeout the sender
// cold-starts even though the hung receiver may still complete the original
// request later, so a request can be served twice (a duplicate window, a
// repeated flash). Accepted: deduplication machinery is not worth the two
// benign outcomes.
namespace IpcXml {

constexpr ULONG_PTR kCopyDataId = 0x50535658; // 'PSVX'

struct OpenCommand {
    int slot = 0; // PaneSlot, decoded from the slot word (always in range)
    std::wstring path;
};

struct ForwardCommand {
    std::wstring tex;
    int line = 0; // digits-only on the wire; the receiver range-checks
    std::wstring pdf;
    // <forwardprobe/>: same request, but the receiver takes it ONLY if one of
    // its panes already holds that pdf, and declines (invisibly, before any
    // foregrounding) otherwise. With several windows open the sender offers the
    // probe to each in z-order first, so a build lands in the window that is
    // actually showing the document instead of retargeting an arbitrary pane.
    bool onlyIfOpen = false;
};

// A plain relaunch of the executable, handed over whole when the running
// window is set to be REUSED ([window] singleInstance). The pane set travels
// as ONE command: the command line carries up to three positional paths, and
// three separate <open> sends would be three independent retargets, three MRU
// recordings and three sync-map clears for what the user did once. Every slot
// is optional and an absent one is left alone, so a relaunch with no arguments
// at all (the Start menu, the taskbar, double-clicking the exe) asks for
// nothing but the window itself. The attribute names ARE kSlotKeys, like the
// slot word of <open>.
struct SessionCommand {
    PerPane<std::wstring> path; // empty = that slot was not named
};

// Exactly one member is engaged.
struct Command {
    std::optional<OpenCommand> open;
    std::optional<ForwardCommand> forward;
    std::optional<SessionCommand> session;
};

// Serialized payloads ready for COPYDATASTRUCT; empty on failure (the caller
// then skips the handoff and cold-starts, like an unhandled send).
std::vector<BYTE> BuildOpen(int slot, const std::wstring& path);
std::vector<BYTE> BuildForward(const std::wstring& tex, int line, const std::wstring& pdf);
// The claim form of the above. A NEW command element, deliberately not an
// attribute on <forward>: unknown attributes are IGNORED by design, so an older
// receiver would take the probe as an ordinary forward search and hijack it,
// while an unknown ELEMENT is rejected and the sender falls back.
std::vector<BYTE> BuildForwardProbe(const std::wstring& tex, int line, const std::wstring& pdf);
// The whole launch, for the single-instance handoff. Paths must already be
// ABSOLUTE: the receiver resolves nothing, having its own working directory.
// Every empty slot is simply omitted, so an argument-less relaunch is a bare
// <session/> - a request to come to the front. Whether it is SERVED is the
// receiver's decision and never the sender's: settings.ini is what the sender
// could read, and the running window's live answer is the current one.
std::vector<BYTE> BuildSession(const PerPane<std::wstring>& paths);

// Structural parse of a received payload. Everything is copied out before
// returning: WM_COPYDATA buffers die when the handler returns.
std::optional<Command> Parse(const void* data, DWORD size);

} // namespace IpcXml
