# Changelog

All notable changes to Moment Organizer are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/).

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
