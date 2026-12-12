# App icon and screenshots

The app icon is a green folder logo (white photo icon + white play button).
It is the icon for `MomentOrganizer.exe`, for `MomentOrganizer-Setup.exe`,
and in the app header.

## Where the icon files live

The logo is committed at `assets/MomentOrganizer-logo.png` (1600×1600).
The multi-size `MomentOrganizer.ico` is **generated** from it during the
build (locally and in CI) with `tools/make-icon.py`, so no pre-built
binary icon needs to be stored in the repository. The installer also
embeds `MomentOrganizer-logo.png` from the repository root, so copy the
logo there before running `makensis` (the CI workflow does this).

## Making the .ico from the logo

If you only have the PNG, convert it with Python + Pillow:

```text
pip install pillow
python tools/make-icon.py MomentOrganizer-logo.png MomentOrganizer.ico
```

`tools/make-icon.py` (in this repo) writes a multi-size `.ico`
(16, 32, 48, 64, 128, 256). The installer script and `MomentOrganizer.rc`
reference `MomentOrganizer.ico` in the repository root — generate it
there before building, as shown above.
