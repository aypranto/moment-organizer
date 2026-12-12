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

Use only one file. Requires Windows Vista / 7 / 8 / 8.1 / 10 / 11,
32-bit or 64-bit. Windows XP is not supported.

SHA256:

```text
601c3772d09814564fa29c59238b242ab15daeeb8c8ebf8c1e13fc103209096f  MomentOrganizer-v1.13-64bit.exe
74f159fd1c5f65eb4ccbbb255f776753bb447151b40ae0d218e12000b55b4bd0  MomentOrganizer-v1.13-32bit.exe
41a7f4d264e035a2848357e0e55e25cd797954b57fa01b34d2a1cdcaea8c5324  MomentOrganizer-Setup-v1.13-combined.exe
```

> **SmartScreen:** the binaries are unsigned until code signing is set up
> (see [docs/SIGNPATH.md](docs/SIGNPATH.md)), so Windows may show
> "Windows protected your PC". Click **More info → Run anyway**.
> The installer and exe metadata do list "Abu Yousuf Pranto" as the author.
>
> **Antivirus false positives:** new unsigned installers can be flagged
> by heuristic / ML engines. This app makes no network connections and
> the source is public in this repo. Details:
> [docs/VIRUSTOTAL-FALSE-POSITIVE.md](docs/VIRUSTOTAL-FALSE-POSITIVE.md).

## Features

- **Sort by the moment taken** — EXIF Date Taken for photos, creation
  time for videos, converted to local time.
- **Photos and videos** — Images: JPG, JPEG, PNG, HEIC, HEIF, TIFF, TIF,
  BMP, GIF, WEBP, AVIF, CR2, CR3, NEF, ARW, DNG, ORF, RW2, RAF, PEF, SRW,
  X3F, PSD. Videos: MP4, MOV, AVI, MKV, WMV, FLV, WEBM, M4V, 3GP, 3G2,
  MTS, M2TS, MP4V, MPG, MPEG, ASF. Pick exactly which types to include.
  GoPro `.thm`/`.lrv` companion files follow the JPG/MP4 checkboxes.
- **HEIC/AVIF/WebP/CR3 and Fuji RAF EXIF** — Date Taken and camera
  model are read from these formats too.
- **Google Takeout JSON sidecar dates** — a photo with no EXIF but a
  same-name `.json` sidecar is sorted by the JSON `photoTakenTime`
  timestamp instead of the file date.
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
  separate `Duplicates` folder. Duplicate matching by contents
  (`/dupmatch:contents`) compares files byte for byte. Re-running on an
  already-sorted folder does not rename files: a file already at its
  destination is skipped as "already sorted".
- **Files without an EXIF date** — move to a folder name you choose
  (default `_NoDate`), use the file date instead, or skip them.
- **Multi-select camera models** — All camera models, Canon, Nikon,
  Apple, Sony, Fujifilm, Panasonic, in any combination. It limits what
  COPY/MOVE process, not just the list shown.
  CLI: `/camera:Canon,Apple` (comma-separated).
- **Date range filter** — only process photos taken between two dates.
- **Undo Last Copy/Move** — after a COPY/MOVE batch finishes, an
  "UNDO LAST COPY/MOVE" button appears. It reverses only the last batch,
  in the same session: after COPY it deletes the destination copies
  (skipped if missing or changed); after MOVE it moves the files back
  to where they came from (skipped if the original place is taken).
  It never restores a file overwritten in Overwrite mode.
- **Cross-drive MOVE** — moving between drives (for example D: to E:)
  works like Windows Explorer; same-drive moves are an instant rename.
  UNC destinations (`\\server\share\...`) work too.
- **Sortable scan report** — click any column header to sort, double-click
  a row to open the file, Export CSV (UTF-8) to save the report.
- **Modern folder picker** — the standard Windows dialog (Quick Access,
  OneDrive, network drives, paste a path).
- **UTF-8 filenames** — non-English file and folder names work end to end.
- **Light / Dark theme** — one click, remembered between runs. Dark mode
  has no white boxes.
- **Responsive window** — looks right at small, medium, large and
  maximised sizes; the file list, log and fields stretch with the window.
- **Progress that tells the truth** — %, done/total counts, current file,
  elapsed time and ETA, with a Cancel button. Scanning and copying run on
  a background thread, so the window never goes "Not Responding".
- **32-bit and 64-bit Windows** — Vista / 7 / 8 / 8.1 / 10 / 11, with one
  combined installer that installs the matching version automatically.
- **Command line / batch mode** — headless, see below.
- **First-run kindness message** — shown once on first run, and in About.

### COPY and MOVE

- **COPY — KEEP ORIGINAL FILES**
- **MOVE — MOVE FILES OUT OF SOURCE FOLDER**

MOVE is a direct move only; there is no delete option in this app.
For safety, use COPY first, then delete the originals yourself if you
want. Always test COPY on a small folder first before using MOVE on
your only copy of photos.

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
`/log:"path"`. Headless — no window is shown.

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

## Known limits

- Fuji RAF EXIF is read, but only a synthetic RAF has been tested so
  far — a real RAF file from a Fujifilm camera has not been tested yet.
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

## Code signing policy

Free code signing provided by [SignPath.io](https://about.signpath.io),
certificate by [SignPath Foundation](https://signpath.org).

- Committers and reviewers: [Abu Yousuf Pranto](https://github.com/aypranto)
- Approvers: [Abu Yousuf Pranto](https://github.com/aypranto)

This program will not transfer any information to other networked systems
unless specifically requested by the user or the person installing or
operating it.

## License

MIT — see [LICENSE](LICENSE). Copyright (c) 2026 Abu Yousuf Pranto.
