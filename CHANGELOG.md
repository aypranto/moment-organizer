# Changelog

All notable changes to Moment Organizer are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/).

## [1.13] — 2026-12-11 (32-bit support added 2026-12-12, same version)

### Added

- **32-bit Windows support.** The same v1.13 source is now also built as
  a 32-bit (PE32) exe for 32-bit Windows Vista / 7 / 8 / 8.1 / 10 / 11,
  with identical features. Each build embeds an architecture-specific
  manifest (`amd64` / `x86`). The installer is now combined: one Setup
  (`MomentOrganizer-Setup-v1.13-combined.exe`) detects whether Windows
  is 32-bit or 64-bit and installs the matching exe; portable downloads
  are `MomentOrganizer-v1.13-64bit.exe` and
  `MomentOrganizer-v1.13-32bit.exe`. Previously 64-bit Windows only.

- **Undo Last Copy/Move.** After a COPY/MOVE batch finishes, an
  "UNDO LAST COPY/MOVE" button appears next to the safety note (hidden
  otherwise, hidden again after FIND or after Undo). It reverses only the
  last batch, in the same session, from an in-memory journal: after COPY
  it deletes the destination copies (skipped if missing or changed);
  after MOVE it moves the files back to where they came from (skipped if
  the original place is taken or the destination is missing). It never
  restores a file overwritten in Overwrite mode.
- **Multi-select camera models.** The Camera model dropdown is now a
  button that opens a checkbox list (All camera models, Canon, Nikon,
  Apple, Sony, Fujifilm, Panasonic). Any combination can be picked;
  COPY/MOVE respect the selection. CLI: `/camera:Canon,Apple`
  (comma-separated).
- **Google Takeout JSON sidecar dates.** A photo with no EXIF but a
  same-name `.json` sidecar (Google Takeout) is sorted by the JSON
  `photoTakenTime` timestamp instead of the file date.
- **Fuji RAF EXIF.** RAF files are now parsed (FUJIFILM header, embedded
  JPEG EXIF) for Date Taken + camera model. Tested on a synthetic RAF;
  a real RAF file from a Fujifilm camera has not been tested yet.

### Changed

- **Duplicate matching by contents is now byte-for-byte.**
  `/dupmatch:contents` compares the two files byte for byte (streaming)
  instead of comparing an FNV-1a hash.

## [1.12] — 2026-12-11

### Fixed

- **Re-running COPY/MOVE on an already-sorted folder no longer renames
  everything to `_1`.** A file whose destination path is exactly its own
  path is now skipped as "already sorted" (tested: re-sorting the same
  folder reports `SKIP (already sorted)` and creates no `_2` files).
- **Camera filter:** the filter list had Apple and Sony swapped vs the
  dropdown, so picking "Apple" filtered Sony photos and vice versa.
  The filter now also limits what COPY/MOVE process, not just the list
  shown (before, picking "Canon" and pressing COPY still copied every
  file).
- **HEIC/AVIF/WebP/CR3 EXIF dates are now read** (EXIF item /
  WebP EXIF chunk) instead of falling back to the file date.
- **Video dates:** MP4/MOV `mvhd` creation_time is UTC; it is now
  converted to local time, so a video shot after midnight local time
  lands in the right day's folder (tested: 00:30 Dhaka time now sorts
  into February 10, not February 9).
- **Destination pre-flight:** if the destination folder cannot be created
  or reached, the run stops with one clear message instead of one cryptic
  error per file. Same check for a user-defined No-EXIF folder.
- **UNC paths:** `ensure_dir_w` no longer assumes a drive-letter path,
  so `\\server\share\...` destinations can be created.
- **Rename loop:** if all 9999 `_N` names are taken, the file is counted
  as an error instead of being counted as renamed and then failing.
- **Thread handle:** after a MOVE, the app no longer closes the handle of
  the re-scan thread it just started.

### Added

- **CLI:** `/noexif:userfolder` + `/noexiffolder:"path"`, and
  `/from:YYYY-MM-DD` + `/to:YYYY-MM-DD` (date-range filter, previously
  GUI-only).
- **Feature parity re-check (free + paid):** 4 more folder structures —
  Month only, Date only, Camera/Year, Camera/Year/Month (11 presets
  total); CLI-only custom folder template `/template:"{YYYY}/{Month}/{DD}"`
  with tokens `{YYYY}` `{YY}` `{MM}` `{DD}` `{Month}` `{Camera}` `{Sep}`
  and `/separator:underscore|dash|none`; CLI `/camera:Canon|...|all` and
  `/dupmatch:contents` (a same-named file counts as a duplicate only when
  its contents match); GoPro `.thm`/`.lrv` companion files follow the
  JPG/MP4 checkboxes. Still missing by design: Undo of the last batch
  and multi-select camera models (both need a UI decision).

### Tested

- Wine 2026-12-11: CLI COPY 14/14, 0 errors; CLI direct MOVE 14/14,
  0 errors (source empty); re-sort of the same folder skips in-place
  files; video UTC test (v1.12 → Feb 10, v1.11 → Feb 9); CLI
  `/noexif:userfolder` and `/from`/`/to` verified; bad-destination
  pre-flight verified (one clear error, exit 1); parity: WebP EXIF and
  fake-HEIC EXIF read correctly, structures 7–10 correct, custom
  template correct, `/camera:Canon` copies Canon only,
  `/dupmatch:contents` skips identical content; GUI launches, layout
  matches the preview.

## [1.11] — 2026-12-11

### Fixed

- **MOVE across drives (error 17).** `MoveFileExW` is now always called
  with `MOVEFILE_COPY_ALLOWED`, so moving files between drives (e.g.
  D: → E:) works like Windows Explorer instead of failing every file
  with `ERROR_NOT_SAME_DEVICE` (code 17). Same-drive moves are still an
  instant rename. Nothing else changed.
- Tested (2026-12-11, Wine): CLI COPY 14/14 copied, 0 errors (source
  intact); CLI direct MOVE 14/14 moved, 0 errors (source empty
  afterwards, Unicode name `cafe_фото_照片.jpg` exact); GUI launches and
  the kindness popup shows. Cross-drive itself cannot be truly tested in
  Wine (one filesystem) — the fix is the documented Windows flag for
  exactly error 17, and Abu's real D: → E: test is the real verification.

## [1.10] — 2026-12-11

### Changed

- **Simplified MOVE — direct move only, no delete option.** The v1.9
  safety checkbox ("COPY FIRST, THEN DELETE (EXTRA SAFETY)") is REMOVED
  entirely. COPY copies only and the original stays in the source folder;
  MOVE is a direct move only (`MoveFileExW`, like Windows Explorer). This
  app does not delete files — there is no delete option anywhere. A small
  note under the COPY / MOVE buttons (and in About) says: "For safety, use
  COPY first, then delete the originals yourself if you want." The MOVE
  button subtext now reads "MOVE FILES OUT OF SOURCE FOLDER". Batch mode:
  `/safemove` is accepted but ignored. Nothing else changed.
- Tested (2026-12-11, Wine): CLI COPY 14/14 copied, 0 errors (source
  intact); CLI direct MOVE 14/14 moved, 0 errors (source empty
  afterwards); GUI light and dark screenshots show no checkbox and the
  safety note under COPY / MOVE, no white boxes in dark mode.

## [1.9] — 2026-12-11

### Added

- **MOVE mode choice.** MOVE is now a direct move by default
  (`MoveFileExW`, like Windows Explorer: same drive = instant rename,
  cross-drive = Windows handles it). A checkbox directly under the COPY /
  MOVE buttons, "COPY FIRST, THEN DELETE (EXTRA SAFETY)" (unticked by
  default, all uppercase), switches MOVE back to copy first, verify
  success, then delete the original. The MOVE confirm dialog now says
  which mode will run. COPY is unchanged. Batch mode:
  `/safemove:yes|no` (default no).
- Tested (2026-12-11, Wine): CLI direct MOVE 14/14 moved, 0 errors
  (source empty afterwards), CLI safe MOVE 14/14 moved, 0 errors, CLI
  COPY 14/14 copied, 0 errors (source intact), direct MOVE with
  `/dup:overwrite` 14/14, 0 errors; GUI FIND FILES found 14 (11 with
  EXIF, 3 without); the checkbox shows in Light and Dark mode.

## [1.8] — 2026-12-11

### Fixed

- **Dark mode fixed (no features removed, nothing taken away — only
  the look).** On real Windows the dark theme was inconsistent: the
  combo boxes (Folder Structure / Duplicates / No-EXIF / Camera model)
  and the date-picker fields stayed white, because those controls are
  painted by the Windows visual styles and ignore `WM_CTLCOLOR`; the
  "Images"/"Videos" group-box titles sat on the border and looked
  clipped. In dark mode only, the combos, date pickers and group boxes
  are now subclassed and their faces painted by the app in the dark
  theme colours (dark `#2c2c2c` background, light `#f3f3f3` text, dark
  chevron); group-box titles sit fully inside the box. Light mode is
  untouched — it still goes through the default themed painting.
  On Windows 10/11 the themed controls also get the
  `DarkMode_Explorer` theme (darkens combo buttons, checkbox glyphs
  and scrollbars; ignored on Vista/7/8 and under Wine) and the title
  bar gets the immersive dark-mode attribute (Win10 20H1+, loaded
  dynamically so older Windows is unaffected). The month-calendar
  popup of the date picker is drawn by Windows itself and stays light
  — a Windows limitation; the field itself is dark.
- Tested under Wine + Xvfb + Openbox (2026-12-11): dark main window,
  dark combos, dark date pickers, dark open combo dropdown, "Images" /
  "Videos" titles fully visible, dark list rows; light mode unchanged
  from v1.7. GUI FIND FILES found 14 (11 with EXIF, 3 without) under
  a UTF-8 locale; CLI batch test 14/14 copied, 0 errors, Unicode name
  exact. Everything else identical to v1.7.

## [1.7] — 2026-12-11

### Added

- **Windows Vista / 7 / 8 / 8.1 support (64-bit only).** The app already
  only used Vista-era APIs — the newest thing it calls is
  `IFileOpenDialog` (Vista+), and every imported function is
  Vista-era, verified from the import table. The manifest now declares
  the Vista supportedOS GUID as well as 7/8/8.1/10, and the API surface
  is pinned with `_WIN32_WINNT`/`WINVER` 0x0600 (Vista). The installer
  now refuses 32-bit Windows with a clear message, because the .exe is
  64-bit only (PE32+ x86-64).
- Tested under Wine in Windows 7, Vista and 8 modes (2026-12-11): CLI
  batch test **14/14 copied, 0 errors** in all three modes, including
  the Unicode file `cafe_фото_照片.jpg` with its exact name; GUI under
  Win7 mode: FIND FILES found 14 (11 with EXIF, 3 without), About shows
  "Moment Organizer v1.7" with the kindness message and the full
  disclaimer, no garbled characters.

### Changed

- The Win10-only PerMonitorV2 DPI element was removed from the manifest
  (system-DPI-aware only now). Trade-off: on Win10/11 multi-monitor
  setups the window may be slightly less crisp when dragged between
  monitors with different DPI. File size and sorting performance are
  unchanged (exe 216 KB, same as v1.6).
- Windows XP is **not** supported: it has no `IFileOpenDialog` and no
  Segoe UI/Consolas fonts. No real Windows Vista/7/8 PC was available
  here, so real old-Windows testing (folder picker, theme rendering,
  running the installer) is still untested.

## [1.6] — 2026-12-11

### Fixed

- Unicode filenames: the v1.5 batch test copied 13 of 14 files —
  `cafe_фото_照片.jpg` failed with Windows error 123
  (ERROR_INVALID_NAME). The name is damaged by Wine before the app
  ever sees it when Wine runs under a POSIX/C locale (non-ASCII UTF-8
  bytes lose their high bit, leaving illegal control characters). The
  app's file pipeline was already wide (W) APIs end to end — proved by
  the unmodified v1.5 exe copying 14/14 under `LC_ALL=C.UTF-8`. v1.6
  detects filenames containing control characters (impossible in a
  real Windows filename), skips the file, and logs a clear message
  instead of a cryptic error 123. Tested: UTF-8 locale 14/14 copied,
  0 errors, exact name in `2024/January/15/`; POSIX locale 13 copied,
  0 errors, 1 skipped with the clear message; MOVE under UTF-8 locale
  14/14 moved, 0 errors.

### Changed

- Cleaner, more transparent build to reduce antivirus false positives
  (the v1.4 installer was flagged 5/68 on VirusTotal by heuristic/ML
  engines — see `docs/VIRUSTOTAL-FALSE-POSITIVE.md`): the exe now has
  a proper application manifest (asInvoker, Windows 10/11
  compatibility, PerMonitorV2 DPI awareness, Common Controls v6), and
  the release exe is stripped of debug symbols (215 KB, was 877 KB).
  No code changed for this; no network code, no packing, nothing
  hidden.

## [1.5] — 2026-12-11

### Changed

- About dialog now shows the liability disclaimer (software provided AS
  IS, no warranty, author not liable for lost or deleted files; MOVE
  deletes originals after copying; back up first and test COPY on a
  small folder before using MOVE). Everything else unchanged from v1.4.

## [1.4] — 2026-12-11

### Changed

- Design reworked to match the approved UI preview (light `#f9f9f9` /
  white cards / ink `#1b1b1b` / accent `#0067c0`, Segoe UI, rounded cards,
  14px section gaps, equal-width COPY/MOVE buttons).
- Responsive layout for small (1000×700), medium (1280×860), large
  (1600×1000) and maximised windows, with a vertical scrollbar when the
  content is taller than the window.
- Installer icon fixed — `MomentOrganizer-Setup.exe` now shows the green
  folder logo in Windows Explorer instead of the default NSIS icon.
- "Use month as name" checkbox below Folder Structure replaces the old
  Month format dropdown. Checked (default): January, February…
  Unchecked: 01, 02, 03… Applies to all structures, the live preview,
  scan results, COPY/MOVE and batch mode (`/monthname:yes|no`).
- COPY subtext is now "KEEP ORIGINAL FILES" and MOVE subtext is
  "DELETE ORIGINAL FILES FROM SOURCE AFTER COPYING" — all uppercase,
  perfect grammar.
- The separate "Month as Name" folder structure was removed (7 structures
  now); its job is the checkbox.

## [1.3] — 2026-12-10

### Added

- Renamed to **Moment Organizer** (sorts photos and videos, not photos
  only). Green folder logo as the app icon everywhere.
- All image and video formats (incl. RAW, HEIC/HEIF, WEBP, AVIF).
- UTF-8 / Unicode filenames end to end.
- Modern Windows folder picker (IFileDialog).
- Sortable scan report, double-click to open, CSV export.
- Command-line / batch mode (headless).
- User-defined No-EXIF folder.
- Loader with progress %, counts, elapsed/ETA and Cancel on a background
  thread; virtual list view.

### Fixed

- Garbled non-ASCII characters in the UI (ASCII-only strings).
- Camera column no longer duplicates the make ("Canon EOS R6").

## [1.2] — 2026-12-10

### Added

- Real NSIS installer (Program Files, Start Menu/Desktop shortcuts,
  Add/Remove Programs, uninstaller).
- Light/Dark theme toggle, remembered in the registry.
- Year-only and Year/Month-only folder structures; month format
  January vs 01; From–To date range filter.

## [1.1] — 2026-12-10

### Fixed

- Mojibake in button and label text (replaced non-ASCII UI strings).

## [1.0] — 2026-12-10

### Added

- First release: native Win32 .exe, EXIF Date Taken sorting into
  Year/Month/Date folders, COPY/MOVE, duplicate rename, file-date
  fallback for files without EXIF.
