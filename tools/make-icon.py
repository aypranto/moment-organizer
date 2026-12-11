#!/usr/bin/env python3
"""Make MomentOrganizer.ico from the logo PNG.

Usage:
    python tools/make-icon.py MomentOrganizer-logo.png MomentOrganizer.ico

Writes a multi-size Windows icon (16, 32, 48, 64, 128, 256).
Requires Pillow: pip install pillow
"""
import sys

try:
    from PIL import Image
except ImportError:
    sys.exit("Pillow is required: pip install pillow")

if len(sys.argv) != 3:
    sys.exit(__doc__)

src, dst = sys.argv[1], sys.argv[2]
img = Image.open(src).convert("RGBA")
img.save(dst, format="ICO", sizes=[(16, 16), (32, 32), (48, 48),
                                   (64, 64), (128, 128), (256, 256)])
print(f"Wrote {dst}")
