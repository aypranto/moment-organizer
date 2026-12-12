# Build guide

Moment Organizer is a single-file native Win32 C program. No runtime, no
installer framework at run time, no internet needed to build (after the
toolchain is installed). It is built twice from the same source: a
64-bit exe and a 32-bit exe, for 64-bit and 32-bit Windows
Vista / 7 / 8 / 8.1 / 10 / 11 respectively.

## Requirements

- **On Linux (cross-compile, how the releases are built):**
  MinGW-w64 (`x86_64-w64-mingw32-gcc` and `i686-w64-mingw32-gcc`, plus
  the matching `windres` tools) and NSIS (`makensis`).
  - Debian/Ubuntu: `sudo apt install mingw-w64 nsis`
- **On Windows:** MinGW-w64 (e.g. via MSYS2) and NSIS — same commands.
- **Icon:** the green folder logo. The `.ico` / `.png` are binary and are
  not stored in this repository; see [ASSETS.md](ASSETS.md). Without the
  icon files, `windres` will fail — either add them first, or temporarily
  comment out the `ICON` line in `MomentOrganizer.rc`. The manifest files
  *are* in the repository.

## Build the .exes

From the repository root. 64-bit:

```text
x86_64-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-amd64.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer.res
x86_64-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer-v1.13-64bit.exe src/PhotoSorterPro.c MomentOrganizer.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
x86_64-w64-mingw32-strip MomentOrganizer-v1.13-64bit.exe
```

32-bit (same source, same features):

```text
i686-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-x86.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer-32.res
i686-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer-v1.13-32bit.exe src/PhotoSorterPro.c MomentOrganizer-32.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
i686-w64-mingw32-strip MomentOrganizer-v1.13-32bit.exe
```

The `strip` step removes the debug symbols from the release exe (v1.6:
215 KB instead of 877 KB). Do not skip it — shipping a debug build
makes the file bigger and gives heuristic antivirus engines more to
chew on. The `.rc` file embeds the application manifest (resource
type 24) and the version info; the manifest is architecture-specific
(`processorArchitecture="amd64"` in `MomentOrganizer-amd64.manifest`,
`"x86"` in `MomentOrganizer-x86.manifest`, selected with the
`MO_MANIFEST` define above). `windres` needs `MomentOrganizer.ico` and
the manifest file next to it.

Check the results:

```text
file MomentOrganizer-v1.13-64bit.exe
# PE32+ executable (GUI) x86-64, for MS Windows
file MomentOrganizer-v1.13-32bit.exe
# PE32 executable (GUI) Intel 80386, for MS Windows
sha256sum MomentOrganizer-v1.13-64bit.exe MomentOrganizer-v1.13-32bit.exe
```

## Build the installer

One combined installer for both architectures (it detects 32/64-bit
Windows at install time and installs the matching exe). Both exes
above must be next to the script:

```text
makensis MomentOrganizer-Setup.nsi
```

This produces `MomentOrganizer-Setup.exe` (released as
`MomentOrganizer-Setup-v1.13-combined.exe`). Verify both embedded
exes match the standalone ones:

```text
7z x -y -o/tmp/mo-check MomentOrganizer-Setup.exe
sha256sum /tmp/mo-check/MomentOrganizer-64bit.exe MomentOrganizer-v1.13-64bit.exe
sha256sum /tmp/mo-check/MomentOrganizer-32bit.exe MomentOrganizer-v1.13-32bit.exe
```

## Run the tests

There is no automated test suite yet. The manual checks used for v1.4:

1. **Batch mode** — run the CLI on a small test folder with mixed
   JPG/MP4/no-EXIF files and a Unicode filename; check the destination
   folders and the log.
2. **Month checkbox** — `/monthname:no` must create `2024/01`,
   `/monthname:yes` must create `2024/January`.
3. **GUI (Wine or Windows)** — FIND FILES, sort by column, double-click a
   row, Export CSV, COPY a small folder, then Cancel a large COPY and
   confirm the window stays responsive. (Testing the 32-bit exe under
   Wine needs wine32 installed.)
4. **Sizes** — open at 1000×700, 1280×860, 1600×1000 and maximised; nothing
   may overlap or be cut off.

## Project layout

```text
src/PhotoSorterPro.c            # the whole app (Win32 GUI + CLI + EXIF parser)
MomentOrganizer.rc              # icon + manifest + version info resources
MomentOrganizer.manifest        # arch-neutral application manifest
MomentOrganizer-amd64.manifest  # manifest for the 64-bit exe
MomentOrganizer-x86.manifest    # manifest for the 32-bit exe
MomentOrganizer-Setup.nsi       # NSIS script: combined 32/64-bit installer
docs/                           # build, signing, assets and false-positive docs
.github/workflows/              # CI / signing templates
```
