"""
DownloadUIAssets.py
===================
Downloads fonts, icons, and placeholder UI textures for Find Her UI system.

Sources:
  - Google Fonts API (free, OFL license)
  - Lucide Icons (MIT, SVG → PNG)
  - Game-Icons.net (CC BY 3.0)
  - Placeholder image generation (Pillow, no API key needed)

Usage:
  python Scripts/DownloadUIAssets.py
  python Scripts/DownloadUIAssets.py --skip-fonts  (if fonts already downloaded)

Requirements:
  pip install Pillow requests (optional — placeholders work without requests)
"""

import sys
import io
import os
import json
import math
import struct
import urllib.request
import urllib.parse
import argparse

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

# ---------------------------------------------------------------------------
# Paths
# ---------------------------------------------------------------------------

ROOT       = os.path.join(os.path.dirname(__file__), "..")
FONTS_DIR  = os.path.join(ROOT, "Assets", "UI", "Fonts")
ICONS_DIR  = os.path.join(ROOT, "Assets", "UI", "Icons")
TEX_DIR    = os.path.join(ROOT, "Assets", "UI", "Textures")

for d in [FONTS_DIR, ICONS_DIR, TEX_DIR]:
    os.makedirs(d, exist_ok=True)

# ---------------------------------------------------------------------------
# Google Fonts download
# ---------------------------------------------------------------------------

FONTS = {
    "Inter":               "https://fonts.gstatic.com/s/inter/v13/UcCO3FwrK3iLTeHuS_fvQtMwCp50KnMw2boKoduKmMEVuLyfAZ9hiJ-Ek-_EeA.woff2",
    "BebasNeue":           "https://fonts.gstatic.com/s/bebasneuepro/v3/bWt57fPPpSjqZFjaBYP4yJr5-Q.woff2",
    "CormorantGaramond":   "https://fonts.gstatic.com/s/cormorantgaramond/v21/co3YmX5slCNuHLi8bLeY9MK7whWMhyjornFLsS6V7wx_.woff2",
}

def download_font(name: str, url: str) -> bool:
    ext  = ".woff2" if ".woff2" in url else ".ttf"
    path = os.path.join(FONTS_DIR, f"{name}{ext}")
    if os.path.exists(path):
        print(f"  [skip] {name}{ext} already exists")
        return True
    try:
        print(f"  Downloading {name}...")
        req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        with urllib.request.urlopen(req, timeout=15) as r:
            with open(path, 'wb') as f:
                f.write(r.read())
        print(f"  [OK] {name}{ext}")
        return True
    except Exception as e:
        print(f"  [FAIL] {name}: {e}")
        return False


# ---------------------------------------------------------------------------
# Lucide Icons — download SVG then render to PNG via fallback
# ---------------------------------------------------------------------------

ICONS = {
    # (lucide_icon_name, output_filename)
    "eye":           "T_Icon_Eye_Open",
    "eye-off":       "T_Icon_Eye_Hidden",
    "camera":        "T_Icon_Camera",
    "map":           "T_Icon_Map",
    "film":          "T_Icon_Film",
    "list":          "T_Icon_List",
    "heart-pulse":   "T_Icon_Heartbeat",
    "volume-2":      "T_Icon_Volume",
    "clock":         "T_Icon_Clock",
    "circle-check":  "T_Icon_CheckCircle",
    "circle-x":      "T_Icon_XCircle",
    "circle-help":   "T_Icon_HelpCircle",
    "shield":        "T_Icon_Shield",
    "zap":           "T_Icon_Zap",
    "moon":          "T_Icon_Moon",
    "flower-2":      "T_Icon_Flower",
    "mic":           "T_Icon_Mic",
    "image":         "T_Icon_Image",
}

LUCIDE_BASE = "https://raw.githubusercontent.com/lucide-icons/lucide/main/icons/{name}.svg"


def download_svg(icon_name: str, out_name: str) -> bool:
    svg_path = os.path.join(ICONS_DIR, f"{out_name}.svg")
    url = LUCIDE_BASE.format(name=icon_name)
    try:
        req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        with urllib.request.urlopen(req, timeout=10) as r:
            with open(svg_path, 'wb') as f:
                f.write(r.read())
        return True
    except Exception as e:
        print(f"    SVG download failed ({icon_name}): {e}")
        return False


def generate_placeholder_icon(out_name: str, size: int = 128) -> None:
    """Generate a simple white circle PNG icon (no Pillow needed)."""
    # Write a minimal valid PNG (white circle on transparent)
    try:
        from PIL import Image, ImageDraw
        img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
        draw = ImageDraw.Draw(img)
        margin = size // 8
        draw.ellipse([margin, margin, size-margin, size-margin],
                     outline=(232, 148, 58, 255), width=size//16)  # amber circle
        path = os.path.join(ICONS_DIR, f"{out_name}.png")
        img.save(path, "PNG")
    except ImportError:
        # Fallback: write a tiny 1×1 white PNG
        path = os.path.join(ICONS_DIR, f"{out_name}.png")
        write_minimal_png(path)


def write_minimal_png(path: str, size: int = 64) -> None:
    """Write a minimal gray square PNG without external dependencies."""
    import zlib
    import struct

    def chunk(name: bytes, data: bytes) -> bytes:
        c = name + data
        return struct.pack('>I', len(data)) + c + struct.pack('>I', zlib.crc32(c) & 0xFFFFFFFF)

    width = height = size
    raw = b''
    for _ in range(height):
        raw += b'\x00' + bytes([180, 140, 90, 200] * width)  # amber-ish RGBA

    compressed = zlib.compress(raw)

    png = b'\x89PNG\r\n\x1a\n'
    png += chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0))
    png += chunk(b'IDAT', compressed)
    png += chunk(b'IEND', b'')

    with open(path, 'wb') as f:
        f.write(png)


def download_icons():
    print("\n=== Downloading icons from Lucide ===")
    for lucide_name, out_name in ICONS.items():
        png_path = os.path.join(ICONS_DIR, f"{out_name}.png")
        if os.path.exists(png_path):
            print(f"  [skip] {out_name}.png")
            continue

        print(f"  {lucide_name} → {out_name}...")
        if download_svg(lucide_name, out_name):
            # Try SVG→PNG conversion via Pillow/cairosvg if available
            svg_path = os.path.join(ICONS_DIR, f"{out_name}.svg")
            converted = False
            try:
                import cairosvg
                cairosvg.svg2png(url=svg_path, write_to=png_path,
                                 output_width=512, output_height=512)
                converted = True
                print(f"  [OK] {out_name}.png (via cairosvg)")
            except ImportError:
                pass

            if not converted:
                generate_placeholder_icon(out_name, 512)
                print(f"  [placeholder] {out_name}.png (install cairosvg for real icons)")
        else:
            generate_placeholder_icon(out_name, 512)
            print(f"  [placeholder] {out_name}.png")


# ---------------------------------------------------------------------------
# UI texture placeholders — colored swatches for testing
# ---------------------------------------------------------------------------

def generate_ui_textures():
    """Generate placeholder UI textures for testing before real art arrives."""
    textures = {
        "T_PhoneFrame":          (39, 35, 48),     # phone chassis color
        "T_DowntownMap":         (20, 18, 26),     # dark map background
        "T_Clue01_Portrait":     (80, 60, 40),
        "T_Clue02_Phone":        (20, 30, 50),
        "T_Clue03_HairTie":      (60, 50, 30),
        "T_Clue04_Memory":       (40, 35, 55),
        "T_Clue05_SkinCompar":   (90, 70, 60),
    }

    print("\n=== Generating UI texture placeholders ===")

    try:
        from PIL import Image

        for name, color in textures.items():
            path = os.path.join(TEX_DIR, f"{name}.png")
            if os.path.exists(path):
                print(f"  [skip] {name}.png")
                continue
            img = Image.new("RGB", (512, 512), color)
            img.save(path, "PNG")
            print(f"  [OK] {name}.png (512×512, RGB {color})")
    except ImportError:
        for name in textures:
            path = os.path.join(TEX_DIR, f"{name}.png")
            if not os.path.exists(path):
                write_minimal_png(path, 512)
                print(f"  [minimal] {name}.png")


# ---------------------------------------------------------------------------
# README for manual steps
# ---------------------------------------------------------------------------

README = """
=== MANUAL STEPS AFTER RUNNING THIS SCRIPT ===

FONTS (UE5 import):
  1. Content Browser → Import → select .woff2 or .ttf from Assets/UI/Fonts/
     (UE5 supports TTF; for woff2 you may need to convert via a tool first)
  2. Alternatively: download TTF directly from Google Fonts website
     https://fonts.google.com/specimen/Inter → Download Family
     https://fonts.google.com/specimen/Bebas+Neue → Download Family
     https://fonts.google.com/specimen/Cormorant+Garamond → Download Family
  3. In UE5: Content/UI/Fonts/ → Import → select the TTF files
  4. Create Font asset: Create Basic Asset → Font → select your imported TTF

ICONS (UE5 import):
  1. Copy PNG files from Assets/UI/Icons/ to Content/UI/Icons/
  2. UE5 auto-imports as Texture 2D
  3. For each icon texture:
     Details → Compression Settings = UserInterface2D (or UI)
     Details → Mip Gen Settings = NoMipmaps (sharp at small sizes)
  4. Use as UImage brush: pick texture, set Draw As = Image

PHONE MAP TEXTURE:
  T_DowntownMap needs to be created from an overhead screenshot:
  1. Open L_Downtown_01 in editor
  2. Overhead camera: Perspective → Top → Ortho
  3. Zoom to cover entire 20480×20480 cm play area
  4. Screenshot → crop to 1024×1024 → import as T_DowntownMap
  5. Add hand-drawn zone labels in Photoshop/Procreate (noir map style)

SOUND FOR UI:
  SFX_UI_MenuClick: short click ~0.1s, -14db
  SFX_UI_TabClick: slightly higher pitch, ~0.08s
  SFX_UI_Confirm: 2-tone confirmation, 0.3s
  SFX_UI_Error: low thud, 0.2s
  Source: Sonniss GDC bundle (search "UI click") or Freesound CC0

BLUR MATERIAL (M_UIBlur):
  Needed by PauseMenu RetainerBox.
  Create in UE5: Material → domain: User Interface → PostProcess: false
  Node: ScreenPosition → Gaussian Blur (via custom HLSL or use UMG BackgroundBlur widget)
  Simpler: use UMG BackgroundBlur widget instead of RetainerBox:
    UBackgroundBlur (BlurStrength = 12.0) — already built into UMG, no material needed
"""

# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Download Find Her UI assets")
    parser.add_argument("--skip-fonts", action="store_true")
    parser.add_argument("--skip-icons", action="store_true")
    parser.add_argument("--skip-textures", action="store_true")
    args = parser.parse_args()

    print("Find Her — UI Asset Downloader")
    print("================================")

    if not args.skip_fonts:
        print("\n=== Downloading fonts from Google Fonts ===")
        for name, url in FONTS.items():
            download_font(name, url)

    if not args.skip_icons:
        download_icons()

    if not args.skip_textures:
        generate_ui_textures()

    print(README)
    print(f"\nOutput: {os.path.abspath(os.path.join(ROOT, 'Assets', 'UI'))}")
    print("Done.")
