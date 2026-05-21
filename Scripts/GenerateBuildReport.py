"""
GenerateBuildReport.py — Post-build asset size and content audit report.

Usage:
    python Scripts/GenerateBuildReport.py --platform win64
    python Scripts/GenerateBuildReport.py --platform all --output Packaged/report.html

Reads the Packaged/<Platform>/ directory and produces a size breakdown by
content category (Maps, Audio, Cinematics, Textures, etc.) and a pass/fail
checklist for shipping readiness.
"""

import argparse
import json
import os
import sys
from pathlib import Path
from datetime import datetime

PROJECT_ROOT = Path(__file__).parent.parent.resolve()
PACKAGED_ROOT = PROJECT_ROOT / "Packaged"

PLATFORM_DIRS = {
    "win64": PACKAGED_ROOT / "Windows",
    "ps5":   PACKAGED_ROOT / "PS5",
    "xsx":   PACKAGED_ROOT / "XSX",
}

# ---------------------------------------------------------------------------
# Size limits (MB) — warn if exceeded
# ---------------------------------------------------------------------------

SIZE_BUDGETS_MB = {
    "Audio":        2_048,
    "Cinematics":   1_024,
    "Maps":         4_096,
    "Textures":     8_192,
    "Meshes":       2_048,
    "Localization":   256,
    "Blueprints":     512,
    "Other":        1_024,
    "TOTAL":       16_000,  # 16 GB install target
}

CATEGORY_PATTERNS = {
    "Audio":        [".ogg", ".wav", ".opus", ".ubulk"],
    "Cinematics":   [".usequence", ".uasset"],   # rough heuristic
    "Maps":         [".umap"],
    "Textures":     [".uasset"],
    "Meshes":       [".uasset"],
    "Localization": [".locres", ".locmeta"],
}


def size_mb(path: Path) -> float:
    total = 0
    if path.is_file():
        return path.stat().st_size / (1024 * 1024)
    for f in path.rglob("*"):
        if f.is_file():
            total += f.stat().st_size
    return total / (1024 * 1024)


def categorize_files(pkg_dir: Path) -> dict:
    cats = {k: 0.0 for k in SIZE_BUDGETS_MB}
    cats["Other"] = 0.0

    for f in pkg_dir.rglob("*"):
        if not f.is_file():
            continue
        mb = f.stat().st_size / (1024 * 1024)
        ext = f.suffix.lower()
        parts = [p.lower() for p in f.parts]

        if any("audio" in p or "sounds" in p or "music" in p for p in parts):
            cats["Audio"] += mb
        elif any("cinematics" in p or "sequences" in p for p in parts):
            cats["Cinematics"] += mb
        elif ext == ".umap":
            cats["Maps"] += mb
        elif any("localization" in p for p in parts) or ext in [".locres", ".locmeta"]:
            cats["Localization"] += mb
        elif any("textures" in p for p in parts) or ext in [".ubulk"]:
            cats["Textures"] += mb
        elif any("meshes" in p or "staticmesh" in p or "skeletalmesh" in p for p in parts):
            cats["Meshes"] += mb
        elif any("blueprints" in p for p in parts):
            cats["Blueprints"] += mb
        else:
            cats["Other"] += mb

    cats["TOTAL"] = sum(v for k, v in cats.items() if k != "TOTAL")
    return cats


def checklist_pass(pkg_dir: Path) -> list[dict]:
    checks = []

    def check(name, passed, detail=""):
        checks.append({"name": name, "passed": passed, "detail": detail})

    # Exe or equivalent exists
    exe = list(pkg_dir.rglob("FindHer*.exe")) + list(pkg_dir.rglob("FindHer*.app")) + list(pkg_dir.rglob("*.pkg"))
    check("Executable present", bool(exe), str(exe[0].name) if exe else "Not found")

    # locres for all 7 cultures
    loc_dir = pkg_dir
    cultures_found = set()
    for f in pkg_dir.rglob("*.locres"):
        parts = f.parts
        for c in ["en", "es", "ja", "fr", "de", "ko", "pt-BR"]:
            if c in parts:
                cultures_found.add(c)
    all_cultures = {"en", "es", "ja", "fr", "de", "ko", "pt-BR"}
    check("All 7 locres files present", cultures_found >= all_cultures,
          f"Found: {sorted(cultures_found)}, Missing: {sorted(all_cultures - cultures_found)}")

    # Pak files present (packaged game)
    paks = list(pkg_dir.rglob("*.pak"))
    check("Pak files present", bool(paks), f"{len(paks)} pak file(s)")

    # Crash reporter
    cr = list(pkg_dir.rglob("CrashReportClient*"))
    check("Crash reporter included", bool(cr))

    # No debug symbols in shipping (warn only)
    pdb = list(pkg_dir.rglob("*.pdb"))
    check("No PDB files in shipping build", not bool(pdb),
          f"{len(pdb)} PDB(s) found — consider stripping" if pdb else "Clean")

    # Size within budget
    total_mb = size_mb(pkg_dir)
    budget = SIZE_BUDGETS_MB["TOTAL"]
    check("Total size within 16 GB budget", total_mb <= budget,
          f"{total_mb:.0f} MB / {budget} MB")

    return checks


def print_report(platform: str, pkg_dir: Path, cats: dict, checks: list[dict]) -> None:
    print(f"\n{'=' * 60}")
    print(f"BUILD REPORT — {platform.upper()}")
    print(f"Directory: {pkg_dir}")
    print(f"Generated: {datetime.now().strftime('%Y-%m-%d %H:%M')}")
    print(f"{'=' * 60}")

    print("\nSIZE BREAKDOWN")
    print(f"  {'Category':<20} {'Size (MB)':>10}  {'Budget':>10}  Status")
    print(f"  {'-' * 55}")
    for cat, budget in SIZE_BUDGETS_MB.items():
        mb = cats.get(cat, 0.0)
        status = "OK" if mb <= budget else "OVER"
        bar = "!!" if status == "OVER" else "  "
        print(f"  {bar}{cat:<18} {mb:>10.0f}  {budget:>10}  {status}")

    print("\nSHIPPING CHECKLIST")
    all_pass = True
    for c in checks:
        icon = "PASS" if c["passed"] else "FAIL"
        detail = f"  ({c['detail']})" if c["detail"] else ""
        print(f"  [{icon}] {c['name']}{detail}")
        if not c["passed"]:
            all_pass = False

    print(f"\n{'READY TO SHIP' if all_pass else 'NOT READY — fix FAIL items above'}")


def save_json_report(results: list[dict], output_path: Path) -> None:
    output_path.parent.mkdir(parents=True, exist_ok=True)
    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2)
    print(f"\nJSON report saved to {output_path}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate post-build report.")
    parser.add_argument("--platform", choices=list(PLATFORM_DIRS.keys()) + ["all"],
                        default="win64")
    parser.add_argument("--output", metavar="PATH", help="Save JSON report to file")
    args = parser.parse_args()

    platforms = list(PLATFORM_DIRS.keys()) if args.platform == "all" else [args.platform]
    all_results = []

    for plat in platforms:
        pkg_dir = PLATFORM_DIRS[plat]
        if not pkg_dir.exists():
            print(f"WARNING: {pkg_dir} not found — skipping {plat}")
            continue
        cats = categorize_files(pkg_dir)
        checks = checklist_pass(pkg_dir)
        print_report(plat, pkg_dir, cats, checks)
        all_results.append({
            "platform": plat,
            "timestamp": datetime.now().isoformat(),
            "sizes_mb": cats,
            "checks": checks,
        })

    if args.output:
        save_json_report(all_results, Path(args.output))


if __name__ == "__main__":
    main()
