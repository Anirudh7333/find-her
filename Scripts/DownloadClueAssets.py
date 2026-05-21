"""
Find Her — Clue Asset Downloader
Downloads:
  - Portrait photos from Unsplash (for in-game photo clues)
  - Ambient audio from Freesound.org (for voice memo atmosphere)
  - Generates clue thumbnail frames from downloaded portraits
"""

import sys, requests, os, time, json, shutil
from pathlib import Path
from urllib.parse import quote

if sys.stdout.encoding != 'utf-8':
    import io
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

try:
    from PIL import Image, ImageDraw, ImageFilter, ImageEnhance
    HAS_PIL = True
except ImportError:
    HAS_PIL = False
    print("[warn] Pillow not installed - photo processing skipped (pip install Pillow)")

BASE    = Path(__file__).parent.parent
CLUES   = BASE / "Assets" / "Clues"
HEADERS = {"User-Agent": "FindHerGame/1.0 (gamedev research)"}

# ============================================================
# UNSPLASH — Portrait Photos for Photo Clues
# The Unsplash demo API allows 50 requests/hour without a key.
# Sign up at unsplash.com/developers for a real key.
# ============================================================

UNSPLASH_API = "https://api.unsplash.com"

# Replace with your Unsplash Access Key from unsplash.com/developers
# Free tier: 50 requests/hour. Register takes 2 min, no payment needed.
UNSPLASH_KEY = "YOUR_UNSPLASH_ACCESS_KEY_HERE"

PORTRAIT_SEARCHES = [
    {
        "id":    "CLUE_01_portrait",
        "query": "woman portrait necklace jewelry close-up",
        "note":  "Real girl photo — silver pendant visible",
        "use":   "Clue 1 (Silver Pendant) — Pin in Zone B apartment window",
    },
    {
        "id":    "CLUE_02_apartment",
        "query": "woman city window night portrait cinematic",
        "note":  "Photo of girl framed in window at night",
        "use":   "Clue 2 background — audio log found with this photo",
    },
    {
        "id":    "CLUE_04_cheek",
        "query": "woman portrait close-up cheek skin natural",
        "note":  "Close-up showing cheek area — crop to show mole area",
        "use":   "Clue 4 (Mole) — memory flashback reference image",
    },
    {
        "id":    "CLUE_05_skin",
        "query": "woman portrait warm golden skin tone bokeh",
        "note":  "Warm-toned portrait for skin comparison clue",
        "use":   "Clue 5 (Warmer Skin Tone) — pinned photo Zone D",
    },
    {
        "id":    "MISC_crowd",
        "query": "crowd people street night city blur",
        "note":  "Background photo for alley clue collectable texture",
        "use":   "Texture for dropped photo prop in Zone C",
    },
]

def download_unsplash_portraits():
    print("\n=== Unsplash Portrait Photos ===")
    out = CLUES / "Photos"
    out.mkdir(parents=True, exist_ok=True)

    if UNSPLASH_KEY == "YOUR_UNSPLASH_ACCESS_KEY_HERE":
        print("  [!] No Unsplash key set.")
        print("  Register free at: https://unsplash.com/developers")
        print("  Then set UNSPLASH_KEY in this script.")
        print("\n  Alternative: Download manually from Unsplash:")
        for p in PORTRAIT_SEARCHES:
            query_encoded = quote(p["query"])
            print(f"    {p['id']}: https://unsplash.com/s/photos/{query_encoded}")
            print(f"    Use: {p['use']}")
        _write_photo_guide(out)
        return []

    downloaded = []
    for search in PORTRAIT_SEARCHES:
        dest = out / f"{search['id']}.jpg"
        if dest.exists():
            print(f"  {search['id']}: already downloaded")
            downloaded.append(str(dest))
            continue

        try:
            r = requests.get(
                f"{UNSPLASH_API}/photos/random",
                params={"query": search["query"], "orientation": "portrait"},
                headers={**HEADERS, "Authorization": f"Client-ID {UNSPLASH_KEY}"},
                timeout=15
            )
            if r.status_code != 200:
                print(f"  [!] {search['id']}: HTTP {r.status_code}")
                continue

            data = r.json()
            img_url = data["urls"]["regular"]

            img_r = requests.get(img_url, headers=HEADERS, timeout=30, stream=True)
            if img_r.status_code == 200:
                dest.write_bytes(img_r.content)
                print(f"  {search['id']}: {data['alt_description'] or 'portrait'} [{len(img_r.content)//1024}KB]")
                if HAS_PIL:
                    _process_photo_as_clue(dest, search['id'])
                downloaded.append(str(dest))
            time.sleep(0.5)
        except Exception as e:
            print(f"  Error {search['id']}: {e}")

    _write_photo_guide(out)
    print(f"  Downloaded {len(downloaded)} portraits -> {out}")
    return downloaded


def _process_photo_as_clue(img_path: Path, clue_id: str):
    """Crop, desaturate slightly, add photo-paper effect to look like a real photo."""
    try:
        img = Image.open(img_path).convert("RGB")

        # Center crop to 512x512
        w, h = img.size
        min_dim = min(w, h)
        left = (w - min_dim) // 2
        top  = (h - min_dim) // 2
        img  = img.crop((left, top, left + min_dim, top + min_dim))
        img  = img.resize((512, 512), Image.LANCZOS)

        # Slight desaturation (personal photo look, not Instagram-bright)
        enhancer = ImageEnhance.Color(img)
        img = enhancer.enhance(0.85)

        # Slightly warm the whites
        r, g, b = img.split()
        r = r.point(lambda x: min(255, int(x * 1.05)))
        b = b.point(lambda x: int(x * 0.97))
        img = Image.merge("RGB", (r, g, b))

        # Add very subtle vignette
        vignette = Image.new("L", (512, 512), 255)
        draw = ImageDraw.Draw(vignette)
        for i in range(60):
            alpha = int(255 - (255 * i / 60))
            draw.ellipse([i, i, 511-i, 511-i], outline=alpha)
        img = Image.composite(img, img.point(lambda x: x * 0.6), vignette)

        # Save processed version
        out_path = img_path.parent / f"{clue_id}_processed.jpg"
        img.save(out_path, "JPEG", quality=88)
        print(f"    -> processed: {out_path.name}")
    except Exception as e:
        print(f"    [warn] Processing failed: {e}")


def _write_photo_guide(out_dir: Path):
    guide = out_dir / "PHOTO_SOURCES.md"
    lines = ["# Clue Photo Sources\n\n",
             "## Manual Download Instructions\n\n",
             "All photos are free from Unsplash (Unsplash License — commercial use OK, no attribution required).\n\n",
             "| Clue ID | Search Query | Use | Download |\n",
             "|---------|-------------|-----|----------|\n"]
    for p in PORTRAIT_SEARCHES:
        q = quote(p['query'])
        lines.append(f"| {p['id']} | {p['query']} | {p['use']} | "
                     f"[Unsplash](https://unsplash.com/s/photos/{q}) |\n")
    lines.append("\n## Processing\n")
    lines.append("After downloading, rename files to match the Clue ID above.\n")
    lines.append("Run this script with PIL installed to auto-process: `pip install Pillow`\n")
    lines.append("Processed images will be 512x512 JPEG with photo-paper aesthetic.\n")
    lines.append("\n## Import into UE5\n")
    lines.append("Content Browser -> Import -> select JPEG -> Texture Type: 2D Texture\n")
    lines.append("Assign to UClueDataAsset -> JournalImage field\n")
    guide.write_text("".join(lines), encoding="utf-8")


# ============================================================
# FREESOUND.ORG — Ambient Audio for Audio Log Clues
# API key: register free at freesound.org/apiv2/apply/
# ============================================================

FREESOUND_API = "https://freesound.org/apiv2"

# Register free at: https://freesound.org/apiv2/apply/
FREESOUND_KEY = "YOUR_FREESOUND_API_KEY_HERE"

AUDIO_SEARCHES = [
    {
        "id":    "ambience_phone_static",
        "query": "phone static recording voice memo",
        "tags":  "noise static recording",
        "note":  "Background texture for audio log clue",
        "use":   "Mix under voice memo audio in CLUE_02",
    },
    {
        "id":    "ambience_alley_night",
        "query": "city alley night rain ambience",
        "tags":  "city rain night ambience",
        "note":  "Environmental audio for clue discovery moments",
        "use":   "Play during Zone C clue discovery",
    },
    {
        "id":    "sfx_paper_rustle",
        "query": "paper rustle crinkle photograph",
        "tags":  "paper crinkle",
        "note":  "Picking up a photo sound effect",
        "use":   "PickupSound for CLUE_01, CLUE_05 (photo type)",
    },
    {
        "id":    "sfx_glimmer_mystery",
        "query": "glimmer sparkle mystery discovery",
        "tags":  "sparkle discovery magic",
        "note":  "Positive discovery sting",
        "use":   "PickupSound for CLUE_03 (jasmine object)",
    },
    {
        "id":    "memory_whoosh",
        "query": "whoosh transition memory dream",
        "tags":  "whoosh transition",
        "note":  "Sound for memory flashback fade in",
        "use":   "MemoryFlashbackVolume fade-in audio",
    },
]

def download_freesound_audio():
    print("\n=== Freesound.org Audio Assets ===")
    out = CLUES / "Audio"
    out.mkdir(parents=True, exist_ok=True)

    if FREESOUND_KEY == "YOUR_FREESOUND_API_KEY_HERE":
        print("  [!] No Freesound API key set.")
        print("  Register free at: https://freesound.org/apiv2/apply/")
        print("\n  Alternative: Download manually from Freesound:")
        for a in AUDIO_SEARCHES:
            q = quote(a["query"])
            print(f"    {a['id']}: https://freesound.org/search/?q={q}")
            print(f"    Use: {a['use']}")
        _write_audio_guide(out)
        return []

    downloaded = []
    for search in AUDIO_SEARCHES:
        try:
            r = requests.get(
                f"{FREESOUND_API}/search/text/",
                params={
                    "query":  search["query"],
                    "filter": "duration:[0.5 TO 30]",
                    "fields": "id,name,previews,duration,license",
                    "page_size": 3,
                    "token": FREESOUND_KEY,
                },
                headers=HEADERS, timeout=15
            )
            results = r.json().get("results", [])
            if not results:
                print(f"  No results: {search['id']}")
                continue

            # Pick the shortest result (usually a clean SFX)
            best = min(results, key=lambda x: abs(x.get("duration", 99) - 3.0))
            preview_url = best["previews"].get("preview-hq-mp3") or \
                          best["previews"].get("preview-lq-mp3")

            if not preview_url:
                print(f"  No preview URL: {search['id']}")
                continue

            dest = out / f"{search['id']}.mp3"
            if dest.exists():
                downloaded.append(str(dest))
                continue

            audio_r = requests.get(preview_url, headers=HEADERS, timeout=30)
            if audio_r.status_code == 200:
                dest.write_bytes(audio_r.content)
                print(f"  {search['id']}: {best['name']} [{best['duration']:.1f}s]")
                downloaded.append(str(dest))
            time.sleep(0.3)
        except Exception as e:
            print(f"  Error {search['id']}: {e}")

    _write_audio_guide(out)
    print(f"  Downloaded {len(downloaded)} audio files -> {out}")
    return downloaded


def _write_audio_guide(out_dir: Path):
    guide = out_dir / "AUDIO_SOURCES.md"
    lines = ["# Clue Audio Sources\n\n",
             "## Voice Memos — ElevenLabs (Free Tier)\n\n",
             "Use ElevenLabs free tier to generate the voice memo for CLUE_02:\n\n",
             "1. Go to: https://elevenlabs.io/ (free, no credit card)\n",
             "2. Select voice: 'Bella' or 'Elli' (soft female voice)\n",
             "3. Generate lines for CLUE_02 voice transcript:\n\n",
             "```\n",
             "Voice memo transcript for CLUE_02_VoiceMemo.mp3:\n",
             "[light static, sounds like a phone recording]\n",
             "\"Hey... if you're hearing this... I'm still out there.\n",
             " Don't trust the others. Their voices carry something wrong,\n",
             " something extra that shouldn't be there. Mine doesn't.\n",
             " That's how you'll know. Just listen.\"\n",
             "[static fades]\n",
             "```\n\n",
             "4. Download as MP3\n",
             "5. Import into UE5 as Sound Wave asset\n",
             "6. Assign to ClueDataAsset_02.VoiceMemoAudio\n\n",
             "## SFX Sources\n\n",
             "| ID | Freesound Search | Use | License |\n",
             "|----|-----------------|-----|--------|\n"]
    for a in AUDIO_SEARCHES:
        q = quote(a["query"])
        lines.append(f"| {a['id']} | [{a['query']}](https://freesound.org/search/?q={q}) "
                     f"| {a['use']} | CC0 preferred |\n")
    lines.append("\n## UE5 Import\n")
    lines.append("Content Browser -> Import -> select MP3 -> import as Sound Wave\n")
    lines.append("Assign to ClueDataAsset -> PickupSound or VoiceMemoAudio\n")
    guide.write_text("".join(lines), encoding="utf-8")


# ============================================================
# CLUE THUMBNAIL FRAMES — Generate placeholder frames
# ============================================================

def generate_placeholder_thumbnails():
    print("\n=== Generating Placeholder Clue Thumbnails ===")
    if not HAS_PIL:
        print("  Skipped — install Pillow: pip install Pillow")
        return

    out = CLUES / "Photos" / "Placeholders"
    out.mkdir(parents=True, exist_ok=True)

    clues = [
        ("CLUE_01", "PHOTO", "Silver Pendant",    "#3080FF"),
        ("CLUE_02", "AUDIO", "Voice Memo",        "#40D970"),
        ("CLUE_03", "OBJECT","Jasmine Perfume",   "#FFB820"),
        ("CLUE_04", "MEMORY","A Face Remembered", "#CC44FF"),
        ("CLUE_05", "PHOTO", "Warmer Light",      "#3080FF"),
    ]

    for cid, ctype, label, color in clues:
        img = Image.new("RGB", (512, 512), (20, 18, 24))
        draw = ImageDraw.Draw(img)

        # Type badge
        r = int(color[1:3], 16)
        g = int(color[3:5], 16)
        b = int(color[5:7], 16)
        draw.rectangle([20, 20, 140, 52], fill=(r, g, b))
        draw.text((30, 28), ctype, fill=(255, 255, 255))

        # ID
        draw.text((20, 70), cid, fill=(180, 180, 180))

        # Label
        draw.text((20, 110), label, fill=(255, 245, 230))

        # Placeholder icon — camera / mic / box / brain
        icons = {"PHOTO":"[PHOTO]","AUDIO":"[AUDIO]","OBJECT":"[PROP]","MEMORY":"[MEM]"}
        draw.text((180, 230), icons.get(ctype, "[?]"), fill=(100, 100, 100))

        draw.text((20, 460), "Replace with actual asset", fill=(60, 60, 60))
        draw.text((20, 480), "512x512 JPEG recommended", fill=(60, 60, 60))

        out_path = out / f"{cid}_placeholder.png"
        img.save(out_path)
        print(f"  {cid} -> {out_path.name}")

    print(f"  Generated 5 placeholders -> {out}")


# ============================================================
# MAIN
# ============================================================

if __name__ == "__main__":
    print("=" * 60)
    print("  Find Her — Clue Asset Downloader")
    print("=" * 60)

    photos = download_unsplash_portraits()
    audio  = download_freesound_audio()
    generate_placeholder_thumbnails()

    print("\n" + "=" * 60)
    print(f"  Photos downloaded:  {len(photos)}")
    print(f"  Audio downloaded:   {len(audio)}")
    print(f"  Output: {CLUES}")
    print("=" * 60)
    print("\nNext steps:")
    print("  1. Add Unsplash/Freesound API keys to this script")
    print("  2. Generate voice memo at https://elevenlabs.io/")
    print("  3. Import assets into UE5 Content/Clues/Media/")
    print("  4. Create 5x UClueDataAsset instances in Content/Clues/Data/")
    print("  5. See Content/Clues/CLUE_DATA_DEFINITIONS.md for all field values")
