# Changelog

All notable changes to Moment Organizer are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/).

## [1.13] — 2026-12-12

### Added

- Sort photos and videos into dated folders by EXIF Date Taken /
  video creation time, with a live destination preview.
- 11 folder structures, plus a custom folder template in batch mode
  (`/template:"{YYYY}/{Month}/{DD}"`).
- Undo Last Copy/Move for the last batch, in the same session.
- Multi-select camera models (Canon, Nikon, Apple, Sony, Fujifilm,
  Panasonic), respected by COPY/MOVE and the CLI (`/camera:Canon,Apple`).
- Google Takeout JSON sidecar dates.
- HEIC/AVIF/WebP/CR3 and Fuji RAF EXIF dates and camera model.
- Duplicate handling: Rename, Skip, Overwrite, or a separate
  Duplicates folder; duplicate matching by contents compares files
  byte for byte. Already-sorted files are skipped, not renamed.
- Files without an EXIF date: a folder you choose (default `_NoDate`),
  the file date, or skip.
- Date range filter, sortable scan report, CSV export, modern folder
  picker, UTF-8 filenames, Light/Dark theme, responsive window.
- COPY keeps original files; MOVE is a direct move (including across
  drives and to UNC destinations), with no delete option.
- 32-bit and 64-bit builds for Windows Vista / 7 / 8 / 8.1 / 10 / 11,
  with one combined installer that installs the matching version.
- Command-line / batch mode.
- Kindness message from Abu Yousuf Pranto, shown on first run and
  in About.
