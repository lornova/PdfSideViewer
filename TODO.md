# PdfSideViewer TODO list

## Bugs to be fixed

- Some toolbar buttons render differently on Windows 10 and on Windows 11: the glyphs come from
  the system icon font (Segoe MDL2 Assets), which is not guaranteed to be consistent across
  Windows versions, and possibly not even across minor releases. Baking our own images (see the
  toolbar icon review below) would remove the dependency.

- A regular expression with nested quantifiers (`(a+)+b`) runs in exponential time inside mujs,
  which has neither a step budget nor any way of being aborted, so the pane freezes: its worker
  also serves renders, and nothing short of closing the application recovers it (that much works,
  because `Document::Shutdown` detaches the wedged worker after two seconds and the session is
  still saved). Reported upstream on 2026-08-06, both on the Artifex Bugzilla, and both halves
  now have upstream code (status as of 2026-08-17):
  - [bug 709616](https://bugs.ghostscript.com/show_bug.cgi?id=709616) (mujs work budget) is
    RESOLVED FIXED: mujs commit `e25a3977` adds a per-call `REG_RUNAWAY` flag to `regexec`
    (`REG_MAXRUN = 1<<20` instructions, then -1). It is OPT-IN per call and MuPDF's
    `find_regexp` in `source/fitz/stext-search.c` still passes only `REG_NOTBOL`, so the search
    path stays unprotected until MuPDF bumps its mujs submodule (master is at `e892c9f`, one
    commit short) AND ors the flag in there; the -1 already becomes `fz_throw(FZ_ERROR_ARGUMENT)`,
    which our worker reports as an invalid pattern. Both points were left on the two bugs.
  - [bug 709617](https://bugs.ghostscript.com/show_bug.cgi?id=709617) (`fz_cookie` on the search
    API) has a proposed patch by Robin Watts (branch `bug709617`, commit `0139fdd6`, not merged):
    `fz_match_stext_page[_cb]_with_cookie`, `fz_search_forwards/backwards_with_cookie`,
    `FZ_SEARCH_ABORT`. Tested here on the vendored 1.28.0 with a standalone harness: as posted the
    `do/while` in `fz_match_stext_page_cb_with_cookie` spins forever on abort (it only ends on
    `FZ_SEARCH_COMPLETE` and `fz_search_imp` returns ABORT without advancing), a one-line
    `&& res.reason != FZ_SEARCH_ABORT` fixes it and every configuration then returns; also
    `fz_search_stext_page_with_cookie` is used before its definition with no prototype (an error
    on GCC 14 / Clang 16). Reported back on the bug.
  - What to do here once both land in a MuPDF release: bump `get-mupdf.ps1`, pass a per-search
    `fz_cookie` from `Document.cpp` to `fz_match_stext_page_with_cookie` and raise `abort` from
    `Shutdown` and from a superseding search (today a search is cancelled only between pages),
    and map the runaway error to a "pattern too expensive" message instead of "invalid pattern".
    Until then any local fix means patching `vendor\mupdf`, which is not tracked in git and would
    have to be re-applied at every MuPDF bump.

## Improvements

- The Explorer verbs could get the same treatment as forward search: an `openprobe` round that
  prefers, in z-order, the first window whose target slot is EMPTY. With one window it is a
  no-op, so nothing changes for the common case. Deferred because, unlike forward search, the
  verbs have no semantically right target - only a convention - and "the window you were last
  in" is already a defensible one. It would also be the honest answer for `<session/>`, whose
  single-instance handoff retargets whichever window is topmost for exactly the same reason.
- Named sessions, ideally before 1.0, but only if a SIMPLE UI carries them: the moment it wants a
  list with buttons it has become the session manager below, and that is post-1.0. The motive is
  that File ▸ Recent Sessions is unusable in practice. `PathCompactPathExW` gets a 24-character
  budget per path in a three-document entry and compacts the MIDDLE, which is the directory, that
  is the only part telling two entries apart when the same file names live in several folders: the
  submenu shows nine rows of identical text. On top of that every COMPLETE arrangement is recorded
  by itself, transient ones included (the pair that existed while a trio was being assembled), the
  cap is nine, and nothing can keep the one entry that matters. A shape that would do: File ▸ Save
  Session As... (one edit box, next to Close Session) plus a Named Sessions submenu dispatched as a
  range like the MRU, over a new `[sessions]` section shaped exactly like `[mru-pairs]`
  (`kSlotKeys`, optional centre, an entry whose arity does not match the arrangement is dropped).
  Saving over an existing name replaces it, which is what keeps a delete button out of the dialog.
  Manual sync points come along for free: they are keyed by the path tuple in `[sync-points]` and
  the reopen restores them through the pathChanged flow. Two costs to weigh before starting: every
  new string is 14 languages wide, and the single-digit mnemonic caps a menu at nine entries, which
  is a poor cap for a list the user curates. The menu LABEL is worth fixing on its own either way,
  and independently of all this: strip the prefix common to the entries, or show the file names and
  put the full paths in the item tooltip.
- At standard DPI (100% scaling), the toolbar buttons in the find bar overlay look bold and not
  very legible. The likely cause is in `util\GlyphIcons.cpp`: both paths draw WHITE text on a
  BLACK DIB with `ANTIALIASED_QUALITY` and then use the grey value as the alpha coverage, but
  GDI's grayscale antialiasing is tuned for dark-on-light, so the inverted render is
  systematically heavier - worst at 96 DPI, where a stroke is one pixel. Cheap levers: a gamma
  LUT in `CellStrip::Finish`, and passing a `glyphPx` smaller than `cellPx` (the call sites
  pass the same value, so the em box IS the cell and nothing breathes). Supersampling would
  defeat GDI hinting, which is what keeps 16-px MDL2 sharp. Verifiable only at REAL 96 DPI
  (this machine is at 168), and any fix touches the main toolbar too, so it belongs with the
  icon review below.
- Move the search UI from the find-bar overlay into the toolbar (decided on 2026-07-26): the
  overlay exists only because the toolbar can be hidden. Feasible but the heaviest item by far,
  and it needs three decisions BEFORE any code: what replaces the overlay's POSITION as the cue
  for which pane is being searched (the counter could name the slot); what replaces
  `IsWindowVisible(m_findBar)` as the "a search is live" predicate, and when highlights are
  then cleared; and what full screen does, since it forces one locked row that a band with an
  EDIT box does not fit. Note the stated motive only half holds: the toolbar stays hideable
  afterwards, so the condition becomes "Ctrl+F must un-hide it".
- Review the toolbar icons and the application icon. Two known snags: the Windows 10 / Windows
  11 glyph inconsistency above, and "Open Centre" (E8AE, a frame with two edge bars) reading
  close to "Three Panes" (E90C plus its mirror, a frame with two dividers) when the toolbar is
  in icon-only mode.
- Clean up the status bar.

## Release tasks (1.0)

- Submit the manifest to winget-pkgs.
- Microsoft Store distribution: MSIX package, plus packaged-run detection in the app.

## New features (post-1.0)

- Session manager: a UI to organize the saved sessions, in the spirit of Beyond Compare's sessions
  panel - a list with rename, delete and reordering, what each entry holds, and an "update from
  this window" action. It is also where the recent list stops being a menu: recents become one
  auto-maintained group beside the named ones, which answers the label problem a submenu cannot.
- Touchpad support.
- Dark reading mode.
- Large-document scalability (opening is O(n) in the page count, the layout hits float precision
  around 2^24 content px, zoom is capped at 8x).
- CJK support: Traditional Chinese (zh-TW) only, never Simplified; needs the outline-numbering
  parser extended to 第N章 chapter headings plus a visual font smoke test.
