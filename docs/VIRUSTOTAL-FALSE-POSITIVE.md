# VirusTotal false positives — what they are, and how to dispute them

## The short version

Moment Organizer is **not malware**. The v1.4 installer was flagged
**5/68** on VirusTotal by heuristic / machine-learning engines that
guess from patterns. **63/68 engines said "Undetected"**, including
Avast, AVG, Bitdefender, AhnLab, ALYac and Arcabit.

The source code is public and open source in this repository. The app
makes **no network connections**, downloads nothing, runs nothing
hidden, and contains no payload. It only reads photos and videos,
reads their dates, and copies or moves them into dated folders.

## Why this happens

A brand-new, unsigned installer is exactly the shape heuristic engines
are suspicious of:

1. **Unsigned** — no code-signing certificate yet, so there is no
   publisher identity for the engines to trust. Code signing is being
   set up (SignPath Foundation, free for open source — see
   [SIGNPATH.md](SIGNPATH.md)). Until then Windows SmartScreen also
   warns, for the same reason.
2. **No download reputation** — the file is new and has been downloaded
   by almost nobody, so reputation-based engines have nothing good to
   say about it.
3. **NSIS installer shape** — the installer is built with NSIS: a small
   stub program with the app's files compressed and appended after it
   (VirusTotal tags this "overlay"). A stub that extracts and runs files
   is a pattern real malware also uses, so ML engines score it.
4. **What the app does** — it scans folders, reads files, copies and
   moves them, and writes to the registry (only to remember the theme
   and whether the first-run message was shown). File operations at
   scale are another pattern heuristics watch for.

None of that is malware behaviour. It is what a file-sorting tool has
to do. The same heuristic flags can appear on **any** new unsigned
installer, from any developer.

## What was flagged

File scanned (v1.4 installer):

- File: `MomentOrganizer-Setup.exe`
- SHA256:
  `abe8d8a6c80403307b1e5ca25cc8d3a8081402b195d2952ac1d25fe5b5af1f37`
- Size: 760.72 KB
- Result: **5/68**

| Vendor | Detection | Type |
| --- | --- | --- |
| CrowdStrike Falcon | `Win/grayware_confidence_60% (D)` | ML confidence score, not a signature |
| Huorong | `HVM:Backdoor/CobaltStrike.h` | Heuristic label |
| SecureAge | `Malicious` | Generic verdict |
| Trapmine | `Malicious.high.ml.score` | ML score |
| Tamiza | `ML:Win32/Generic.T5` | ML generic label |

VirusTotal's popular threat label for the file was
"trojan.cobaltstrike" — a **label the engines guessed**, not a finding
of Cobalt Strike code. There is no Cobalt Strike code, no network code
and no remote-access code anywhere in this repository. You can check
yourself: the whole app is one C file, `src/PhotoSorterPro.c` — search
it for `socket`, `WinINet`, `URLDownload`, `CreateRemoteThread`,
`VirtualAllocEx`, `WriteProcessMemory`, `powershell` or `cmd.exe`.
None of them are there.

63/68 engines — including Avast, AVG, Bitdefender, AhnLab, ALYac and
Arcabit — returned **Undetected**.

## What changed in v1.6

To give heuristics as little as possible to latch onto, v1.6 makes the
build as plain and transparent as possible:

- The exe now has a proper **application manifest** (asInvoker, Windows
  10/11 compatibility, PerMonitorV2 DPI awareness, Common Controls v6).
- The release exe is **stripped of debug symbols** (215 KB, was 877 KB
  — the debug info alone was ~660 KB of the file).
- Full version info and author metadata ("Abu Yousuf Pranto") on both
  the exe and the installer, unchanged.
- Still a standard NSIS installer, still no network code, no packing,
  nothing hidden.

v1.6 hashes:

- `MomentOrganizer.exe` (215 KB)
  SHA256:
  `2b4b64a434995927f65661137e59709bf7c2eb0340d874febbff0bcef6bf4239`
- `MomentOrganizer-Setup.exe` (569 KB)
  SHA256:
  `ccf98604c2f2d3a45c44f552720902c5cc6861c93871691d758309ccf5742562`

**Honest expectation:** v1.6 was not re-scanned on VirusTotal from
here (no API key, and uploading the file would be an external send),
so **no 0/68 result is claimed**. A brand-new unsigned NSIS installer
can still pick up 1–5 heuristic flags until it gains reputation and
until vendors whitelist it. Code signing (SignPath, pending) plus
vendor whitelisting plus reputation over time are what clear it.

## How anyone can verify this is clean

1. **Check the hash.** Compare the SHA256 of the file you downloaded
   with the hashes in the release notes. If they match, you have the
   exact file built from this source.
2. **Build it yourself.** Follow [BUILD.md](BUILD.md) — one C file,
   MinGW-w64 and NSIS. The build is reproducible: the exe you build
   should match the released one.
3. **Read the source.** The whole app is `src/PhotoSorterPro.c`. It
   reads files, reads EXIF dates, copies/moves files, and writes two
   small registry values (theme, first-run message). That is all it
   does.
4. **Scan the portable exe too.** `MomentOrganizer.exe` (no installer)
   is the same program without the NSIS stub, so it is the cleanest
   thing to scan.

## False-positive disputes — ready to send

These were **not submitted** — they need the author's account/email.
Copy the text, attach the file (or link the VirusTotal report), and
send. Replace the `[VirusTotal report link]` with the link to the
report for the v1.6 file once it is scanned.

### Shared dispute text (all vendors)

> Subject: False positive — Moment Organizer v1.6 installer flagged as
> malware
>
> Hello,
>
> I am the author of Moment Organizer, a free open-source Windows app
> that sorts photos and videos into folders by the date they were
> taken. Your engine flags our installer as malware on VirusTotal.
> This is a false positive.
>
> File: MomentOrganizer-Setup.exe (v1.6)
> SHA256:
> ccf98604c2f2d3a45c44f552720902c5cc6861c93871691d758309ccf5742562
> VirusTotal report: [VirusTotal report link]
> Source code (public, MIT licence):
> https://github.com/aypranto/moment-organizer
>
> The app is a single native Win32 C program. It makes no network
> connections, downloads nothing, runs nothing hidden, and contains
> no payload — it only reads photos/videos, reads their dates, and
> copies or moves them into dated folders. The installer is a
> standard NSIS installer, built from the public source above, and
> the file is currently unsigned (code signing via SignPath
> Foundation is pending), which is why heuristic engines score it.
>
> Please review the file and remove the detection, and whitelist the
> SHA256 above. I am happy to provide the source, the build steps,
> or anything else you need.
>
> Thank you,
> Abu Yousuf Pranto
> Author, Moment Organizer
> https://github.com/aypranto/moment-organizer

### 1. CrowdStrike Falcon — `Win/grayware_confidence_60% (D)`

- **Where:** email **VTscanner@crowdstrike.com**
- **Detection to quote:** `Win/grayware_confidence_60% (D)`
- **Note:** CrowdStrike has no public false-positive web form; email
  is the published channel (listed on VirusTotal's false-positive
  contacts page). Use the shared text above. Expect one to two
  weeks for processing; re-scan ("Reanalyze") on VirusTotal
  afterwards and reply to the same thread if it still flags.

### 2. Huorong — `HVM:Backdoor/CobaltStrike.h`

- **Where:** email **seclab@huorong.cn**
- **Detection to quote:** `HVM:Backdoor/CobaltStrike.h`
- **Note:** Huorong has no public false-positive web form; email is
  the published channel. Use the shared text above. The "CobaltStrike"
  label is a heuristic guess — there is no Cobalt Strike or network
  code in the app.

### 3. SecureAge — `Malicious`

- **Where:** contact form **https://www.secureage.com/contact-us**
  (use the bottom / general option on the form)
- **Detection to quote:** `Malicious`
- **Note:** SecureAge publishes no false-positive email address, only
  the contact form. Paste the shared text into the form, include the
  SHA256 and the GitHub source link, and attach the installer if the
  form allows it.

### 4. Trapmine — `Malicious.high.ml.score`

- **Where:** email **fp@trapmine.com**
- **Detection to quote:** `Malicious.high.ml.score`
- **Note:** the community false-positive list notes Trapmine was
  concluding operations at the end of the year, so a reply may not
  come. Send the email anyway, and rely on re-scanning plus signing
  and reputation for this engine.

### 5. Tamiza — `ML:Win32/Generic.T5`

- **Where:** no published false-positive contact could be found for
  Tamiza (checked 2026-12-11 — it is not on VirusTotal's
  false-positive contacts list and publishes no submission form or
  email for this).
- **Detection to quote:** `ML:Win32/Generic.T5`
- **What to do instead:** re-scan the file on VirusTotal after the
  other vendors clear it and after the file is code-signed; ML
  generic labels like this one usually drop once the file gains
  reputation and a valid signature. If a Tamiza contact appears
  later, use the shared text above.

## Sources

- VirusTotal false-positive contacts (checked 2026-12-11):
  https://docs.virustotal.com/docs/false-positive-contacts
- Community false-positive contact list:
  https://github.com/yaronelh/False-Positive-Center
- VirusTotal on what a low detection count means:
  https://docs.virustotal.com/docs/false-positive
