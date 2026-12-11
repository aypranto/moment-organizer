# Build guide

Moment Organizer is a single-file native Win32 C program. No runtime, no
installer framework at run time, no internet needed to build (after the
toolchain is installed).

## Requirements

- **On Linux (cross-compile, how the releases are built):**
  MinGW-w64 (`x86_64-w64-mingw32-gcc`, `x86_64-w64-mingw32-windres`)
  and NSIS (`makensis`).
  - Debian/Ubuntu: `sudo apt install mingw-w64 nsis`
- **On Windows:** MinGW-w64 (e.g. via MSYS2) and NSIS — same commands.
- **Icon:** the green folder logo. The `.ico` / `.png` are binary and are
  not stored in this repository; see [ASSETS.md](ASSETS.md). Without the
  icon files, `windres` will fail — either add them first, or temporarily
  comment out the `ICON` line in `MomentOrganizer.rc`. The manifest file
  `MomentOrganizer.manifest` *is* in the repository.

## Build the .exe

From the repository root:

```text
x86_64-w64-mingw32-windres MomentOrganizer.rc -O coff -o MomentOrganizer.res
x86_64-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer.exe src/PhotoSorterPro.c MomentOrganizer.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
x86_64-w64-mingw32-strip MomentOrganizer.exe
```

The `strip` step removes the debug symbols from the release exe (v1.6:
215 KB instead of 877 KB). Do not skip it — shipping a debug build
makes the file bigger and gives heuristic antivirus engines more to
chew on. The `.rc` file embeds the application manifest
(`MomentOrganizer.manifest`, resource type 24) and the version info;
`windres` needs both `MomentOrganizer.ico` and
`MomentOrganizer.manifest` next to it.

Check the result:

```text
file MomentOrganizer.exe
# PE32+ executable (GUI) x86-64, for MS Windows
sha256sum MomentOrganizer.exe
```

## Build the installer

```text
makensis MomentOrganizer-Setup.nsi
```

This produces `MomentOrganizer-Setup.exe`. Verify the embedded exe matches:

```text
7z x -o/tmp/mo-check MomentOrganizer-Setup.exe
sha256sum /tmp/mo-check/MomentOrganizer.exe MomentOrganizer.exe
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
   confirm the window stays responsive.
4. **Sizes** — open at 1000×700, 1280×860, 1600×1000 and maximised; nothing
   may overlap or be cut off.

## Project layout

```text
src/PhotoSorterPro.c        # the whole app (Win32 GUI + CLI + EXIF parser)
MomentOrganizer.rc          # icon + manifest + version info resources
MomentOrganizer.manifest    # application manifest (asInvoker, Win 10/11, DPI aware)
MomentOrganizer-Setup.nsi   # NSIS installer script
docs/                       # build, signing, assets and false-positive docs
CONTRIBUTORS.md             # the people who built this
.github/workflows/          # CI / signing templates
```
