# CLAUDE.md

## Project

PdfSideViewer: native Win32 + Direct2D app (Windows 10/11) showing two PDFs side by side with
synchronized scrolling. MuPDF 1.28.x statically linked, C++20, MSVC (toolset NOT pinned), x64 and
ARM64, no .NET/WPF/Qt. GPLv3
(MuPDF is AGPLv3: never suggest relicensing to MIT/BSD). `docs/DESIGN.md` is the authoritative
architecture document, incl. a "hard-won Win32 details" section of constraints that must not
regress. `AGENTS.md` (repo root, the agents.md convention) is the same material condensed for a
REVIEWING agent, Codex included: when an invariant here changes, that file changes with it.

## Build

**Nothing in the build names a Visual Studio version or an install path**, because what is
installed differs per machine and over time: a workstation with the VS 2022 IDE (and now the 2026
Build Tools beside it) and a Windows-on-ARM box with the Build Tools ALONE, where the old
hardcoded `C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\...` does not exist at
all. Two halves make that work and neither may be "tidied up" back into a constant:

- `scripts\vs-tools.ps1`, dot-sourced by every other script, asks **vswhere** (fixed path,
  shipped by every edition) for the newest install carrying the C++ toolchain, for its MSBuild and
  for the newest `v###` toolset it has. The workload id must be asked for as
  `-requires ...Workload.NativeDesktop ...Workload.VCTools -requiresAny`: NativeDesktop is the
  IDE's "Desktop development with C++", VCTools its Build Tools counterpart, a Build Tools box has
  NO NativeDesktop, and vswhere ANDs multiple `-requires` values without `-requiresAny`.
- The app vcxproj asks for `<PlatformToolset>$(DefaultPlatformToolset)</PlatformToolset>`, the
  newest toolset of the MSBuild being run (v143 under VS 2022, v145 under the 2026 Build Tools),
  never a version pin, which is an `MSB8020` on every machine lacking that exact toolset. It must
  be written OUT and not left empty, which is the counter-intuitive half: for x64,
  `Platforms\x64\Platform.Default.props` defines `LegacyPlatformToolset = v100` (VS2010-era
  projects carried no toolset element) and `Microsoft.Cpp.props` prefers THAT over
  `$(DefaultPlatformToolset)` when the project says nothing. An empty value therefore builds ARM64
  with the newest toolset and asks x64 for the **Visual Studio 2010** build tools. The vendored
  MuPDF projects need an override too (they declare v142, which nobody ships): `get-mupdf.ps1`
  passes the same newest toolset, so libs and exe never disagree on compiler or CRT.

MuPDF is NOT tracked in git. First time, and per platform:

```powershell
powershell scripts\get-mupdf.ps1 -Build                      # fetch + build for THIS machine's arch
powershell scripts\get-mupdf.ps1 -Build -Platforms x64,ARM64 # both
```

App (both configs must stay warning-clean at /W4):

```powershell
powershell scripts\build.ps1 -Configuration Debug                     # host arch
powershell scripts\build.ps1 -Configuration Release -Platform ARM64
```

`build.ps1` is what `.vscode\tasks.json` runs (so Ctrl+Shift+B works on both machines) and is
equivalent to `msbuild PdfSideViewer.sln -p:Configuration=Release -p:Platform=ARM64 -m` with an
MSBuild resolved as above. Output: `build\<platform>\<config>\PdfSideViewer.exe`, statically
linked against MuPDF and against the CRT (see below). Every script defaults to the HOST
architecture, never to x64: on Windows on ARM an x64 default silently produces, packages or tests
the emulated build.

Scripts: `make-release.ps1 [-Platform ARM64]` (portable zip); `make-installer.ps1 [-Platforms
x64,ARM64]` compiles `scripts\PdfSideViewer.iss` (Inno Setup **6.3+**, UTF-8 BOM required by the
accented `[CustomMessages]`) into one per-user winget-ready installer per architecture, version
read from resource.h; `make-test-pdfs.ps1`
regenerates `testdata\*.pdf` (hand-built PDFs with links/outline); `make-icon.ps1` regenerates
the icons in `app\res` (app.ico plus the three Explorer verb icons; deterministic
System.Drawing artwork).

- Inno gotcha: `[UninstallRun]` Check params are evaluated at SETUP time, so conditional uninstall
  logic lives in CurUninstallStepChanged (the verbs are removed only if they point into `{app}`: a
  portable/dev copy may own the same HKCU keys).
- Icon and VERSIONINFO live in `app\res\PdfSideViewer.rc`; never add an RT_MANIFEST there (the
  manifest is embedded via the vcxproj `<Manifest>` item, a second copy fails the link).
- MuPDF link: only `libmupdf.lib + libthirdparty.lib + libresources.lib` (the other libs the mupdf
  solution produces are unreferenced); `libresources` exists only in Release and is shared by Debug
  via a fallback library path; the mupdf projects declare v142 and are rebuilt with the newest
  toolset installed (see above). `mupdf.sln` carries real `Debug|ARM64` / `Release|ARM64`
  configurations for all three, with `libresources`' Debug mapped onto its Release, exactly the
  fallback the app project already had.
- Unpacking the MuPDF tarball: it holds four SYMLINKS (freeglut demos, the zxing-cpp python and
  rust wrappers), none of them part of the Windows static libs, and `tar` cannot create a symlink
  without `SeCreateSymbolicLinkPrivilege`. With Developer Mode off that is
  `Can't create ... Invalid argument` plus a non-zero exit, while everything else extracts fine, so
  `get-mupdf.ps1` excludes those two subtrees by name and then VALIDATES the tree (sln, fitz.h,
  draw-device.c, mujs.h) instead of trusting the exit code. Do not "fix" this by demanding
  Developer Mode.
- `get-mupdf.ps1` skips the download when `vendor\mupdf` is already there, so it also compares
  `FZ_VERSION` from `include\mupdf\fitz\version.h` with `-Version` and refuses a stale tree: after
  a version bump, DELETE `vendor\mupdf` and re-run. The pin is 1.28.2 (1.29 does not exist; the
  2.x/3.x tags in the mupdf repo belong to subprojects, not to MuPDF releases).
- The CRT is STATIC (`/MT`, `/MTd` in Debug) and must stay that way: the product is one exe with
  no redistributable, which is what the home page promises. With the MSVC default (`/MD`) the exe
  imported `MSVCP140.dll` + `VCRUNTIME140.dll`, a dependency whose REQUIRED VERSION moves with the
  toolset that built the release, and since the toolset is now "the newest installed", a build
  machine upgrade would silently raise the bar on every user. Both halves are load-bearing: the
  app sets `<RuntimeLibrary>` itself, and the vendored MuPDF projects (set to `/MD` in 115 of
  their configurations) are rebuilt with `scripts\static-crt.props`, injected by `get-mupdf.ps1`
  as `/p:ForceImportBeforeCppTargets` so nothing under `vendor\` is edited. That import is
  conditioned on `Exists()` by `Microsoft.Cpp.Current.targets`, so a missing props file would be
  skipped in SILENCE: `get-mupdf.ps1` refuses to start without it and, after building, asks
  `dumpbin /directives` what the Debug `libthirdparty.lib` actually declares (`LIBCMTD`, never
  `MSVCRTD`; Release is LTCG and carries no directives at all, and a non-zero `dumpbin` exit is
  itself a refusal). The marker is DELETED before the first MSBuild of that platform and rewritten
  only after the probe passes: written-after-only, it would survive a failed build or a caught
  regression and keep vouching for the libraries that run just overwrote. It names the MuPDF
  version it covers. Mixing the two CRTs is `LNK4098` plus two heaps, and pre-switch libs are
  indistinguishable by name, so the marker is checked BOTH by `build.ps1` (contents and version
  against `FZ_VERSION`, refusing anything unreadable rather than waving it through) and by a
  `BeforeTargets="ClCompile"` target in the vcxproj that reads it too, because the IDE and a plain
  `msbuild PdfSideViewer.sln` never go through the script.
- Multi-value script parameters (`-Platforms x64,ARM64`) are plain `[string[]]` normalized by
  `Expand-PlatformList`, never `[ValidateSet]`: `pwsh scripts\foo.ps1 -Platforms x64,ARM64` runs
  through `-File`, which cannot pass an array, so the whole thing arrives as ONE literal and the
  validation fails with the absurd complaint that `"x64,ARM64"` is not in the set `"x64,ARM64"`.
  It works under `powershell` (5.1) only because that host parses the line as code.
- `thirdparty\synctex\` (SyncTeX reference parser) IS tracked in git, unlike `vendor\`. The app
  compiles it plus the four zlib `gz*.c` from `vendor\mupdf\thirdparty\zlib` (libthirdparty builds
  zlib WITHOUT the gzFile API: if a future MuPDF adds it, drop the app copies or face LNK2005).
  Those C files build with warnings off and a force-included `synctex_msvc_compat.h` supplying
  `ATTRIBUTE_FORMAT_PRINTF` and, CRITICAL, `#undef`ing `UNICODE/_UNICODE`: the parser calls generic
  shlwapi macros (`PathFindFileName`) with `char*` buffers, and the W variants silently break
  `.synctex` name resolution (only a pointer warning in C, suppressed by design).

## Testing

No unit-test suite. Verification is end-to-end: launch the exe with `testdata\` PDFs, drive it by
posting Win32 messages (WM_MOUSEWHEEL with MK_CONTROL for zoom, WM_COMMAND with the `IDC_*` ids,
WM_VSCROLL, `TVM_*` to the outline tree), assert via GetScrollInfo, window titles, counter text,
clipboard and PrintWindow captures. Rules for test scripts:

- Call `SetThreadDpiAwarenessContext(-4)` FIRST: this dev machine's monitor is 175% (168 DPI) and
  PowerShell is DPI-unaware, so un-aware coordinates/captures are virtualized at 96 DPI (a past
  source of phantom "bugs").
- The exe under test is `build\<platform>\<config>\`, with `<platform>` the HOST architecture
  unless the suite is given `-Platform`: on Windows on ARM a hardcoded `x64` drives an emulated
  build (or, more often, one that was never compiled) while the native one sits next to it.
- Set `PSV_SETTINGS_DIR` to a scratch dir before launching: it overrides where settings.ini lives,
  so the real `%APPDATA%\PdfSideViewer\settings.ini` is never touched (suites that hit the real file
  wiped the user's MRU lists whenever a user launch overlapped a test window). Deleting the TEST
  settings file needs a RETRY loop: a scanner holding a handle turns it into delete-pending and the
  file stays visible for a moment.
- One instance at a time, and CHECK first: a foreign (user) instance receives FindWindow-posted
  commands, so abort if `Get-Process PdfSideViewer` is non-empty. The exe must exit with code 0
  after a WM_CLOSE POSTED TO THE FRAME HWND - never `Process.CloseMainWindow()`: .NET picks the
  first visible unowned top-level in z-order, and a transient tooltip SysShadow (TOPMOST, visible,
  ownerless; keyboard focus parked on a toolbar keeps a tip up with no mouse) outranks the frame
  and eats the WM_CLOSE. Restore the user's clipboard if a test touches it.
- `scripts\test-sync-points.ps1` is the in-repo reference suite (sync points); it also encodes the
  PowerShell P/Invoke pitfalls: `$null` coerced to `""` for string parameters (declare NULL-able
  FindWindow arguments as IntPtr) and the startup/dialog races (poll for children after FindWindow,
  wait for the goto dialog's prefill before writing to it).

## Architecture

**Threading contract (load-bearing): the UI thread never calls MuPDF; Direct2D is only used on the
UI thread.** Each pane owns a `Document` (`engine/Document.*`) with one worker thread holding a
cloned `fz_context` (base context + shared locks in `engine/MupdfLib.*`). The worker owns the
`fz_document` exclusively, interprets pages into cached display lists and serves a job queue (Open /
Render / TextPage / Links / Search) with urgent jobs pushed to the front. Results are
heap-allocated structs posted to the pane HWND via `WM_PSV_*` (receiver takes ownership).
Selection/link hit-testing and search highlighting run UI-side on plain-C++ models extracted by the
worker, never on fz objects. Each pane also owns a `util/FileWatcher` thread (auto-reload) watching
the document's parent directory and posting `WM_PSV_FILE_CHANGED` (wParam = the watch GENERATION,
bumped per Watch: a post from the previous watch of the same HWND must not read as a change to the
new document, and joining the old thread cannot retract it; no heap payload, outside the drain
range); debounce, deny-write stability probe and the reload itself (via the view-preserving
`OpenDocumentWithView`) are UI-side.

View pipeline (PaneWindow.cpp): `PageLayout` computes a continuous vertical layout in "content px"
quantized EXACTLY like the worker's `fz_round_rect` on origin-normalized bounds, so page/tile
bitmaps blit 1:1 with no resampling (drift shows up as blur or tile seams). Pages larger than
~1.5×2048px are tiled (`2^res` grid); a capped whole-page preview backs unrendered tiles. Fit modes
recompute zoom per relayout from bar-INDEPENDENT metrics (window rect, not client rect): deriving
fit from the client width feeds back into scrollbar visibility and recurses WM_SIZE unboundedly.

Sync (`view/SyncController.*`) is the product's reason to exist (PDF Architect fails exactly here):
never degrade it to pixel offsets, and test changes with different page formats and different zoom
levels per pane. Positions are exchanged in page units (pageIndex + fraction at viewport center),
never pixels; the pairing is per-slot delta anchors captured at lock time, relative to the
reference slot (the first JOINED pane: one whose DocumentOpened the controller has processed - a
restoring pane holds a document but must not anchor, follow or lead until its view settles) and
confined to the joined subset, so an empty pane never suspends the loaded panes' sync; the
anchors are optionally generalized by a list of WinMerge-style sync points (WHOLE-page
tuples, one page per slot, strictly increasing in EVERY active coordinate; empty map
= bit-identical plain-anchor behavior; Alt and re-lock recapture ONLY while the map is empty; map
cleared on every DocumentOpened, auto points re-derived by MainWindow after a same-path reload,
permuted across Swap Panes via a parked map). With alignment gaps ON (default, `[sync] showGaps`)
the layouts gain WinMerge-style empty gap slots and sync is IDENTITY on virtual SLOT coordinates
(the follower scrolls through its gaps); gaps OFF = piecewise-constant integer delta with the
follower waiting at section ends. PageLayout is slot-based (slot = real page or gap; fit inputs and
every render/goto/counter consumer stay real-page; persisted scroll offsets are normalized to the
no-gap space). Every map mutation fires SyncController's map-changed callback; MainWindow rebuilds
gaps + markers for every pane inside ApplySilently (reentrancy); each segment contributes
max(interior) slots to ALL panes, with the gap silhouettes borrowed from the pane that supplied that
maximum. Auto-generation matches hierarchical numeric bookmark keys via `util/OutlineNumbering`.

**Pane slots** (`PaneSlots.h`): the frame owns a FIXED array of three slots in visual order
(`kSlotLeft`, `kSlotCenter`, `kSlotRight`) of which only some are ACTIVE. `m_paneCount` is 2 by
default (active set {left, right}, centre pane never created) and 3 in the optional three-pane
mode (`[window] paneCount`, View ▸ Two/Three Panes, or implicitly from File ▸ Open Centre and from a third
command-line argument). `SetPaneCount` creates/destroys the centre pane, wires it through the same
`ConfigurePane` used at startup, and CLEARS the sync map: a point tuple carrying a stale centre
coordinate would break the all-coordinates monotonicity the gap arithmetic relies on. ORDER is
load-bearing (a Codex review caught the use-after-free): clear the map FIRST (the empty-map
recapture walks the controller's CURRENT set, so every pane in it must still be alive), install
the new set in SyncController, and only THEN destroy the centre pane. Shrinking parks the centre
session in its fallback and clears `m_lastDoc[center]`; growing REOPENS the park (which also
re-restores the trio's remembered sync points via the pathChanged flow), Close Session wipes it,
and it survives restarts because [center] is always read, written while it holds a path, and
deleted as a section otherwise. Slot indices never move
when the count changes, which is what keeps the settings sections (`[left]`/`[center]`/`[right]`,
`kSlotKeys`), the sync-point tuples and the per-slot session/fallback state meaningful across a mode
switch. Walk panes with `for (slot...) if (SlotOn(slot))` (visual order) or `ForEachPane`; never
assume two. Everything that names a pane is a PaneSlot: the `-open-*` verbs (an inactive slot
switches the mode ON, so a verb always lands) and the pane child ids
(`kPaneChildIdBase + slot`, so left 100, center 101, right 102 - the E2E scripts address them by
`GetDlgItem`). Second-instance handoffs (Explorer verbs, forward search AND a plain relaunch)
travel as ONE versioned XML payload over WM_COPYDATA (`util/IpcXml.*`, dwData 'PSVX', XmlLite on
both ends: OS component, no COM init, DTD prohibited plus a depth cap on hostile input): the slot
is the WORD `left`/`center`/`right` (= `kSlotKeys`), never an integer, and an unknown
version/command is simply UNHANDLED, so the sender cold-starts and a mixed-version handoff
degrades to a new window instead of mis-slotting. `<session/>` is the whole LAUNCH
(`[window] singleInstance`, off by default): one command for the slots the launch NAMES (the
others keep what they show, like the cold start and a partial drop), since three
`<open/>` sends would be three retargets, three MRU entries and three sync-map clears for one
action; no attributes at all means "just come to the front"; the payload carries ABSOLUTE paths
(positional arguments are absolutized where `wWinMain` reads them - every live comparison and
key wants the rooted form long before any save - and the receiver resolves
nothing) and the RECEIVER decides whether to serve it, because the file can only be as current
as the last write while `m_singleInstance` always is. Two consequences that are NOT optional:
the Options dialog persists a change to that one setting immediately (the process a decline
cold-starts reads the file, and would otherwise re-adopt - and re-persist - the role the user just
turned off), and a plain cold start serializes on `launch.lock` in `UserLockDirectory()`, held
across `Create` and released as soon as the frame exists, because the probe and the window are
~200 ms apart and simultaneous launches would each start one. The SENDER reads the preference
once, to decide whether to OFFER at all and whether to serialize itself (so the default never
pays a synchronous send to a busy window); serving stays the receiver's. Every probe is
`MainWindow::FindLiveFrame`: a frame that set `kClosingProp` at `WM_CLOSE` is enumerable for
seconds but is neither a receiver nor "a viewer up", and treating it as one made close-and-reopen
come up empty. An unknown switch is not a plain launch (it must never be handed over as a
document), and a `<session/>` naming what a pane already shows leaves that pane alone.
Structural checks (shape, caps, closed vocabulary) live in `IpcXml::Parse`; SEMANTIC checks
(rooted paths, line range, active-set slot) stay in `MainWindow::HandleCopyData`. With several
windows up (File ▸ New Window) `FindWindowW` names only the topmost, which is the right convention
for the verbs but not for forward search (it RETARGETS a pane, so the wrong window loses its
document, and the delivery raises that window so
the next build picks it again): the sender therefore offers `<forwardprobe/>` to each frame in
z-order first, taken only by a window whose pane already holds that pdf and declined before any
foregrounding, then falls back to the plain `<forward/>`. It is a new ELEMENT, never an attribute
on `<forward>`: unknown attributes are IGNORED by design (v1's extension point), so an older
receiver would take a probe for a real request. The ONE exception is the command line's
POSITIONAL order, which is Beyond Compare's `left right [center]` and therefore needs
`kCliSlotOrder` in main.cpp; nothing else may reuse that order. The two-pane and three-pane splits are stored SEPARATELY (`splitRatio` vs
`splitRatio3Left`/`splitRatio3Center`): one shared value would drag a 50/50 split into the
three-pane layout as 50/33/17 on the first switch. `MatchOutlineNumberings` takes N outlines and returns rows of indices for the
keys present in ALL of them (a join on a canonical key, so more documents just means a smaller
intersection; with two it is identical to the pairwise version it replaced). The MRU (`[mru-pairs]`, still that
section name) and the sync-point memory (`[sync-points]`) are both keyed by the PER-SLOT paths
(`kSlotKeys`): the centre key is optional, so an entry written before the three-pane mode still
loads, an empty slot is deleted rather than blanked, and a session's pane count comes back with it.
Manual points serialize one page per ACTIVE slot ("l:r" or "l:c:r"), and an entry whose arity does
not match the current arrangement is dropped on restore instead of being misread. `PaneWindow` destroys its own HWND in its destructor (a pane can now die
while the frame lives on) and clears `m_hwnd` on WM_NCDESTROY.

MainWindow owns the frame, menu bar (incl. MRU submenus: recent files + recent left/right pairs,
recorded centrally on DocumentOpened, persisted in `[mru-files]`/`[mru-pairs]`), toolbar (Segoe MDL2
glyph imagelist, `util/GlyphIcons.*`), status bar (page/zoom per pane + sync state), splitter, find
bar, outline sidebar, fullscreen (F11/Alt+Enter; hides the chrome without touching the persisted
flags; SaveSession must use the pre-fullscreen placement), session persistence
(`%APPDATA%\PdfSideViewer\settings.ini`, own UTF-16 INI reader/writer, not the
`GetPrivateProfile*` APIs: Save serializes the WHOLE file in memory, writes it to a uniquely named
temp sibling with checked byte counts and swaps it in with ONE same-volume rename
(`MoveFileExW(REPLACE_EXISTING|WRITE_THROUGH)`, NOT `ReplaceFileW`: that one carries the target's
ACL/attributes onto the replacement, worthless for a file that inherits the same ACL from the
profile directory, and buys two documented PARTIAL failure states in which the canonical name is
deleted or renamed; a rename has none, so no backup and no startup recovery are needed - and if a
provider ever left the canonical name missing, the complete temp is kept for a MANUAL rename,
never adopted automatically (a crash-truncated temp is indistinguishable from a whole one) and
only until some run recreates settings.ini: forensic residue, not a recovery slot;
declared security model: the settings DIRECTORY is the boundary, so a per-file DACL or EFS state
does NOT survive a save, and since `[synctex] inverse` is trusted input that reaches
ShellExecute/CreateProcess, whoever can write the directory can run code as the user - which is
why an ELEVATED instance refuses inverse search outright and the manifest pins asInvoker),
the three LIST-shaped fields (`[mru-files]`, `[mru-pairs]`, `[sync-points]`) are the ONE
thing a save merges rather than overwrites, inside that same lock: a rollback there destroys
hand-placed work instead of reverting a preference. The merge is three-way against
`ListSnapshot`, the lists this process last agreed with the file (`MainWindow::m_listsAtLoad`,
advanced only by a save that returned true), because a plain union cannot tell an entry another
window ADDED from one this window REMOVED - and Clear the Recent Lists, a dropped missing file
and an emptied sync map all have to keep meaning what they say, in BOTH directions: an entry the
file dropped while ours still equals the baseline is THEIR removal and goes too; additions rank
before the entries everybody had, or a full list evicts what a sibling just recorded at the cap;
a missing file is not "they removed everything" (`theirsKnown`); Clear re-baselines the two MRU
lists from the file first;
cleanup RECONSTRUCTS the names our OWN pid can
produce (`settings.ini.<pid>.<0..63>.tmp`) and deletes those, matching nothing and dating
nothing: a foreign temp is never touched, which is the accepted cost of having no name grammar
and no staleness clock. Ranges live in `AppSettings::Normalize`, run by BOTH Load and Save
(on a copy), so no save can persist a value the next start would refuse; Normalize also ROOTS
every persisted path (panes, MRU, sync-point keys) - new ones arrive absolute from every entry
point, so this is the load-time MIGRATION of relative-era files, and the reason no MainWindow
save site normalizes anything itself. Load reads the whole
file through ONE handle - dozens of independent profile reads are individually coherent but can
straddle a concurrent swap, and the hybrid would be re-persisted; writers serialize best-effort
via a lock file, `util/ScopedFileLock.h`, chosen over a named mutex: profile ACL, crosses RDP
sessions, no predictable kernel name to pre-create; semantics stay last-close-wins, and a
DOWNGRADE round-trip drops keys the older build does not know), and routes pane
`ViewEvent`s to SyncController, the outline, the status bar and the
menu/toolbar checked state (`UpdateCommandUi`).

## Invariants that came from real bugs (see also docs/DESIGN.md)

- `UpdateCommandUi` is NOT called on `ViewEvent::Scrolled` (menu/toolbar churn per wheel
  detent). Every checked state must therefore depend on zoom mode, focus or a command - with
  ONE exception, the sync-point toggle, which asks "are the pages in view a point of the map"
  and so moves with the scroll: it has its own `UpdateSyncPointButton`, change-guarded against
  a cached 0/1 so an unchanged answer sends no `TB_CHECKBUTTON`. Anything else that needs the
  scroll position in the chrome belongs there too, never in `UpdateCommandUi`.
- A launch-scoped suppression of the session restore (File ▸ New Window and `-new-window`, plus
  ANY launch that finds a LIVE window of `kClassName` already up: what the restore would reopen is
  on screen already) must NEVER reuse `m_restoreSession`: `SaveSession` persists that member, so the
  suppression would turn into the user's preference. `Create` takes `startEmpty` and derives a
  local effective flag. The saved WINDOWPLACEMENT is skipped on `startEmpty` specifically, not on
  the effective flag: a restore-less launch still applies it today, and a second window landing
  pixel-exactly on the first reads as "New Window closed my documents". Anything else that reads
  the saved session must be gated on the EFFECTIVE flag - the forward-search cold start's "the
  session already holds this pdf" shortcut would otherwise park a request in a window that opens
  nothing.
- `m_fallback` holds a launch SEED for every slot (filled from the saved sections whatever
  `restore` says, so a restore-less window cannot blank the stored panes at its own
  `SaveSession`), and the centre slot ALSO holds the park a shrink writes. Only a park may be
  reopened when the mode grows back to three, and only `m_centerParked` tells the two apart:
  launch-scoped, initialized to "this launch ADOPTED the saved session" (the effective restore
  AND no command-line documents: with `anyFile` the CLI wins and none of the session is on
  screen), set by the shrink when it really parks something, cleared with the fallbacks by Close
  Session. Callers that fill the centre themselves (Open Centre, the `-open-center` and
  `<session/>` handoffs, a three-file drop, a three-document recent session) pass
  `SetPaneCount(3, false)`, or the park opens - worker, watcher and an MRU entry - just to be
  replaced; only View > Three Panes wants the reopen.
- The pane header strip is painted OVER content that hit testing still reaches (`ContentOrigin`
  shifts by `HeaderPx`, `PageLayout::HitTest` has no viewport clip), so every input entry point
  tests `InHeaderStrip` first and does nothing there. Only the in-flight selection drag keeps
  reading the band, as its auto-scroll-up area, and the DOUBLE click, which fires the pane's
  `m_onOpenRequest` (the empty pane's placeholder gesture, on a loaded one). Its hover tooltip
  shows the full path exactly when `HeaderStripText()` differs from the path; that function is
  also what the strip DRAWS, and it must stay the single source or the tip starts lying about
  whether anything was cut.
- Any `PeekMessage` drain loop must re-post a swallowed `WM_QUIT` (it bypasses ALL filters).
- Publish `Document::SetWantedRange` BEFORE issuing render requests; every request/latch
  (`pendingId`, `failedScale`) must be released by a posted result or reset on device loss, or pages
  go permanently blank.
- Results are gated by generation/searchId (`m_openGen`, `m_searchSeq`), not by path or needle echo:
  re-opening the same file must not resurrect stale results. A search query is the
  `(needle, Document::SearchOptions)` PAIR, and `PaneWindow::StartSearch`'s unchanged-query
  early-out compares both: comparing the needle alone silently swallows every option toggle.
  In REGEX mode typing runs nothing (every prefix of a pattern is a pattern, and mujs has no step
  budget): the query is confirmed with Enter, which needs `StartSearch`'s `force` to get past that
  same latch. Never make Enter force UNCONDITIONALLY - it would reset the match list on every
  step. `m_findRegexPending` is what tells "typed but never run" from "already run", and only an
  actual run clears it: the edit box keeps its text when the bar closes, so `ShowFindBar`'s
  re-issue (which exists to move the highlights on a retarget) must skip an unconfirmed pattern.
- Regex search is mujs, which recurses once per character consumed and cannot be cancelled. Three
  things keep it standing and none is optional: `FZ_SEARCH_KEEP_LINES` (bounds `.` to a line),
  `/STACK 8388608` in the vcxproj (bounds the atoms that DO cross newlines, and lets mujs's
  `REG_MAXREC` fire instead of being overrun - at the 1 MB default `[^Z]*` on a dense page is a
  STATUS_STACK_OVERFLOW that `fz_try` cannot catch), and confirm-on-Enter. `dumpbin /headers` must
  read `800000`. An invalid pattern is probed ONCE per search with `fz_new_search`, worker-side:
  the per-page `fz_catch` exists to skip DAMAGED pages and would otherwise report "0 hits".
- `Document::Shutdown` returns false when it gave up waiting for the worker (a nested-quantifier
  pattern runs unbounded with nothing to abort it). The detached thread still owns every member of
  that `Document`, so the owner must LEAK it - `PaneWindow` holds it by `unique_ptr` and
  `release()`s it on `m_docAbandoned`. Destroying it instead is a use-after-free; the leak is the
  price of exiting and saving the session instead of hanging on `join()`.
- Toolbar `BTNS_AUTOSIZE` label widths are measured ONCE, at `TB_ADDBUTTONSW` time, with the font
  of that moment, and under PMv2 comctl32 swaps its per-DPI font in AFTER `WM_DPICHANGED` returns
  (`TB_AUTOSIZE` does not re-measure): never patch a labeled toolbar in place on a DPI change -
  the command toolbar is recreated (`RebuildToolbarInBand`) and the menu band re-adds its buttons
  on every font change (`MenuBand::SetFont`).
- The pane canvas takes its colors from `GetSysColor` ONLY under high contrast
  (`PaneWindow::Themed`): the classic system colors do not follow the light/dark personalization,
  so reading them unconditionally would flatten the dark theme to grey. Probed with
  `SPI_GETHIGHCONTRAST` (no registry key exists), refreshed on `WM_SYSCOLORCHANGE` AND
  `WM_THEMECHANGED`, and `SetHighContrast` repaints unconditionally: switching between two HC
  themes changes every color without changing the on/off answer. The page slab stays WHITE in
  every mode, so the three overlays drawn ON it (selection, search, SyncTeX flash) keep their
  alpha in HC and change only hue - an opaque fill would erase the glyphs it exists to emphasize.
  Everything else in HC is flat: both stock HC themes give `COLOR_BTNFACE` and `COLOR_WINDOW` the
  same value, so the header/tick hairlines ARE the separation and they (and the page border) must
  land on WHOLE pixels, or a half-covered line is exactly the blending HC rules out.
- `ID2D1RenderTarget::GetSize()` returns DIPs even in `D2D1_UNIT_MODE_PIXELS`; use the client rect
  or `GetPixelSize()`.
- Device-loss recovery uses `DxResources::Generation()` so one pane never discards the device the
  sibling just rebuilt; recovery retries are backoff-limited.
- fz_try is setjmp-based: `fz_var` every local mutated inside and read after; keep destructible C++
  objects out of fz frames; drop fz objects in `fz_always`.
- `TBSTYLE_FLAT` only INSIDE a rebar band (there `FLAT|TRANSPARENT` is the required pattern: the
  rebar paints the band background); never on a toolbar whose parent paints nothing under children,
  where flat = a black band.
- The menu bar is a MenuBand toolbar in rebar band 0; the `HMENU` is built but NEVER attached to the
  window (fullscreen just hides the rebar), so `GetMenu` returns nothing and menu state can only be
  refreshed from `WM_INITMENUPOPUP` (which `TrackPopupMenuEx` does deliver to the frame): Edit ▸
  Copy follows the selection and Find Next/Previous follow the match list, and neither of those
  posts a view event. MainWindow owns the HMENU and every WM_COMMAND; MenuBand
  owns tracking (WH_MSGFILTER hook scoped to the track loop, EndMenu+retrack for hover/arrow
  switches; the Alt+scroll SC_KEYMENU swallow stays FIRST). Tracking never starts inside
  TBN_DROPDOWN (posted kMsgTrack: comctl32 paints the dropped button hot while the notify is in
  flight); the hook hit-tests `MSG::pt`, never `GetMessagePos()` (stale in menu loops); the subclass
  swallows WM_MOUSEMOVE while tracking (synthetic reposts would re-light the previous button).
- Rebar bands are addressed by RBBIM_ID, never by index (unlocked, the user reorders them). comctl32
  forces RBBS_FIXEDSIZE bands to the end of their row on EVERY layout: the page box holds the bit
  only while row-last (ApplyPageBoxFixedSize); RBN_HEIGHTCHANGE re-runs Layout behind the
  m_layingOut guard; the menu chevron popup must RemoveMenu its shared submenus before DestroyMenu.
  USECHEVRON clips the CHILD under cxIdeal and band borders are exposed by no API: the menu band cx
  is measured (UpdateRebarBandSizes), never ideal+constant. The measure needs the band VISIBLE (the
  rebar never lays out a hidden band's child): full screen hides the menu band unconditionally, so
  the measure is skipped there and re-run when full screen exits. Hiding a band also makes comctl32
  MERGE its row into the next one (the next band's RBBS_BREAK is cleared for good): full screen
  snapshots the band layout at entry, forces its own (ApplyFullscreenBandLayout: one locked row,
  page box right-aligned via FIXEDSIZE, lock setting overridden - SetRebarLocked only records the
  setting while full screen), restores the snapshot at exit (lock styles FIRST, then
  ApplyRebarLayout: the snapshot cx values include the user's gripper state), and
  SerializeRebarLayout returns the snapshot while full screen so a session saved there keeps the
  real layout.
- Cross-process E2E: `SetWindowText`/`GetWindowText` on another process's control DO NOT deliver
  WM_SETTEXT/WM_GETTEXT (SetWindowText even returns success, touching only the caption cache); test
  scripts must SEND `WM_SETTEXT` explicitly.
- `wWinMain` clears `ELECTRON_RUN_AS_NODE` before anything can spawn a child. Started FROM VS Code
  (its debug launcher, or an extension launching an external viewer) we inherit it, every process we
  start inherits our block in turn, and Electron reading it boots as plain Node: the `vscode://`
  inverse-search handler then rejects `--open-url` and exits, so Ctrl+click silently does nothing and
  `ShellExecuteW` cannot report it (the process DID start). Only that variable - the `VSCODE_*` ones
  are harmless. Do not "clean up" this call: launched from Explorer the bug is invisible.
- Any epsilon meant to attribute a PAGE from a fractional sync position must survive the
  page->pixel->page round trip (scrolls quantize to whole pixels): `MapTarget`'s wait clamp is 1% of
  a page for this reason; 0.0001 parked the center ON the boundary and the counter flipped to the
  next page under 96-DPI RDP metrics.

## Conventions

- Path splitting and plain file existence/removal go through `<filesystem>` (`fs::exists`,
  `fs::remove`, `fs::is_directory`, `path::filename`/`parent_path`), always the `error_code`
  overloads. The Win32 call stays only where the standard cannot express the requirement, and
  each such site says why: `MoveFileExW` in Settings.cpp (`std::filesystem::rename` adds
  `MOVEFILE_COPY_ALLOWED` and cannot ask for `MOVEFILE_WRITE_THROUGH`), `CreateFileW` for the
  settings read (iostreams open with `_SH_DENYNO`, so no `FILE_SHARE_DELETE` and a concurrent
  atomic swap would fail), `GetFullPathNameW` (lexical, collapses `..`, does not touch the disk:
  neither `absolute` nor `canonical` does that), and `DirOf` in SyncTex.cpp (its consumer needs
  a prefix with NO trailing separator, which `parent_path` does not give at a root).
- clang-format-ish 100 columns, 4 spaces; comments explain constraints, not what the next line does.
  The maintainer communicates in Italian.
- Every user-visible string goes through `util/Strings.h`: an X-list with one column per language,
  in Lang-enum = language-id = code order: en (en-GB), it, de, fr, hu, uk, ro, pt (pt-PT), el,
  es (es-ES), pl, nl, cs, sv. The menu displays them alphabetically by native name. English is the
  default and what E2E tests assert against. Engine-level error strings (engine/Document.cpp) stay
  English: workers cache them in result structs. The About box's first line is the one deliberate
  exception in the UI: product name, version and build architecture (`PSV_ARCH_WSTR` in
  MainWindow.cpp, 7-Zip style `PDF Side Viewer 0.9.6.0 (arm64)`) are proper names, and the
  architecture names are the ones Microsoft, winget and the release assets use. Any target other
  than x64/ARM64 is an `#error` there, not a new label.
- `enum CommandId` in MainWindow.h is the single registry of WM_COMMAND/accelerator ids (menu,
  toolbar and accelerators reuse the same ids; 1017..1019, 1025..1026, 1056..1058 and 1059..1072
  (the language group, in Lang-enum order; 1023..1024 retired) must stay contiguous for
  CheckMenuRadioItem; 1030+/1040+ are the MRU ranges, kMruMaxEntries slots each, dispatched as
  ranges in WM_COMMAND). Control ids live in a separate >= 2000 space (2001 page box, 2100+ Options
  dialog, 2201 goto dialog, 2300+ menu band, 2400+ sync points dialog) so they can never collide
  with command dispatch.
- Session settings are versionless: add keys with safe defaults, never repurpose existing ones.
  `[defaults]` holds the new-document defaults (pane count, scroll mode, zoom mode, sync locks),
  applied when session restore is off and to every fresh OpenDocument. `[defaults] paneCount` and
  `[window] paneCount` are NOT the same thing: the first is what a launch without session restore
  starts with (and what File ▸ Close Session returns to, in both directions), the second is the
  arrangement the last session happened to have.
