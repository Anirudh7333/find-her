"""
DownloadMovementAudio.py
========================
Downloads footstep SFX and chase audio for Find Her Stage 9.

Sources:
  - Freesound.org API (CC0/CC-BY license filter)
  - Sonniss GDC bundle references (manual download links)
  - Placeholder generation (no API key required)

Usage:
  python Scripts/DownloadMovementAudio.py [--key YOUR_FREESOUND_KEY]

Without --key: generates placeholder silence WAV files so the
project compiles and sound slots are present in UE5.

Freesound API key: Register free at https://freesound.org/apiv2/apply/
"""

import sys
import io
import os
import struct
import argparse
import json
import time
import urllib.request
import urllib.parse

# Fix Windows console encoding
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

# ---------------------------------------------------------------------------
# Config
# ---------------------------------------------------------------------------

OUTPUT_BASE = os.path.join(os.path.dirname(__file__), "..", "Assets", "Audio")

FOOTSTEP_DIR  = os.path.join(OUTPUT_BASE, "Footsteps")
CHASE_DIR     = os.path.join(OUTPUT_BASE, "Chase")
AMBIENT_DIR   = os.path.join(OUTPUT_BASE, "Ambient")

# Freesound search queries for each surface type
FOOTSTEP_QUERIES = {
    "Concrete": ("concrete footstep impact hard", "SFX_Footstep_Concrete"),
    "Metal":    ("metal footstep clank",          "SFX_Footstep_Metal"),
    "Wood":     ("wood footstep floor creak",     "SFX_Footstep_Wood"),
    "Gravel":   ("gravel footstep crunch",        "SFX_Footstep_Gravel"),
    "Water":    ("water splash footstep puddle",  "SFX_Footstep_Water"),
    "Grass":    ("grass footstep soft",           "SFX_Footstep_Grass"),
    "Carpet":   ("carpet soft footstep muffled",  "SFX_Footstep_Carpet"),
}

CHASE_QUERIES = {
    "Heartbeat_Slow": ("heartbeat slow calm single",         "SFX_Heartbeat_Slow"),
    "Heartbeat_Fast": ("heartbeat fast panic loop",          "SFX_Heartbeat_Fast"),
    "Breathing_Heavy":("heavy breathing exhausted loop",     "SFX_Breathing_Heavy"),
    "Breathing_Quiet":("quiet breathing calm",               "SFX_Breathing_Quiet"),
    "Caught_Sting":   ("horror sting caught discovered",     "SFX_Caught_Sting"),
}

# ---------------------------------------------------------------------------
# WAV placeholder generator
# ---------------------------------------------------------------------------

def write_silent_wav(path: str, duration_sec: float = 1.0, sample_rate: int = 44100):
    """Write a silent mono 16-bit PCM WAV file."""
    num_samples = int(duration_sec * sample_rate)
    data_size   = num_samples * 2  # 16-bit = 2 bytes

    with open(path, 'wb') as f:
        # RIFF header
        f.write(b'RIFF')
        f.write(struct.pack('<I', 36 + data_size))
        f.write(b'WAVE')
        # fmt chunk
        f.write(b'fmt ')
        f.write(struct.pack('<I', 16))        # chunk size
        f.write(struct.pack('<H', 1))         # PCM
        f.write(struct.pack('<H', 1))         # mono
        f.write(struct.pack('<I', sample_rate))
        f.write(struct.pack('<I', sample_rate * 2))  # byte rate
        f.write(struct.pack('<H', 2))         # block align
        f.write(struct.pack('<H', 16))        # bits per sample
        # data chunk
        f.write(b'data')
        f.write(struct.pack('<I', data_size))
        f.write(b'\x00' * data_size)


def generate_placeholders():
    """Generate all placeholder WAV files without API access."""
    for directory in [FOOTSTEP_DIR, CHASE_DIR, AMBIENT_DIR]:
        os.makedirs(directory, exist_ok=True)

    print("\n=== Generating placeholder WAV files ===")

    for surface, (query, name) in FOOTSTEP_QUERIES.items():
        # 3 variations per surface
        for i in range(1, 4):
            path = os.path.join(FOOTSTEP_DIR, f"{name}_{i:02d}.wav")
            write_silent_wav(path, duration_sec=0.2)
            print(f"  [placeholder] {os.path.basename(path)}")

    for key, (query, name) in CHASE_QUERIES.items():
        duration = 3.0 if "loop" in query.lower() else 1.5
        path = os.path.join(CHASE_DIR, f"{name}.wav")
        write_silent_wav(path, duration_sec=duration)
        print(f"  [placeholder] {os.path.basename(path)}")

    print("\nPlaceholders generated. Replace with real SFX before shipping.")


# ---------------------------------------------------------------------------
# Freesound API download
# ---------------------------------------------------------------------------

FREESOUND_BASE = "https://freesound.org/apiv2"


def freesound_search(query: str, api_key: str, max_results: int = 5) -> list:
    params = urllib.parse.urlencode({
        "query":    query,
        "fields":   "id,name,previews,license,duration",
        "filter":   "license:\"Creative Commons 0\" duration:[0.1 TO 5]",
        "page_size": max_results,
        "token":    api_key,
    })
    url = f"{FREESOUND_BASE}/search/text/?{params}"
    try:
        with urllib.request.urlopen(url, timeout=10) as resp:
            data = json.loads(resp.read().decode())
            return data.get("results", [])
    except Exception as e:
        print(f"    Freesound search failed: {e}")
        return []


def freesound_download(result: dict, dest_path: str, api_key: str) -> bool:
    preview_url = result.get("previews", {}).get("preview-hq-mp3")
    if not preview_url:
        return False
    try:
        req = urllib.request.Request(preview_url,
            headers={"Authorization": f"Token {api_key}"})
        with urllib.request.urlopen(req, timeout=20) as resp:
            with open(dest_path, 'wb') as f:
                f.write(resp.read())
        return True
    except Exception as e:
        print(f"    Download failed: {e}")
        return False


def download_with_api(api_key: str):
    for directory in [FOOTSTEP_DIR, CHASE_DIR, AMBIENT_DIR]:
        os.makedirs(directory, exist_ok=True)

    print("\n=== Downloading footstep sounds from Freesound ===")
    for surface, (query, name) in FOOTSTEP_QUERIES.items():
        print(f"\n  Searching: {query}")
        results = freesound_search(query, api_key, max_results=4)

        downloaded = 0
        for i, result in enumerate(results[:3]):
            ext  = ".mp3"
            path = os.path.join(FOOTSTEP_DIR, f"{name}_{i+1:02d}{ext}")
            if freesound_download(result, path, api_key):
                print(f"    [OK] {result['name'][:50]} → {os.path.basename(path)}")
                downloaded += 1
            time.sleep(0.3)

        if downloaded == 0:
            # Fallback to placeholder
            for i in range(1, 3):
                path = os.path.join(FOOTSTEP_DIR, f"{name}_{i:02d}.wav")
                write_silent_wav(path, 0.2)
                print(f"    [placeholder] {os.path.basename(path)}")

    print("\n=== Downloading chase audio from Freesound ===")
    for key, (query, name) in CHASE_QUERIES.items():
        print(f"\n  Searching: {query}")
        results = freesound_search(query, api_key, max_results=3)

        if results:
            ext  = ".mp3"
            path = os.path.join(CHASE_DIR, f"{name}{ext}")
            if freesound_download(results[0], path, api_key):
                print(f"    [OK] {results[0]['name'][:50]}")
            time.sleep(0.3)
        else:
            duration = 3.0 if "loop" in query.lower() else 1.5
            path = os.path.join(CHASE_DIR, f"{name}.wav")
            write_silent_wav(path, duration)
            print(f"    [placeholder] {os.path.basename(path)}")


# ---------------------------------------------------------------------------
# Manual download guide
# ---------------------------------------------------------------------------

MANUAL_GUIDE = """
=== Manual Download Guide ===

SONNISS GDC AUDIO BUNDLE (Free, professional quality)
  https://sonniss.com/gameaudiogdc
  Download all years (2015–2023), extract, then:
    Search "footstep concrete" → pick 3 samples → rename to SFX_Footstep_Concrete_01.wav etc.
    Search "footstep metal"    → pick 3 samples
    Search "footstep gravel"   → pick 3 samples
    Search "heartbeat"         → SFX_Heartbeat_Fast.wav
    Search "breathing"         → SFX_Breathing_Heavy.wav

FREESOUND.ORG (CC0 filter)
  https://freesound.org/search/?q=footstep+concrete&f=license%3A%22Creative+Commons+0%22
  Sort by rating, download top results.

IMPORT INTO UE5:
  1. Copy WAV files to Content/Audio/Footsteps/ and Content/Audio/Chase/
  2. UE5 auto-imports as Sound Wave assets
  3. Assign to FootstepComponent properties in BP_FindHerCharacter:
       Sound_Concrete = SFX_Footstep_Concrete_01 (or a SoundCue with random node)
  4. For heartbeat/breathing: assign to ChaseAudioComponent slots

SOUND CUES (recommended for variations):
  For each surface create SC_Footstep_<Surface>:
    SoundCue → Random Node → 3x SoundWave inputs (variations)
    Then assign SC_Footstep_Concrete to FootstepComponent.Sound_Concrete

HEARTBEAT LOOP:
  Import SFX_Heartbeat_Fast.wav
  Create SoundCue: Looping = true (or set in SoundWave)
  Assign to ChaseAudioComponent.HeartbeatSound
"""


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Download Find Her movement audio assets")
    parser.add_argument("--key", help="Freesound API key", default="")
    parser.add_argument("--placeholders-only", action="store_true",
                        help="Generate placeholders even if key is provided")
    args = parser.parse_args()

    print("Find Her — Movement Audio Downloader")
    print("=====================================")

    if args.placeholders_only or not args.key:
        generate_placeholders()
        print(MANUAL_GUIDE)
    else:
        download_with_api(args.key)

    print(f"\nOutput directory: {os.path.abspath(OUTPUT_BASE)}")
    print("Done.")
