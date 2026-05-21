"""
SetupLocalization.py — Initialize localization targets and run gather/compile pipeline.

Usage:
    python Scripts/SetupLocalization.py --gather         # Extract strings from source
    python Scripts/SetupLocalization.py --export         # Export PO files for translators
    python Scripts/SetupLocalization.py --import         # Import translated PO files
    python Scripts/SetupLocalization.py --compile        # Compile to binary locres
    python Scripts/SetupLocalization.py --all            # Full pipeline (gather → compile)
    python Scripts/SetupLocalization.py --word-count     # Print string/word count per culture

Supported cultures: en, es, ja, fr, de, ko, pt-BR
PO files go to: Content/Localization/FindHer/<culture>/FindHer.po
"""

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

PROJECT_NAME = "FindHer"
UPROJECT_NAME = "FindHer.uproject"
CULTURES = ["en", "es", "ja", "fr", "de", "ko", "pt-BR"]
SOURCE_CULTURE = "en"

UE5_ROOTS = [
    os.environ.get("UE5_ROOT", ""),
    os.environ.get("UNREAL_ENGINE_5_ROOT", ""),
    r"C:\Program Files\Epic Games\UE_5.4",
]

LOC_CONFIG = "Config/Localization/FindHer.ini"


def find_ue5_root() -> Path:
    for root in UE5_ROOTS:
        if root and Path(root).exists():
            uat = Path(root) / "Engine" / "Build" / "BatchFiles" / "RunUAT.bat"
            if uat.exists():
                return Path(root)
    print("ERROR: UE5 not found. Set UE5_ROOT.")
    sys.exit(1)


def find_project_root() -> Path:
    here = Path(__file__).parent.resolve()
    uproject = here.parent / UPROJECT_NAME
    if not uproject.exists():
        print(f"ERROR: {UPROJECT_NAME} not found at {here.parent}")
        sys.exit(1)
    return here.parent


def run_commandlet(ue5_root: Path, uproject: Path, commandlet: str, extra_args: list[str] = None) -> int:
    editor_cmd = ue5_root / "Engine" / "Binaries" / "Win64" / "UnrealEditor-Cmd.exe"
    if not editor_cmd.exists():
        editor_cmd = ue5_root / "Engine" / "Binaries" / "Win64" / "UE4Editor-Cmd.exe"
    cmd = [
        str(editor_cmd),
        str(uproject),
        f"-run={commandlet}",
        "-unattended",
        "-utf8output",
        "-log",
    ]
    if extra_args:
        cmd.extend(extra_args)
    print(f"\n[CMD] {commandlet}")
    result = subprocess.run(cmd)
    return result.returncode


def run_gather(ue5_root: Path, uproject: Path, project_root: Path) -> None:
    print("\n--- Gathering text from source and assets ---")
    config_path = project_root / LOC_CONFIG
    rc = run_commandlet(
        ue5_root, uproject,
        "GatherText",
        [f"-config={config_path}", f"-TargetName={PROJECT_NAME}"]
    )
    if rc != 0:
        print(f"WARNING: GatherText returned {rc}")


def run_export(ue5_root: Path, uproject: Path, project_root: Path) -> None:
    print("\n--- Exporting PO files for translation ---")
    loc_dir = project_root / "Content" / "Localization" / PROJECT_NAME
    for culture in CULTURES:
        culture_dir = loc_dir / culture
        culture_dir.mkdir(parents=True, exist_ok=True)

    rc = run_commandlet(
        ue5_root, uproject,
        "GatherText",
        [
            f"-config={project_root / LOC_CONFIG}",
            f"-TargetName={PROJECT_NAME}",
            "-ExportStep=5",  # Step 5 = ExportDialogueScript in our config
        ]
    )
    if rc != 0:
        print(f"WARNING: Export returned {rc}")
    else:
        print(f"\nPO files written to Content/Localization/{PROJECT_NAME}/*/")
        print("Send these to translators. Expected path per culture:")
        for c in CULTURES:
            print(f"  Content/Localization/{PROJECT_NAME}/{c}/{PROJECT_NAME}.po")


def run_import(ue5_root: Path, uproject: Path, project_root: Path) -> None:
    print("\n--- Importing translated PO files ---")
    loc_dir = project_root / "Content" / "Localization" / PROJECT_NAME
    missing = []
    for culture in CULTURES:
        if culture == SOURCE_CULTURE:
            continue
        po = loc_dir / culture / f"{PROJECT_NAME}.po"
        if not po.exists():
            missing.append(str(po))

    if missing:
        print("WARNING: Missing PO files (skipped):")
        for m in missing:
            print(f"  {m}")

    rc = run_commandlet(
        ue5_root, uproject,
        "GatherText",
        [
            f"-config={project_root / LOC_CONFIG}",
            f"-TargetName={PROJECT_NAME}",
            "-ImportStep=6",
        ]
    )
    if rc != 0:
        print(f"WARNING: Import returned {rc}")


def run_compile(ue5_root: Path, uproject: Path, project_root: Path) -> None:
    print("\n--- Compiling text to binary locres ---")
    rc = run_commandlet(
        ue5_root, uproject,
        "GatherText",
        [
            f"-config={project_root / LOC_CONFIG}",
            f"-TargetName={PROJECT_NAME}",
            "-CompileStep=7",
        ]
    )
    if rc != 0:
        print(f"WARNING: Compile returned {rc}")
    else:
        print("locres files written — ready for packaging.")


def print_word_count(project_root: Path) -> None:
    print("\n--- Localization string/word count ---")
    loc_dir = project_root / "Content" / "Localization" / PROJECT_NAME
    for culture in CULTURES:
        po_file = loc_dir / culture / f"{PROJECT_NAME}.po"
        if not po_file.exists():
            print(f"  {culture:8s}  (no PO file)")
            continue
        text = po_file.read_text(encoding="utf-8", errors="ignore")
        msgid_count = len(re.findall(r'^msgid\s+"(?!").+', text, re.MULTILINE))
        msgstr_filled = len(re.findall(r'^msgstr\s+"(?!").+', text, re.MULTILINE))
        words = len(re.findall(r'\w+', text))
        pct = 100 * msgstr_filled / msgid_count if msgid_count else 0
        print(f"  {culture:8s}  strings={msgid_count:4d}  translated={msgstr_filled:4d} ({pct:5.1f}%)  ~words={words:6d}")


def ensure_loc_dirs(project_root: Path) -> None:
    for culture in CULTURES:
        d = project_root / "Content" / "Localization" / PROJECT_NAME / culture
        d.mkdir(parents=True, exist_ok=True)
    print(f"Localization directories created under Content/Localization/{PROJECT_NAME}/")


def main() -> None:
    parser = argparse.ArgumentParser(description="Find Her localization pipeline.")
    parser.add_argument("--gather", action="store_true", help="Extract strings")
    parser.add_argument("--export", action="store_true", help="Export PO files")
    parser.add_argument("--import", dest="do_import", action="store_true", help="Import PO files")
    parser.add_argument("--compile", action="store_true", help="Compile to locres")
    parser.add_argument("--all", action="store_true", help="Full pipeline")
    parser.add_argument("--word-count", action="store_true", help="Print word count")
    parser.add_argument("--init", action="store_true", help="Create empty loc directories")
    args = parser.parse_args()

    project_root = find_project_root()
    uproject = project_root / UPROJECT_NAME

    if args.init:
        ensure_loc_dirs(project_root)
        return

    if args.word_count:
        print_word_count(project_root)
        return

    ue5_root = find_ue5_root()

    if args.all or args.gather:
        run_gather(ue5_root, uproject, project_root)
    if args.all or args.export:
        run_export(ue5_root, uproject, project_root)
    if args.do_import:
        run_import(ue5_root, uproject, project_root)
    if args.all or args.compile:
        run_compile(ue5_root, uproject, project_root)

    if not any([args.gather, args.export, args.do_import, args.compile, args.all, args.word_count, args.init]):
        parser.print_help()


if __name__ == "__main__":
    main()
