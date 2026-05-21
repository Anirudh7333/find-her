
"""
DownloadAudioAssets.py — Find Her audio asset downloader

USAGE:
  python DownloadAudioAssets.py [--freesound-key YOUR_KEY] [--pixabay-key YOUR_KEY]

Without API keys: generates placeholder WAV files for every slot so UE5
can import and you can replace sounds incrementally as you source them.

With Freesound key (get free at freesound.org/apiv2/apply):
  Downloads CC0 sounds for footsteps, breathing, city ambience, player actions.

With Pixabay key (get free at pixabay.com/api/docs):
  Downloads music tracks for ambient/tension/chase/reunion stems.

OUTPUT STRUCTURE:
  Content/Audio/
    Footsteps/        SFX_Step_*.wav
    Breathing/        SFX_Breath_*.wav
    Heartbeat/        SFX_Heartbeat_*.wav
    City/             SFX_City_*.wav
    Witch/            SFX_Witch_*.wav
    Player/           SFX_Player_*.wav
    UI/               SFX_UI_*.wav
    Clues/            SFX_Clue_*.wav
    Music/            MUS_*.wav
    Voice/            (empty — source from ElevenLabs or Fiverr per VOICE_LINES.md)
"""

import argparse
import json
import math
import os
import struct
import time
import urllib.error
import urllib.parse
import urllib.request


# ---------------------------------------------------------------------------
# Placeholder WAV generator — no dependencies
# ---------------------------------------------------------------------------

def _write_wav(path: str, frequency: float = 440.0, duration: float = 0.5,
               sample_rate: int = 48000, amplitude: float = 0.25) -> None:
    num_samples = int(sample_rate * duration)
    data = bytearray(num_samples * 2)
    for i in range(num_samples):
        # Sine wave with fade-in and fade-out (10% each)
        fade = 1.0
        fade_samples = int(num_samples * 0.10)
        if i < fade_samples:
            fade = i / fade_samples
        elif i > num_samples - fade_samples:
            fade = (num_samples - i) / fade_samples
        sample = int(amplitude * fade * 32767 * math.sin(2 * math.pi * frequency * i / sample_rate))
        struct.pack_into('<h', data, i * 2, sample)

    byte_data = bytes(data)
    data_size = len(byte_data)
    fmt_chunk_size = 16
    header = struct.pack('<4sI4s4sIHHIIHH4sI',
        b'RIFF',
        36 + data_size,
        b'WAVE',
        b'fmt ',
        fmt_chunk_size,
        1,             # PCM
        1,             # mono
        sample_rate,
        sample_rate * 2,
        2,
        16,
        b'data',
        data_size,
    )
    os.makedirs(os.path.dirname(path) if os.path.dirname(path) else '.', exist_ok=True)
    with open(path, 'wb') as f:
        f.write(header + byte_data)


def generate_placeholder_loop(path: str, freq: float = 220.0, duration: float = 2.0) -> None:
    _write_wav(path, frequency=freq, duration=duration, amplitude=0.15)


def generate_placeholder_oneshot(path: str, freq: float = 440.0, duration: float = 0.4) -> None:
    _write_wav(path, frequency=freq, duration=duration, amplitude=0.3)


# ---------------------------------------------------------------------------
# Freesound API helpers
# ---------------------------------------------------------------------------

FREESOUND_BASE = "https://freesound.org/apiv2"


def freesound_search(query: str, api_key: str, max_results: int = 3,
                     duration_max: float = 3.0) -> list:
    params = urllib.parse.urlencode({
        'query': query,
        'filter': 'license:"Creative Commons 0"',
        'fields': 'id,name,duration,previews',
        'page_size': max_results,
        'sort': 'rating_desc',
    })
    url = f"{FREESOUND_BASE}/search/text/?{params}&token={api_key}"
    try:
        with urllib.request.urlopen(url, timeout=10) as resp:
            data = json.loads(resp.read())
            results = data.get('results', [])
            return [r for r in results if r.get('duration', 999) <= duration_max]
    except Exception as exc:
        print(f"  [freesound] search failed for '{query}': {exc}")
        return []


def freesound_download(sound_id: int, api_key: str, out_path: str) -> bool:
    url = f"{FREESOUND_BASE}/sounds/{sound_id}/?token={api_key}"
    try:
        with urllib.request.urlopen(url, timeout=10) as resp:
            data = json.loads(resp.read())
        preview_url = data.get('previews', {}).get('preview-hq-mp3') or \
                      data.get('previews', {}).get('preview-lq-mp3')
        if not preview_url:
            return False
        # Note: preview is MP3, not WAV. For production, use the download endpoint
        # which requires a Freesound account authentication. This downloads the preview
        # as a placeholder that you can replace with the lossless file after manual download.
        with urllib.request.urlopen(preview_url, timeout=20) as resp:
            mp3_path = out_path.replace('.wav', '_preview.mp3')
            with open(mp3_path, 'wb') as f:
                f.write(resp.read())
        print(f"  [freesound] downloaded preview: {os.path.basename(mp3_path)}")
        print(f"             Replace with lossless: freesound.org/s/{sound_id}/")
        return True
    except Exception as exc:
        print(f"  [freesound] download failed id={sound_id}: {exc}")
        return False


def fetch_freesound_or_placeholder(query: str, api_key: str | None, out_path: str,
                                   is_loop: bool = False, freq: float = 330.0) -> None:
    if os.path.exists(out_path):
        print(f"  [skip] {os.path.basename(out_path)} already exists")
        return

    if api_key:
        results = freesound_search(query, api_key, max_results=1,
                                   duration_max=8.0 if is_loop else 3.0)
        if results:
            sound_id = results[0]['id']
            if freesound_download(sound_id, api_key, out_path):
                # Still generate WAV placeholder alongside preview
                if is_loop:
                    generate_placeholder_loop(out_path, freq=freq)
                else:
                    generate_placeholder_oneshot(out_path, freq=freq)
                return

    # Fallback: placeholder
    if is_loop:
        generate_placeholder_loop(out_path, freq=freq)
    else:
        generate_placeholder_oneshot(out_path, freq=freq)
    print(f"  [placeholder] {os.path.basename(out_path)}"
          + (f" (search: {query})" if not api_key else ""))


# ---------------------------------------------------------------------------
# Pixabay Music helpers
# ---------------------------------------------------------------------------

PIXABAY_MUSIC_BASE = "https://pixabay.com/api/music/"


def pixabay_search_music(query: str, api_key: str) -> list:
    params = urllib.parse.urlencode({'key': api_key, 'q': query, 'per_page': 3})
    url = f"{PIXABAY_MUSIC_BASE}?{params}"
    try:
        with urllib.request.urlopen(url, timeout=10) as resp:
            data = json.loads(resp.read())
            return data.get('hits', [])
    except Exception as exc:
        print(f"  [pixabay] search failed for '{query}': {exc}")
        return []


def pixabay_download_music(hit: dict, out_path: str) -> bool:
    audio_url = hit.get('audio')
    if not audio_url:
        return False
    try:
        with urllib.request.urlopen(audio_url, timeout=30) as resp:
            mp3_path = out_path.replace('.wav', '_pixabay.mp3')
            with open(mp3_path, 'wb') as f:
                f.write(resp.read())
        print(f"  [pixabay] downloaded: {os.path.basename(mp3_path)}")
        print(f"           Convert to 48kHz WAV and import to UE5")
        return True
    except Exception as exc:
        print(f"  [pixabay] download failed: {exc}")
        return False


def fetch_music_or_placeholder(query: str, pixabay_key: str | None,
                                out_path: str, freq: float = 110.0) -> None:
    if os.path.exists(out_path):
        print(f"  [skip] {os.path.basename(out_path)} already exists")
        return

    if pixabay_key:
        results = pixabay_search_music(query, pixabay_key)
        if results:
            if pixabay_download_music(results[0], out_path):
                generate_placeholder_loop(out_path, freq=freq, duration=4.0)
                return

    generate_placeholder_loop(out_path, freq=freq, duration=4.0)
    print(f"  [placeholder] {os.path.basename(out_path)}"
          + (f" (search: {query})" if not pixabay_key else ""))


# ---------------------------------------------------------------------------
# Slot definitions
# ---------------------------------------------------------------------------

BASE = os.path.join(os.path.dirname(__file__), '..', 'Content', 'Audio')


def slot(subdir: str, filename: str) -> str:
    return os.path.join(BASE, subdir, filename)


FOOTSTEP_SLOTS = [
    (slot('Footsteps', 'SFX_Step_Concrete_01.wav'), 'footstep concrete hard', 440),
    (slot('Footsteps', 'SFX_Step_Concrete_02.wav'), 'footstep concrete hard', 460),
    (slot('Footsteps', 'SFX_Step_Concrete_03.wav'), 'footstep concrete impact', 420),
    (slot('Footsteps', 'SFX_Step_Gravel_01.wav'),   'footstep gravel crunch', 300),
    (slot('Footsteps', 'SFX_Step_Gravel_02.wav'),   'footstep gravel scatter', 280),
    (slot('Footsteps', 'SFX_Step_Gravel_03.wav'),   'footstep gravel walk',    310),
    (slot('Footsteps', 'SFX_Step_Metal_01.wav'),    'footstep metal grate',    520),
    (slot('Footsteps', 'SFX_Step_Metal_02.wav'),    'footstep metal plate',    540),
    (slot('Footsteps', 'SFX_Step_Metal_03.wav'),    'footstep metal clang',    500),
    (slot('Footsteps', 'SFX_Step_Wood_01.wav'),     'footstep wood floor',     380),
    (slot('Footsteps', 'SFX_Step_Wood_02.wav'),     'footstep wood plank',     360),
    (slot('Footsteps', 'SFX_Step_Wood_03.wav'),     'footstep wood creak',     340),
    (slot('Footsteps', 'SFX_Step_Grass_01.wav'),    'footstep grass',          220),
    (slot('Footsteps', 'SFX_Step_Grass_02.wav'),    'footstep grass rustle',   210),
    (slot('Footsteps', 'SFX_Step_Grass_03.wav'),    'footstep grass walk',     230),
    (slot('Footsteps', 'SFX_Step_Mud_01.wav'),      'footstep mud squelch',    180),
    (slot('Footsteps', 'SFX_Step_Mud_02.wav'),      'footstep mud wet',        170),
    (slot('Footsteps', 'SFX_Step_Mud_03.wav'),      'mud footstep impact',     190),
    (slot('Footsteps', 'SFX_Step_Water_01.wav'),    'footstep water puddle',   260),
    (slot('Footsteps', 'SFX_Step_Water_02.wav'),    'footstep splash water',   250),
    (slot('Footsteps', 'SFX_Step_Water_03.wav'),    'puddle water footstep',   270),
]

BREATHING_SLOTS = [
    (slot('Breathing', 'SFX_Breath_Idle.wav'),   'breathing relaxed quiet loop', 120, True),
    (slot('Breathing', 'SFX_Breath_Sprint.wav'), 'breathing heavy exertion',     200, True),
    (slot('Breathing', 'SFX_Breath_Hide.wav'),   'breathing controlled whisper', 110, True),
    (slot('Breathing', 'SFX_Breath_Panic.wav'),  'breathing panic fast',         160, True),
]

HEARTBEAT_SLOTS = [
    (slot('Heartbeat', 'SFX_Heartbeat_Slow.wav'),  'heartbeat slow calm',   80, True),
    (slot('Heartbeat', 'SFX_Heartbeat_Fast.wav'),  'heartbeat fast tense', 140, True),
    (slot('Heartbeat', 'SFX_Heartbeat_Panic.wav'), 'heartbeat rapid panic', 200, True),
]

CITY_SLOTS = [
    (slot('City', 'SFX_City_NightLoop.wav'),    'city night ambience urban',   100, True),
    (slot('City', 'SFX_City_RainLoop.wav'),     'rain city street night loop', 130, True),
    (slot('City', 'SFX_City_WindLoop.wav'),     'wind alley howl loop',        140, True),
    (slot('City', 'SFX_City_CarPass.wav'),      'car pass distant',            200, False),
    (slot('City', 'SFX_City_NeonBuzz.wav'),     'neon sign buzz electric',     250, False),
    (slot('City', 'SFX_City_PigeonFlap.wav'),   'pigeon bird flap',            300, False),
    (slot('City', 'SFX_City_DistantSiren.wav'), 'distant siren city',          180, False),
]

WITCH_SLOTS = [
    (slot('Witch', 'SFX_Witch_RevealSting.wav'),     'horror sting impact reveal',    880, False),
    (slot('Witch', 'SFX_Witch_Whisper_Loop.wav'),    'supernatural whisper loop',     110, True),
    (slot('Witch', 'SFX_Witch_Appear.wav'),          'ghost appear supernatural',     660, False),
    (slot('Witch', 'SFX_Witch_EchoAmbient.wav'),     'eerie echo ambience loop',      165, True),
    (slot('Witch', 'SFX_Witch_TransitionSting.wav'), 'horror transition one shot',    550, False),
    (slot('Witch', 'SFX_Witch_NearMiss.wav'),        'near miss danger whoosh',       330, False),
]

PLAYER_SLOTS = [
    (slot('Player', 'SFX_Player_Mantle.wav'),       'cloth rustle fabric jump',  220, False),
    (slot('Player', 'SFX_Player_WallRun.wav'),      'slide friction surface run', 180, True),
    (slot('Player', 'SFX_Player_Land_Light.wav'),   'landing light feet thump',  260, False),
    (slot('Player', 'SFX_Player_Land_Heavy.wav'),   'landing heavy impact body', 200, False),
    (slot('Player', 'SFX_Player_EnterHide.wav'),    'hide crouching slide',      240, False),
    (slot('Player', 'SFX_Player_ExitHide.wav'),     'crouch exit movement',      240, False),
    (slot('Player', 'SFX_Player_Peek.wav'),         'peek lean movement soft',   300, False),
    (slot('Player', 'SFX_Player_Crouch.wav'),       'crouch squat fabric',       280, False),
]

UI_SLOTS = [
    (slot('UI', 'SFX_UI_Click.wav'),              'button click soft UI',     880, False),
    (slot('UI', 'SFX_UI_Hover.wav'),              'button hover tone soft',   660, False),
    (slot('UI', 'SFX_UI_MenuOpen.wav'),           'menu open whoosh',         440, False),
    (slot('UI', 'SFX_UI_MenuClose.wav'),          'menu close whoosh',        440, False),
    (slot('UI', 'SFX_UI_ClueCollect.wav'),        'notification tone collect', 550, False),
    (slot('UI', 'SFX_UI_ClueReveal.wav'),         'reveal chime soft',        660, False),
    (slot('UI', 'SFX_UI_AccusationResult.wav'),   'confirmation tone result',  440, False),
]

CLUE_SLOTS = [
    (slot('Clues', 'SFX_Clue_Photo.wav'),   'camera shutter click photo',   880, False),
    (slot('Clues', 'SFX_Clue_Audio.wav'),   'radio static burst short',     330, False),
    (slot('Clues', 'SFX_Clue_Object.wav'),  'object pick up thud tactile',  220, False),
    (slot('Clues', 'SFX_Clue_Memory.wav'),  'memory swell echo soft',       165, False),
]

MUSIC_SLOTS = [
    (slot('Music', 'MUS_Ambient_City.wav'),       'dark ambient city night atmospheric', 110),
    (slot('Music', 'MUS_Tension_Build.wav'),      'tension strings suspense underscore', 130),
    (slot('Music', 'MUS_Chase_Full.wav'),         'chase action horror percussion',      150),
    (slot('Music', 'MUS_Reunion_Emotional.wav'),  'emotional piano reunion bittersweet',  90),
]


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def main() -> None:
    parser = argparse.ArgumentParser(description='Find Her — audio asset downloader')
    parser.add_argument('--freesound-key', default=None,
                        help='Freesound API key (freesound.org/apiv2/apply)')
    parser.add_argument('--pixabay-key', default=None,
                        help='Pixabay API key (pixabay.com/api/docs)')
    parser.add_argument('--placeholders-only', action='store_true',
                        help='Skip all API calls, only generate placeholder WAVs')
    args = parser.parse_args()

    fs_key = None if args.placeholders_only else args.freesound_key
    px_key = None if args.placeholders_only else args.pixabay_key

    if not fs_key and not px_key:
        print("No API keys provided — generating placeholder WAVs for all slots.")
        print("Run with --freesound-key or --pixabay-key to download real audio.")
        print()

    # --- Footsteps ---
    print("=== Footsteps (21 files) ===")
    for path, query, freq in FOOTSTEP_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=False, freq=freq)
    print()

    # --- Breathing ---
    print("=== Breathing (4 files) ===")
    for path, query, freq, is_loop in BREATHING_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- Heartbeat ---
    print("=== Heartbeat (3 files) ===")
    for path, query, freq, is_loop in HEARTBEAT_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- City Ambience ---
    print("=== City Ambience (7 files) ===")
    for path, query, freq, is_loop in CITY_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- Witch ---
    print("=== Witch / Supernatural (6 files) ===")
    for path, query, freq, is_loop in WITCH_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- Player Actions ---
    print("=== Player Actions (8 files) ===")
    for path, query, freq, is_loop in PLAYER_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- UI ---
    print("=== UI Sounds (7 files) ===")
    for path, query, freq, is_loop in UI_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- Clues ---
    print("=== Clue Sounds (4 files) ===")
    for path, query, freq, is_loop in CLUE_SLOTS:
        fetch_freesound_or_placeholder(query, fs_key, path, is_loop=is_loop, freq=freq)
    print()

    # --- Music ---
    print("=== Music Stems (4 files) ===")
    for path, query, freq in MUSIC_SLOTS:
        fetch_music_or_placeholder(query, px_key, path, freq=freq)
    print()

    # --- Voice placeholder notice ---
    voice_dir = os.path.join(BASE, 'Voice')
    os.makedirs(voice_dir, exist_ok=True)
    notice_path = os.path.join(voice_dir, 'README.txt')
    if not os.path.exists(notice_path):
        with open(notice_path, 'w') as f:
            f.write(
                "Voice lines are sourced from ElevenLabs or Fiverr.\n"
                "See Content/Audio/VOICE_LINES.md for:\n"
                "  - All 50 script lines with asset names\n"
                "  - ElevenLabs recording specs (Stability, Similarity Boost)\n"
                "  - SoundCue setup for witch pitch shift and 48ms echo\n"
                "  - Fiverr/Voices.com director's brief\n\n"
                "Expected files: DIA_Girl_Prox_01..10, DIA_Girl_Danger_01..08,\n"
                "                DIA_Girl_Hide_01..07, DIA_Girl_Recog_01..05,\n"
                "                DIA_Witch_Call_01..08, DIA_Witch_Search_01..07,\n"
                "                DIA_Witch_Chase_01..05\n"
            )
        print(f"[created] {notice_path}")

    print()
    print("Done.")
    print()
    print("Next steps:")
    print("  1. Import Content/Audio/**/*.wav into UE5 via drag-drop to Content Browser")
    print("  2. Create Sound Cues for footstep variation (per SFX_LIBRARY.md)")
    print("  3. Create MetaSound asset per METASOUNDS_DESIGN.md")
    print("  4. Create Sound Attenuation assets per SPATIAL_AUDIO_SETUP.md")
    print("  5. Source real audio via Freesound/Pixabay/Sonniss and replace placeholders")
    print("  6. Record voice lines per VOICE_LINES.md and place in Content/Audio/Voice/")


if __name__ == '__main__':
    main()
