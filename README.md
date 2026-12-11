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

MOVE deletes the original files from the source after copying. Always
back up your files first, and test COPY on a small folder before using
MOVE on your only copy. Use this app at your own risk.

## Download

Get the latest release from
[Releases](https://github.com/aypranto/moment-organizer/releases):

- **`MomentOrganizer-Setup.exe`** — installer (recommended). Installs to
  `Program Files\Moment Organizer`, adds Start Menu and Desktop shortcuts,
  and registers an uninstaller in Add/Remove Programs.
- **`MomentOrganizer.exe`** — portable, just double-click. No install.

Requires Windows Vista / 7 / 8 / 8.1 / 10 / 11 (64-bit). Windows XP and
32-bit Windows are not supported. Verify the SHA256 hashes in the release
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
- **7 folder structures** — Year/Month/Date, Year/Month only, Year only,
  Year/Month/Date/Camera Model, Year-Month-Date, Year/Month/Camera Model,
  Camera Model/Year/Month/Date — with a live preview of the destination.
- **"Use month as name" checkbox** — below Folder Structure. Checked
  (default): months are named — January, February… Unchecked: months are
  numbers — 01, 02, 03…
- **Duplicates** — Rename (`_1`, `_2`…), Skip, Overwrite, or move to a
  separate `Duplicates` folder.
- **Files without an EXIF date** — move to a folder name you choose
  (default `_NoDate`), use the file date instead, or skip them.
- **Camera model filter** — All cameras, Canon, Nikon, Sony, Apple,
  Fujifilm, Panasonic.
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
- **MOVE — DELETE ORIGINAL FILES FROM SOURCE AFTER COPYING**

Always test COPY on a small folder first before using MOVE on your only
copy of photos.

## How to use

1. **Source folder** — Browse to the folder with your photos/videos.
2. **Destination folder** — Browse to where the sorted folders go.
3. **Folder structure** — pick one of the 7 structures; the Preview shows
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

Options: `/copy` or `/move`, `/source:`, `/dest:`, `/structure:0-6`,
`/subfolders:yes|no`, `/dup:rename|skip|overwrite|duplicates`,
`/noexif:nodate|filedate|skip`, `/monthname:yes|no` (default yes),
`/log:"path"`. Headless — no window is shown.

## Screenshots

Screenshots live in [`docs/screenshots/`](docs/screenshots/) (light, dark,
small, medium and maximised views, plus the installer icon).

## Build from source

See [docs/BUILD.md](docs/BUILD.md). Short version — cross-compile on Linux:

```text
x86_64-w64-mingw32-windres MomentOrganizer.rc -O coff -o MomentOrganizer.res
x86_64-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer.exe src/PhotoSorterPro.c MomentOrganizer.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
x86_64-w64-mingw32-strip MomentOrganizer.exe
makensis MomentOrganizer-Setup.nsi
```

The app icon is a green folder logo (photo + play button). The icon files
are binary and are not stored in this repository — see
[docs/ASSETS.md](docs/ASSETS.md) for how the `.ico` is made from the logo.

## Known limits (v1.7)

- HEIC EXIF dates are not parsed yet — HEIC/HEIF files are listed and
  sorted, but fall back to the file date.
- Full GUI click-through and the installer have been tested under Wine,
  not yet on a real Windows PC (including real Windows Vista/7/8).
  Please test COPY on a small folder first.
- Date-picker fields stay white in dark theme (a Win32 limitation,
  cosmetic only).
- Camera filter is a single-select dropdown, not multi-select.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Bug reports and pull requests are
welcome — please keep UI strings ASCII-only and test your change.

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## License

MIT — see [LICENSE](LICENSE). Copyright (c) 2026 Abu Yousuf Pranto.
