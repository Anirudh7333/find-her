"""
CaptureScreenshots.py — Automated high-res screenshot capture for marketing.

Connects to a running UE5 editor or game instance via the Remote Control HTTP API
(plugin: Remote Control API, must be enabled in Plugins).

Usage:
    # Launch UE5 with: -RemoteControlHttpServerPort=30010
    python Scripts/CaptureScreenshots.py --all
    python Scripts/CaptureScreenshots.py --slot opening_wide
    python Scripts/CaptureScreenshots.py --list

Output: Content/Marketing/Screenshots/<slot_name>.png
Resolution: 3840x2160 (4K) — downsample to 2560x1440 for Steam.

Each "slot" is a named camera position + post-process config that maps to one of the
20 required Steam/EGS screenshots (see SCREENSHOT_GUIDE.md).
"""

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

try:
    import urllib.request as urlrequest
    import urllib.error as urlerror
except ImportError:
    pass

# ---------------------------------------------------------------------------
# Remote Control config
# ---------------------------------------------------------------------------

RC_HOST = "http://127.0.0.1"
RC_PORT = int(os.environ.get("UE5_RC_PORT", "30010"))
RC_BASE = f"{RC_HOST}:{RC_PORT}/remote/object"

SCREENSHOT_DIR = Path(__file__).parent.parent / "Content" / "Marketing" / "Screenshots"

# ---------------------------------------------------------------------------
# Screenshot slot definitions
# See SCREENSHOT_GUIDE.md for composition notes on each slot.
# ---------------------------------------------------------------------------

SLOTS = {
    # --- Key art shots (first 5 are Steam capsule candidates) ---
    "opening_wide": {
        "desc": "Wide shot — alley at night, real girl silhouette against bokeh lanterns",
        "camera_tag": "SS_Camera_OpeningWide",
        "pp_grade": "Nostalgic",
        "resolution": (3840, 2160),
    },
    "crowd_blend_night_market": {
        "desc": "Player blending into Night Market crowd, orange lantern glow",
        "camera_tag": "SS_Camera_NightMarket",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "lightning_reveal": {
        "desc": "Lightning strike on Rainy Rooftops — witch ghost afterimage",
        "camera_tag": "SS_Camera_LightningReveal",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "subway_darkness": {
        "desc": "Abandoned Subway — single flashlight beam, figure in distance",
        "camera_tag": "SS_Camera_SubwayDark",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "fog_district_queen": {
        "desc": "Fog District — Witch Queen silhouette in supernatural mist",
        "camera_tag": "SS_Camera_FogQueen",
        "pp_grade": "Horror",
        "resolution": (3840, 2160),
    },
    # --- Gameplay shots ---
    "hud_accusation": {
        "desc": "Accusation widget open — player hesitating at correct girl",
        "camera_tag": "SS_Camera_AccusationMoment",
        "pp_grade": "None",
        "resolution": (2560, 1440),
    },
    "clue_close_up": {
        "desc": "Close-up on clue item — locket glowing in player hand",
        "camera_tag": "SS_Camera_ClueCloseup",
        "pp_grade": "Nostalgic",
        "resolution": (2560, 1440),
    },
    "witch_tell_earring": {
        "desc": "Witch close-up showing earring tell — side-lit face",
        "camera_tag": "SS_Camera_WitchEarring",
        "pp_grade": "None",
        "resolution": (2560, 1440),
    },
    "phone_map_open": {
        "desc": "Phone HUD open showing clue journal and district map",
        "camera_tag": "SS_Camera_PhoneUI",
        "pp_grade": "None",
        "resolution": (2560, 1440),
    },
    "rooftop_chase_over_city": {
        "desc": "Chase sequence — rain, rooftop edge, city lights below",
        "camera_tag": "SS_Camera_RooftopChase",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    # --- Cinematic shots ---
    "flashback_memory": {
        "desc": "Flashback — boy and girl at café, dream grade, soft focus",
        "camera_tag": "SS_Camera_Flashback",
        "pp_grade": "Dream",
        "resolution": (3840, 2160),
    },
    "reunion_embrace": {
        "desc": "Good ending — embrace in clearing fog, warm grade",
        "camera_tag": "SS_Camera_Reunion",
        "pp_grade": "Reunion",
        "resolution": (3840, 2160),
    },
    "wrong_girl_reveal": {
        "desc": "Wrong-girl cutscene — crack spreading across witch face",
        "camera_tag": "SS_Camera_WrongGirl",
        "pp_grade": "Horror",
        "resolution": (3840, 2160),
    },
    "opening_title_card": {
        "desc": "Title card — FIND HER over dark alley, Cormorant Garamond",
        "camera_tag": "SS_Camera_TitleCard",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    # --- World / atmosphere shots ---
    "night_market_establishing": {
        "desc": "Night Market wide — lanterns, stalls, crowds at dusk",
        "camera_tag": "SS_Camera_NightMarketWide",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "rainy_rooftops_wide": {
        "desc": "Rainy Rooftops — rain sheets, water reflections, neon blur",
        "camera_tag": "SS_Camera_RooftopWide",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "subway_moonlight_shaft": {
        "desc": "Subway moonlight shaft through grate — bioluminescent moss",
        "camera_tag": "SS_Camera_SubwayMoonlight",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "fog_district_street": {
        "desc": "Fog District street level — ash trees, thick ground fog",
        "camera_tag": "SS_Camera_FogStreet",
        "pp_grade": "None",
        "resolution": (3840, 2160),
    },
    "bittersweet_ending": {
        "desc": "Bittersweet ending — she looks back once, warm bokeh",
        "camera_tag": "SS_Camera_Bittersweet",
        "pp_grade": "Nostalgic",
        "resolution": (3840, 2160),
    },
    "dark_ending_empty": {
        "desc": "Dark ending TooManyMistakes — Zone F empty, witches behind player",
        "camera_tag": "SS_Camera_DarkEnding",
        "pp_grade": "Horror",
        "resolution": (3840, 2160),
    },
}

# ---------------------------------------------------------------------------
# Remote Control helpers
# ---------------------------------------------------------------------------

def rc_request(endpoint: str, body: dict) -> dict:
    url = f"{RC_BASE}/{endpoint}"
    data = json.dumps(body).encode("utf-8")
    req = urlrequest.Request(url, data=data, headers={"Content-Type": "application/json"})
    try:
        with urlrequest.urlopen(req, timeout=10) as resp:
            return json.loads(resp.read().decode("utf-8"))
    except urlerror.URLError as e:
        print(f"  Remote Control error: {e}")
        return {}


def move_camera_to_tag(tag: str) -> bool:
    """Tell UE5 to move the screenshot camera to a tagged CameraActor."""
    result = rc_request("call", {
        "objectPath": "/Game/FindHer/Blueprints/BP_ScreenshotManager",
        "functionName": "MoveToCamera",
        "parameters": {"CameraTag": tag},
        "generateTransaction": False,
    })
    return bool(result)


def apply_pp_grade(grade: str) -> None:
    rc_request("call", {
        "objectPath": "/Game/FindHer/Blueprints/BP_ScreenshotManager",
        "functionName": "ApplyGrade",
        "parameters": {"Grade": grade},
        "generateTransaction": False,
    })


def capture_screenshot(slot_name: str, width: int, height: int, output_path: Path) -> bool:
    result = rc_request("call", {
        "objectPath": "/Game/FindHer/Blueprints/BP_ScreenshotManager",
        "functionName": "CaptureHighRes",
        "parameters": {
            "Width": width,
            "Height": height,
            "OutputPath": str(output_path),
        },
        "generateTransaction": False,
    })
    return bool(result)


def capture_slot_fallback(slot_name: str, width: int, height: int, output_path: Path) -> None:
    """Fallback: emit a console command via subprocess when RC not available."""
    print(f"  [Fallback] Use UE console: HighResShot {width}x{height}")
    print(f"  Camera tag: move editor camera to actor tagged '{slot_name}'")
    print(f"  Output path (manual): {output_path}")


# ---------------------------------------------------------------------------
# Main capture logic
# ---------------------------------------------------------------------------

def check_rc_available() -> bool:
    try:
        req = urlrequest.Request(f"{RC_HOST}:{RC_PORT}/remote/info")
        with urlrequest.urlopen(req, timeout=3):
            return True
    except Exception:
        return False


def capture_slot(slot_name: str, slot: dict, output_dir: Path, use_rc: bool) -> bool:
    width, height = slot["resolution"]
    output_path = output_dir / f"{slot_name}.png"
    print(f"\n[{slot_name}] {slot['desc']}")
    print(f"  Resolution: {width}x{height}  Grade: {slot['pp_grade']}")

    if not use_rc:
        capture_slot_fallback(slot_name, width, height, output_path)
        return True

    if not move_camera_to_tag(slot["camera_tag"]):
        print(f"  WARNING: Camera tag '{slot['camera_tag']}' not found.")
    apply_pp_grade(slot["pp_grade"])
    time.sleep(0.5)  # Let PP transition settle
    ok = capture_screenshot(slot_name, width, height, output_path)
    if ok:
        print(f"  Saved: {output_path}")
    else:
        print(f"  WARNING: Capture may have failed — check UE5 Saved/Screenshots/")
    return ok


def main() -> None:
    parser = argparse.ArgumentParser(description="Capture marketing screenshots.")
    parser.add_argument("--all", action="store_true", help="Capture all 20 slots")
    parser.add_argument("--slot", metavar="NAME", help="Capture a specific slot")
    parser.add_argument("--list", action="store_true", help="List all slots")
    parser.add_argument("--no-rc", action="store_true",
                        help="Skip Remote Control — print manual instructions")
    args = parser.parse_args()

    if args.list:
        print(f"{'SLOT':<35} {'RESOLUTION':<14} DESCRIPTION")
        print("-" * 80)
        for name, slot in SLOTS.items():
            w, h = slot["resolution"]
            print(f"  {name:<33} {w}x{h:<9} {slot['desc']}")
        return

    SCREENSHOT_DIR.mkdir(parents=True, exist_ok=True)

    use_rc = not args.no_rc and check_rc_available()
    if not use_rc:
        print("Remote Control API not available — printing manual instructions.")
        print("Launch the game with: -RemoteControlHttpServerPort=30010\n")

    if args.all:
        for name, slot in SLOTS.items():
            capture_slot(name, slot, SCREENSHOT_DIR, use_rc)
    elif args.slot:
        if args.slot not in SLOTS:
            print(f"Unknown slot '{args.slot}'. Run --list to see available slots.")
            sys.exit(1)
        capture_slot(args.slot, SLOTS[args.slot], SCREENSHOT_DIR, use_rc)
    else:
        parser.print_help()

    print(f"\nScreenshots directory: {SCREENSHOT_DIR}")


if __name__ == "__main__":
    main()
