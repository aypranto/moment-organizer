# Moment Organizer

**Sort photos and videos into dated folders by the moment they were taken.**

Moment Organizer is a free, open-source Windows app. Point it at a folder
full of photos and videos and it reads each file's real date taken
(EXIF Date Taken for photos, creation time for videos) and sorts them into
folders like `2024/January/15/` — with a modern Windows 11-style interface,
a real installer, and a command-line mode for batch jobs.

By **Abu Yousuf Pranto**. MIT licensed. No ads, no account, no licence key,
no internet needed.

## A request from Abu

> "This app is free, and I ask for nothing in return. But if you have the
> ability, please help someone else in my name - feed a hungry soul, support
> a needy family, or donate to your local mosque. That would be the greatest
> reward for me. Peace!"
>
> - Abu Yousuf Pranto

## Disclaimer

This software is provided "AS IS" under the MIT licence, with no warranty
of any kind. The author, Abu Yousuf Pranto, is not liable for any loss or
damage, including lost or deleted photos or videos.

MOVE moves the original files out of the source folder directly (like
Windows Explorer). This app does not delete files. For safety, use COPY
first, then delete the originals yourself if you want. Always
back up your files first, and test COPY on a small folder before using
MOVE on your only copy. Use this app at your own risk.

## Download

Get the latest release from
[Releases](https://github.com/aypranto/moment-organizer/releases):

- **`MomentOrganizer-Setup-v1.13-combined.exe`** — installer
  (recommended). One Setup for every PC: it detects whether Windows is
  32-bit or 64-bit and installs the matching exe automatically to
  `Program Files\Moment Organizer`, adds Start Menu and Desktop shortcuts,
  and registers an uninstaller in Add/Remove Programs. You do not need
  to know which Windows you have.
- **`MomentOrganizer-v1.13-64bit.exe`** — portable for 64-bit Windows,
  just double-click. No install.
- **`MomentOrganizer-v1.13-32bit.exe`** — portable for 32-bit Windows,
  just double-click. No install. (It also runs on 64-bit Windows.)

Requires Windows Vista / 7 / 8 / 8.1 / 10 / 11, 32-bit or 64-bit.
Windows XP is not supported. Verify the SHA256 hashes in the release
notes before running a download.

> **SmartScreen:** the binaries are unsigned until code signing is set up
> (see [docs/SIGNPATH.md](docs/SIGNPATH.md)), so Windows may show
> "Windows protected your PC". Click **More info → Run anyway**.
> The installer and exe metadata do list "Abu Yousuf Pranto" as the author.
>
> **Antivirus false positives:** the v1.4 installer was flagged 5/68 on
> VirusTotal by heuristic / ML engines (CrowdStrike Falcon, Huorong,
> SecureAge, Trapmine, Tamiza) while 63/68 engines said Undetected. This
> is a known false positive on new unsigned installers — the app makes
> no network connections and the source is public in this repo. Details,
> v1.6 hashes, and ready-to-send dispute drafts for all 5 vendors:
> [docs/VIRUSTOTAL-FALSE-POSITIVE.md](docs/VIRUSTOTAL-FALSE-POSITIVE.md).

## Features (v1.13)

- **Undo Last Copy/Move.** After a COPY/MOVE batch finishes, an "UNDO
  LAST COPY/MOVE" button appears next to the safety note (hidden
  otherwise, hidden again after FIND or after Undo). It reverses only the
  last batch, in the same session: after COPY it deletes the destination
  copies (skipped if missing or changed); after MOVE it moves the files
  back to where they came from (skipped if the original place is taken).
  It never restores a file overwritten in Overwrite mode.
- **Multi-select camera models.** The Camera model control is now a
  button that opens a checkbox list (All camera models, Canon, Nikon,
  Apple, Sony, Fujifilm, Panasonic) — pick any combination; COPY/MOVE
  respect it. CLI: `/camera:Canon,Apple` (comma-separated).
- **Google Takeout JSON sidecar dates.** A photo with no EXIF but a
  same-name `.json` sidecar (Google Takeout) is sorted by the JSON
  `photoTakenTime` timestamp instead of the file date.
- **Fuji RAF EXIF.** RAF files are now parsed (FUJIFILM header, embedded
  JPEG EXIF) for Date Taken + camera model. Tested on a synthetic RAF;
  a real RAF file from a Fujifilm camera has not been tested yet.
- **Duplicate matching by contents is now byte-for-byte.**
  `/dupmatch:contents` compares the two files byte for byte instead of
  comparing a hash.
- Nothing else changed: same approved layout, colours, texts, features.
- **32-bit Windows support** (added after the first v1.13 release, same
  version and features). The same source is now also built as a 32-bit
  exe for 32-bit Vista / 7 / 8 / 8.1 / 10 / 11, and the installer is
  combined: one Setup detects 32/64-bit Windows and installs the
  matching exe. See Download above for which file to get.

## Features (v1.12)

- **Full audit fixes.** (1) Re-running COPY/MOVE on an already-sorted
  folder no longer renames everything to `_1` — files already at their
  destination path are skipped as "already sorted". (2) Camera filter
  fixed: Apple and Sony were swapped vs the dropdown. (3) Video dates
  fixed: MP4/MOV `mvhd` creation_time is UTC and is now converted to
  local time, so a video shot after midnight local time lands in the
  right day's folder. (4) Destination pre-flight: if the destination
  folder cannot be created or reached, the run stops with one clear
  message instead of one error per file. (5) UNC destinations
  (`\\server\share\...`) now work. (6) CLI: `/noexif:userfolder` +
  `/noexiffolder:"path"`, `/from:YYYY-MM-DD` + `/to:YYYY-MM-DD`.
  Nothing in the UI changed: same layout, texts, features.
- **Feature parity re-check.** (1) **11 folder structures** (was 7):
  Month only, Date only, Camera/Year and Camera/Year/Month added, so
  all the reference app's presets are covered. (2) **Custom folder
  template (CLI-only):** `/template:"{YYYY}/{Month}/{DD}"` with tokens
  `{YYYY}` `{YY}` `{MM}` `{DD}` `{Month}` `{Camera}` `{Sep}` and
  `/separator:underscore|dash|none`. (3) **HEIC/AVIF/WebP/CR3 EXIF
  dates are now read** (EXIF item / WebP EXIF chunk) instead of falling
  back to the file date. (4) **Camera filter now limits COPY/MOVE**,
  not just the list shown. (5) **GoPro `.thm`/`.lrv` companion files**
  follow the JPG/MP4 checkboxes. (6) **CLI:** `/camera:Canon|...|all`,
  `/dupmatch:contents` (a same-named file counts as a duplicate only
  when its contents match). The two items that were still missing —
  Undo of the last batch and multi-select camera models — are both done
  in v1.13 (see above).

## Features (v1.11)

- **BUG FIX — MOVE across drives (error 17).** v1.10 MOVE failed on every
  file when source and destination were on different drives (e.g. source
  `D:\Thumbcam`, destination `E:\SORTED` — 177 files, 0 moved, 177 errors,
  log `ERROR: ... (code 17)`). Cause: `MoveFileExW` without
  `MOVEFILE_COPY_ALLOWED` fails with `ERROR_NOT_SAME_DEVICE` (code 17).
  Same-drive moves worked, which is why the Wine tests (one filesystem)
  passed and missed it. Fix: `MOVEFILE_COPY_ALLOWED` is now always passed,
  so cross-drive moves work like Windows Explorer; same-drive moves are
  still an instant rename. Nothing else changed.

## Features (v1.10)

- **Simplified MOVE — direct move only, no delete option.** The v1.9
  safety checkbox ("COPY FIRST, THEN DELETE (EXTRA SAFETY)") is REMOVED
  entirely. COPY copies only and the original stays in the source folder;
  MOVE is a direct move only (`MoveFileExW`, like Windows Explorer).
  This app does not delete files — there is no delete option anywhere.
  A small note under the COPY / MOVE buttons (and in About) says: "For
  safety, use COPY first, then delete the originals yourself if you
  want." The MOVE button subtext now reads "MOVE FILES OUT OF SOURCE
  FOLDER". Batch mode: `/safemove` is accepted but ignored.

## Features (v1.9)

- **MOVE mode choice.** MOVE is now a direct move by default (like
  Windows Explorer), with a checkbox under COPY / MOVE: "COPY FIRST,
  THEN DELETE (EXTRA SAFETY)" — ticked, MOVE copies first, verifies,
  then deletes the original. (Superseded in v1.10: the checkbox was
  removed again — MOVE is direct only, no delete option.)

## Features (v1.8)

- **Dark mode fixed.** Combo boxes (Folder Structure / Duplicates /
  No-EXIF / Camera) and the date-picker fields no longer stay white in
  dark mode — they are painted dark with light text. Light mode is
  unchanged. On Windows 10/11 the controls also get the
  "DarkMode_Explorer" theme (dark combo buttons, checkbox glyphs,
  scrollbars) and a dark title bar; the date-picker calendar popup is
  drawn by Windows and stays light. No features removed, nothing taken
  away — only the look.

## Features (v1.7)

- **Windows Vista / 7 / 8 / 8.1 support** — 64-bit only. The app only
  uses Vista-era APIs (the newest thing it calls is `IFileOpenDialog`,
  which is Vista+), so the manifest now declares the Vista supportedOS
  GUID and the Win10-only PerMonitorV2 DPI element was removed
  (system-DPI-aware only — on Win10/11 the window may be slightly less
  crisp when dragged between monitors with different DPI). The API
  surface is pinned with `_WIN32_WINNT`/`WINVER` 0x0600 (Vista). The
  installer refuses 32-bit Windows with a clear message. Tested under
  Wine in Windows 7, Vista and 8 modes: CLI batch test 14/14 copied,
  0 errors, including the Unicode file `cafe_фото_照片.jpg` with its
  exact name; GUI under Win7 mode found 14 files. No real Windows
  Vista/7/8 PC was available to test on — real old-Windows testing is
  still untested, and Windows XP is not supported (no `IFileOpenDialog`).

- **Sort by the moment taken** — EXIF Date Taken for JPG/PNG/TIFF/RAW,
  MP4/MOV creation time for videos.
- **Photos and videos** — Images: JPG, JPEG, PNG, HEIC, HEIF, TIFF, TIF,
  BMP, GIF, WEBP, AVIF, CR2, CR3, NEF, ARW, DNG, ORF, RW2, RAF, PEF, SRW,
  X3F, PSD. Videos: MP4, MOV, AVI, MKV, WMV, FLV, WEBM, M4V, 3GP, 3G2,
  MTS, M2TS, MP4V, MPG, MPEG, ASF. Pick exactly which types to include.
- **11 folder structures** — Year/Month/Date, Year/Month only, Year only,
  Year/Month/Date/Camera Model, Year-Month-Date, Year/Month/Camera Model,
  Camera Model/Year/Month/Date, Month only, Date only, Camera Model/Year,
  Camera Model/Year/Month — with a live preview of the destination.
  Batch mode also has a custom folder template
  (`/template:"{YYYY}/{Month}/{DD}"`, tokens `{YYYY}` `{YY}` `{MM}` `{DD}`
  `{Month}` `{Camera}` `{Sep}`).
- **"Use month as name" checkbox** — below Folder Structure. Checked
  (default): months are named — January, February… Unchecked: months are
  numbers — 01, 02, 03…
- **Duplicates** — Rename (`_1`, `_2`…), Skip, Overwrite, or move to a
  separate `Duplicates` folder.
- **Files without an EXIF date** — move to a folder name you choose
  (default `_NoDate`), use the file date instead, or skip them.
- **Camera model filter** — All cameras, Canon, Nikon, Sony, Apple,
  Fujifilm, Panasonic, any combination (multi-select checkbox list since
  v1.13). It limits what COPY/MOVE process, not just the
  list shown.
- **Date range filter** — only process photos taken between two dates.
- **Sortable scan report** — click any column header to sort, double-click
  a row to open the file, Export CSV (UTF-8) to save the report.
- **Modern folder picker** — the standard Windows dialog (Quick Access,
  OneDrive, network drives, paste a path).
- **UTF-8 filenames** — non-English file and folder names work end to end.
  v1.6: a filename damaged by the system locale before the app sees it
  (control characters — impossible in a real Windows filename) is now
  skipped with a clear message instead of a cryptic error 123. On real
  Windows, Unicode names copy and move with their exact names.
- **Light / Dark theme** — one click, remembered between runs.
- **Responsive window** — looks right at small, medium, large and
  maximised sizes; the file list, log and fields stretch with the window.
- **Progress that tells the truth** — %, done/total counts, current file,
  elapsed time and ETA, with a Cancel button. Scanning and copying run on
  a background thread, so the window never goes "Not Responding".
- **Command line / batch mode** — headless, see below.
- **First-run kindness message** — shown once on first run, and in About.

### COPY and MOVE

- **COPY — KEEP ORIGINAL FILES**
- **MOVE — MOVE FILES OUT OF SOURCE FOLDER**

Always test COPY on a small folder first before using MOVE on your only
copy of photos.

## How to use

1. **Source folder** — Browse to the folder with your photos/videos.
2. **Destination folder** — Browse to where the sorted folders go.
3. **Folder structure** — pick one of the 11 structures; the Preview shows
   exactly where the first file will land. Tick/untick "Use month as name".
4. **Duplicates / No-EXIF / File types** — set the rules you want.
5. **FIND FILES** — scans the source, reads the real dates, and lists
   File name / Date Taken / Camera / Destination / Status, with counts:
   Found / With EXIF / Without EXIF.
6. **COPY** or **MOVE** — watch the progress, cancel any time.

## Command line / batch mode

Run with no arguments to see the full usage. Example:

```text
MomentOrganizer.exe /copy /source:"C:\Photos" /dest:"D:\Sorted" /structure:0
```

Options: `/copy` or `/move`, `/source:`, `/dest:`, `/structure:0-11`,
`/template:"{YYYY}/{Month}/{DD}"`, `/separator:underscore|dash|none`,
`/camera:Canon,Apple` (comma-separated multi-select, or `/camera:all`),
`/dupmatch:names|contents`, `/subfolders:yes|no`,
`/dup:rename|skip|overwrite|duplicates`,
`/noexif:nodate|filedate|skip|userfolder`, `/noexiffolder:"path"`,
`/monthname:yes|no` (default yes), `/from:YYYY-MM-DD`, `/to:YYYY-MM-DD`,
`/log:"path"`. `/safemove` is accepted but ignored (MOVE is always a
direct move). Headless — no window is shown.

## Screenshots

Screenshots live in [`docs/screenshots/`](docs/screenshots/) (light, dark,
small, medium and maximised views, plus the installer icon).

## Build from source

See [docs/BUILD.md](docs/BUILD.md). Short version — cross-compile on Linux:

```text
x86_64-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-amd64.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer.res
x86_64-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer-v1.13-64bit.exe src/PhotoSorterPro.c MomentOrganizer.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
x86_64-w64-mingw32-strip MomentOrganizer-v1.13-64bit.exe
i686-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-x86.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer-32.res
i686-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer-v1.13-32bit.exe src/PhotoSorterPro.c MomentOrganizer-32.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
i686-w64-mingw32-strip MomentOrganizer-v1.13-32bit.exe
makensis MomentOrganizer-Setup.nsi
```

The app icon is a green folder logo (photo + play button). The icon files
are binary and are not stored in this repository — see
[docs/ASSETS.md](docs/ASSETS.md) for how the `.ico` is made from the logo.

## Known limits (v1.13)

- Fuji RAF EXIF is read since 1.13, but only a synthetic RAF has been
  tested so far — a real RAF file from a Fujifilm camera has not been
  tested yet. (HEIC/AVIF/WebP/CR3 EXIF is read since 1.12.)
- MP4/MOV files whose `moov` box is at the end of the file (not
  fast-start) may not yield a creation date from the 2 MB header read
  and fall back to the file date.
- Full GUI click-through and the installer have been tested under Wine,
  not yet on a real Windows PC (including real Windows Vista/7/8).
  Please test COPY on a small folder first.
- The date-picker calendar popup stays light in dark mode (Windows draws
  it); the field itself is dark.
- The With/Without EXIF tabs only filter the list shown; the camera
  filter limits what COPY/MOVE process.
- Very long paths (over ~260 characters) can fail — Windows APIs used
  here do not use the `\\?\` long-path prefix yet.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Bug reports and pull requests are
welcome — please keep UI strings ASCII-only and test your change.

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## License

MIT — see [LICENSE](LICENSE). Copyright (c) 2026 Abu Yousuf Pranto.
