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
- [x] **GitHub MFA** — two-factor authentication (authenticator app)
      enabled for the GitHub account (aypranto) on 12 December 2026.
- [ ] **SignPath MFA** — enable MFA on the SignPath account once it
      exists (after approval), as required by SignPath.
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
3. Enable signing in [`.github/workflows/build.yml`](../.github/workflows/build.yml):
   set the repository variable `SIGNPATH_ENABLED` to `true` (and add
   the `SIGNPATH_ORGANIZATION_ID` secret). The build itself already
   runs unsigned on manual dispatch and `v*` tags.
4. Create the next release, let the workflow
   run, and check the release assets are the signed files. Verify the
   signature on Windows (right-click → Properties → Digital Signatures).

## What the workflow does

`.github/workflows/build.yml` is the verifiable automated build: on an
Ubuntu runner it generates the icon from the committed logo, builds the
64-bit and 32-bit exes and the combined installer exactly as in
[BUILD.md](BUILD.md), and uploads all three as workflow artifacts. It
runs on manual dispatch and on `v*` tags and does not create a release.
The SignPath signing step in the same workflow is conditional on the
`SIGNPATH_ENABLED` repository variable and stays off until approval;
once enabled it submits the built artifacts to SignPath (manual approval
per release) and uploads the signed files as a separate artifact.

## If SignPath says no

The other free route is the Microsoft Store (MSIX): Microsoft signs the
package and Store installs never show the SmartScreen download warning.
That needs a Microsoft account plus identity verification. Keep it as a
fallback; do not pursue both at once.
