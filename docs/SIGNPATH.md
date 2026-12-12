# SignPath Foundation — free code signing

Moment Organizer is unsigned, so Windows SmartScreen warns on first run
("Windows protected your PC", publisher "Unknown publisher"). The free
fix is **SignPath Foundation**: a non-profit that signs open-source
projects for free. The signed exe/installer will show the publisher
**"SignPath Foundation"** — not "Abu Yousuf Pranto". SmartScreen
reputation still builds gradually.

## Does this project qualify? (checklist)

- [x] **Public repository** — github.com/aypranto/moment-organizer is public.
- [x] **Open-source licence** — MIT, `LICENSE` in the repo root.
- [x] **Real project, real code** — a working Windows app, not a stub;
      source, installer, docs and releases are all in the repo.
- [x] **No paid / closed parts** — everything is free and open; no licence
      keys, no proprietary blobs in the build.
- [x] **Project website / description** — the repo README describes what
      the app does, how to build it and how to download it.
- [ ] **Maintainer identity** — MFA must be enabled for both SignPath
      and the GitHub account (aypranto), as required by SignPath.
- [x] **SignPath application submitted** — submitted on 12 December 2026;
      awaiting SignPath Foundation's reply. No reference number was shown.
- [x] **Code signing policy** — specified in the README, with team roles
      and the privacy statement.

## Status and next steps

1. Wait for SignPath Foundation's reply to the application submitted on
   12 December 2026. If they ask for changes, fix them and reply.
2. Once approved, SignPath gives you an organization + project in their
   dashboard and an API token. Add it as a GitHub Actions secret named
   `SIGNPATH_API_TOKEN` in this repo
   (Settings → Secrets and variables → Actions → New repository secret).
3. Enable the workflow in [`.github/workflows/signpath.yml`](../.github/workflows/signpath.yml)
   — it is already in the repo, marked to be enabled after approval.
   It signs the exe and the installer on every tagged release.
4. Create the next release, let the workflow
   run, and check the release assets are the signed files. Verify the
   signature on Windows (right-click → Properties → Digital Signatures).

## What the workflow does

On a new tag (`v*`), it builds the exe + installer exactly as in
[BUILD.md](BUILD.md), then submits both files to SignPath for signing and
uploads the signed files as the release assets. The workflow file contains
the exact steps with comments; do not run it before SignPath approves the
project — without the API token it will fail.

## If SignPath says no

The other free route is the Microsoft Store (MSIX): Microsoft signs the
package and Store installs never show the SmartScreen download warning.
That needs a Microsoft account plus identity verification. Keep it as a
fallback; do not pursue both at once.
