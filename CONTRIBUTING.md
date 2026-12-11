# Contributing to Moment Organizer

Thank you for wanting to help. Moment Organizer is a small, focused tool:
sort photos **and** videos into dated folders by the moment they were taken.
Please keep contributions in that spirit — small, tested, and Windows-first.

## How to contribute

1. Fork the repository and create a branch from `main`
   (`git checkout -b fix/short-description`).
2. Make one focused change per pull request.
3. Build from source (see [docs/BUILD.md](docs/BUILD.md)) and test on
   Windows if you can. If you can only test under Wine, say so in the PR.
4. Keep UI strings ASCII-only (the app is a native Win32 GUI; non-ASCII
   strings have caused garbled text in the past).
5. Update `CHANGELOG.md` under an "Unreleased" heading.
6. Open a pull request and describe what you changed and how you tested it.

## What we will / will not accept

- **Yes:** bug fixes, new image/video format support, EXIF parsing
  improvements (including HEIC), accessibility and UI polish, docs.
- **No:** web / Electron rewrites, new runtimes, telemetry, ads, licence
  keys, or any code copied from another photo organizer. All code must be
  original or MIT-compatible with attribution.
- **No:** changes that remove the kindness message or the author credit.

## Code style

- C, Win32 API, Unicode (`W`) APIs end to end.
- Keep the single-file structure (`src/PhotoSorterPro.c`) unless a split is
  discussed in an issue first.
- No new third-party dependencies without discussion.

## Reporting bugs

Open an issue with: Windows version, Moment Organizer version, what you
did, what you expected, what happened, and (if safe) a sample file name.
Never attach private photos — describe the file type and EXIF date instead.
