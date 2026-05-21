"""
PackageGame.py — Cross-platform packaging script using Unreal Automation Tool (UAT).

Usage:
    python Scripts/PackageGame.py --platform win64
    python Scripts/PackageGame.py --platform ps5
    python Scripts/PackageGame.py --platform xsx
    python Scripts/PackageGame.py --platform all
    python Scripts/PackageGame.py --platform win64 --config shipping
    python Scripts/PackageGame.py --platform win64 --cook-only

Requirements:
    - UE5.4 installed (set UE5_ROOT or UNREAL_ENGINE_5_ROOT env var, or edit UE5_ROOTS below)
    - For PS5: PS5 SDK + platform toolchain installed, PS5_SDK_ROOT env var set
    - For XSX: GDK + GDKSDK_ROOT env var set
    - Python 3.9+
"""

import argparse
import os
import subprocess
import sys
import json
import time
from pathlib import Path
from datetime import datetime

# ---------------------------------------------------------------------------
# Config
# ---------------------------------------------------------------------------

PROJECT_NAME = "FindHer"
UPROJECT_NAME = "FindHer.uproject"

# Search order for UE5 install root
UE5_ROOTS = [
    os.environ.get("UE5_ROOT", ""),
    os.environ.get("UNREAL_ENGINE_5_ROOT", ""),
    r"C:\Program Files\Epic Games\UE_5.4",
    r"C:\Program Files\Epic Games\UE_5.3",
]

PLATFORMS = {
    "win64": {
        "uat_platform": "Win64",
        "target_platform": "Win64",
        "archive_dir": "Packaged/Windows",
        "cook_flavor": None,
        "needs_sdk": None,
    },
    "ps5": {
        "uat_platform": "PS5",
        "target_platform": "PS5",
        "archive_dir": "Packaged/PS5",
        "cook_flavor": None,
        "needs_sdk": "PS5_SDK_ROOT",
    },
    "xsx": {
        "uat_platform": "XboxOneGDK",  # UE5 uses GDK target for XSX
        "target_platform": "XSX",
        "archive_dir": "Packaged/XSX",
        "cook_flavor": None,
        "needs_sdk": "GDKSDK_ROOT",
    },
}

# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------

def find_ue5_root() -> Path:
    for root in UE5_ROOTS:
        if root and Path(root).exists():
            uat = Path(root) / "Engine" / "Build" / "BatchFiles" / "RunUAT.bat"
            if uat.exists():
                return Path(root)
    print("ERROR: UE5 installation not found. Set UE5_ROOT environment variable.")
    print("  Example: set UE5_ROOT=C:\\Program Files\\Epic Games\\UE_5.4")
    sys.exit(1)


def find_uproject(script_dir: Path) -> Path:
    project_root = script_dir.parent
    uproject = project_root / UPROJECT_NAME
    if not uproject.exists():
        print(f"ERROR: {UPROJECT_NAME} not found at {project_root}")
        sys.exit(1)
    return uproject


def check_sdk(platform_info: dict) -> None:
    sdk_var = platform_info.get("needs_sdk")
    if sdk_var and not os.environ.get(sdk_var):
        print(f"WARNING: {sdk_var} environment variable not set.")
        print(f"  Platform SDK may not be found. Continuing anyway...")


def run_uat(ue5_root: Path, args: list[str], dry_run: bool = False) -> int:
    uat = ue5_root / "Engine" / "Build" / "BatchFiles" / "RunUAT.bat"
    cmd = [str(uat)] + args
    print("\n[UAT] " + " ".join(cmd))
    if dry_run:
        print("[DRY RUN] Skipping execution.")
        return 0
    result = subprocess.run(cmd, shell=False)
    return result.returncode


def package_platform(
    platform_key: str,
    uproject: Path,
    ue5_root: Path,
    config: str,
    cook_only: bool,
    dry_run: bool,
) -> dict:
    info = PLATFORMS[platform_key]
    check_sdk(info)

    project_root = uproject.parent
    archive_dir = project_root / info["archive_dir"]
    archive_dir.mkdir(parents=True, exist_ok=True)

    start = time.time()

    if cook_only:
        uat_args = [
            "BuildCookRun",
            f"-project={uproject}",
            f"-targetplatform={info['uat_platform']}",
            f"-clientconfig={config.capitalize()}",
            "-cook",
            "-skipcookonthefly",
            "-unattended",
            "-utf8output",
        ]
    else:
        uat_args = [
            "BuildCookRun",
            f"-project={uproject}",
            f"-targetplatform={info['uat_platform']}",
            f"-clientconfig={config.capitalize()}",
            "-build",
            "-cook",
            "-stage",
            "-pak",
            "-package",
            "-archive",
            f"-archivedirectory={archive_dir}",
            "-compressed",
            "-unattended",
            "-utf8output",
            "-nodebuginfo",
        ]
        if config == "shipping":
            uat_args.append("-distribution")

    rc = run_uat(ue5_root, uat_args, dry_run=dry_run)
    elapsed = time.time() - start

    return {
        "platform": platform_key,
        "config": config,
        "return_code": rc,
        "elapsed_seconds": round(elapsed, 1),
        "archive_dir": str(archive_dir),
        "cook_only": cook_only,
        "timestamp": datetime.now().isoformat(),
    }


# ---------------------------------------------------------------------------
# Report
# ---------------------------------------------------------------------------

def write_report(results: list[dict], project_root: Path) -> None:
    report_path = project_root / "Packaged" / "build_results.json"
    report_path.parent.mkdir(parents=True, exist_ok=True)
    with open(report_path, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2)
    print(f"\nBuild report written to: {report_path}")

    print("\n" + "=" * 60)
    print("BUILD SUMMARY")
    print("=" * 60)
    for r in results:
        status = "OK" if r["return_code"] == 0 else f"FAILED (rc={r['return_code']})"
        mins = r["elapsed_seconds"] / 60
        print(f"  {r['platform']:8s} [{r['config']:8s}]  {status}  ({mins:.1f} min)")
    print("=" * 60)


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------

def main() -> None:
    parser = argparse.ArgumentParser(description="Package Find Her for target platforms.")
    parser.add_argument("--platform", choices=list(PLATFORMS.keys()) + ["all"],
                        default="win64", help="Target platform (default: win64)")
    parser.add_argument("--config", choices=["development", "shipping", "debug"],
                        default="shipping", help="Build configuration (default: shipping)")
    parser.add_argument("--cook-only", action="store_true",
                        help="Cook content only — do not build or stage")
    parser.add_argument("--dry-run", action="store_true",
                        help="Print UAT commands but do not execute")
    args = parser.parse_args()

    script_dir = Path(__file__).parent.resolve()
    uproject = find_uproject(script_dir)
    ue5_root = find_ue5_root()

    print(f"Project : {uproject}")
    print(f"UE5 root: {ue5_root}")
    print(f"Config  : {args.config}")

    platforms_to_build = list(PLATFORMS.keys()) if args.platform == "all" else [args.platform]
    results = []

    for plat in platforms_to_build:
        print(f"\n{'=' * 60}")
        print(f"Packaging: {plat.upper()}")
        print(f"{'=' * 60}")
        result = package_platform(
            plat, uproject, ue5_root,
            args.config, args.cook_only, args.dry_run
        )
        results.append(result)
        if result["return_code"] != 0 and not args.dry_run:
            print(f"\nPackaging FAILED for {plat} (rc={result['return_code']})")

    write_report(results, uproject.parent)

    failed = [r for r in results if r["return_code"] != 0]
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
