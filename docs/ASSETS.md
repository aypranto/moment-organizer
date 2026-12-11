# App icon and screenshots

The app icon is a green folder logo (white photo icon + white play button).
It is the icon for `MomentOrganizer.exe`, for `MomentOrganizer-Setup.exe`,
and in the app header.

## Why the icon files are not in this repository (yet)

The GitHub connector used to publish this repository only uploads UTF-8
text files, so binary files (`.ico`, `.png`) could not be pushed with the
initial upload. They are added by dragging them into the GitHub web UI
(see below) — after that, the repository is complete and builds exactly as
documented.

## Files to add via the GitHub web UI

1. Go to the repository on github.com and open the `assets/` folder.
2. Drag in:
   - `MomentOrganizer.ico` — multi-size icon (16/32/48/64/128/256).
   - `MomentOrganizer-logo.png` — the 1600×1600 logo.
3. Open `docs/screenshots/` and drag in the v1.4 screenshots:
   `screenshot-v1.4-light.png`, `screenshot-v1.4-dark.png`,
   `screenshot-v1.4-small.png`, `screenshot-v1.4-medium.png`,
   `screenshot-v1.4-max.png`, `screenshot-v1.4-installer-icon.png`.

## Making the .ico from the logo

If you only have the PNG, convert it with Python + Pillow:

```text
pip install pillow
python tools/make-icon.py MomentOrganizer-logo.png MomentOrganizer.ico
```

`tools/make-icon.py` (in this repo) writes a multi-size `.ico`
(16, 32, 48, 64, 128, 256). The installer script references
`MomentOrganizer.ico` in the repository root, so keep the file there
(or update the `Icon` / `MUI_ICON` paths in `MomentOrganizer-Setup.nsi`
and the `ICON` line in `MomentOrganizer.rc`).
