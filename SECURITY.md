# Security Policy

## Supported versions

| Version | Supported          |
| ------- | ------------------ |
| 1.4.x   | :white_check_mark: |
| < 1.4   | :x:                |

## Reporting a vulnerability

Please **do not** open a public issue for a security problem.

Email the maintainer via a GitHub issue marked as a security question, or
open a [private vulnerability report](https://github.com/aypranto/moment-organizer/security/advisories/new)
(GitHub → Security → Report a vulnerability). Include:

- What the issue is and how it could be triggered
- The version you tested
- Whether it needs a specially crafted file or folder name

We will acknowledge within a week and fix verified issues in a patch release.

## Scope notes

- Moment Organizer reads file headers (EXIF / MP4 `mvhd`) and copies or
  moves files exactly as the user directs. It never uploads anything and
  never runs network code.
- **MOVE deletes originals after copying** — that is the feature, not a
  bug. Always test COPY on a small folder first.
- The Windows binaries are unsigned until SignPath signing is set up
  (see [docs/SIGNPATH.md](docs/SIGNPATH.md)); SmartScreen may warn.
  Verify the SHA256 hashes in the release notes before running a download.
