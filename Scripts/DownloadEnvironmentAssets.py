"""
Find Her — Environment Asset Downloader
Downloads HDRIs from PolyHaven, PBR materials from AmbientCG,
and searches Sketchfab for free city props.
"""

import sys, requests, json, os, time, urllib.parse
from pathlib import Path

# Fix Windows console encoding
if sys.stdout.encoding != 'utf-8':
    import io
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

BASE    = Path(__file__).parent.parent
ASSETS  = BASE / "Assets" / "Downloaded"
HEADERS = {"User-Agent": "Mozilla/5.0 (FindHer-GameDev/1.0)"}

# ============================================================
# POLYHAVEN — Free HDRIs
# ============================================================

def download_polyhaven_hdris():
    print("\n=== PolyHaven HDRIs ===")
    out = ASSETS / "PolyHaven" / "HDRIs"
    out.mkdir(parents=True, exist_ok=True)

    # Query urban/night HDRIs
    queries = [
        ("urban", "Urban city HDRIs"),
        ("night", "Night sky HDRIs"),
        ("street", "Street level HDRIs"),
    ]

    downloaded = []
    for category, label in queries:
        print(f"  Searching: {label}")
        try:
            r = requests.get(
                "https://api.polyhaven.com/assets",
                params={"type": "hdris", "categories": category},
                headers=HEADERS, timeout=15
            )
            assets = r.json()
        except Exception as e:
            print(f"  API error: {e}")
            continue

        for asset_id, meta in list(assets.items())[:4]:  # 4 per category
            dest = out / f"{asset_id}_2k.hdr"
            if dest.exists():
                downloaded.append((asset_id, meta.get("name", asset_id), str(dest)))
                continue

            # Get download URL
            try:
                files_r = requests.get(
                    f"https://api.polyhaven.com/files/{asset_id}",
                    headers=HEADERS, timeout=15
                )
                files = files_r.json()
                # PolyHaven files API: {"hdri":{"hdr":{"2k":{"url":"..."}}}}
                hdri_node = files.get("hdri", {})
                hdr_url = (hdri_node.get("hdr", {}).get("2k", {}).get("url") or
                           hdri_node.get("exr", {}).get("2k", {}).get("url") or
                           hdri_node.get("hdr", {}).get("1k", {}).get("url") or
                           hdri_node.get("exr", {}).get("1k", {}).get("url"))
                if not hdr_url:
                    print(f"    No 2k URL for {asset_id}")
                    continue

                img_r = requests.get(hdr_url, headers=HEADERS, timeout=60, stream=True)
                if img_r.status_code == 200:
                    dest.write_bytes(img_r.content)
                    downloaded.append((asset_id, meta.get("name", asset_id), str(dest)))
                    print(f"    {asset_id}: {meta.get('name','?')} [{len(img_r.content)//1024}KB]")
                else:
                    print(f"    HTTP {img_r.status_code}: {asset_id}")
                time.sleep(0.5)
            except Exception as e:
                print(f"    Error {asset_id}: {e}")

    # Write index
    idx = out / "HDRI_INDEX.md"
    lines = ["# PolyHaven HDRI Downloads\n\n",
             "| ID | Name | File | License |\n",
             "|----|------|------|---------|\n"]
    for aid, name, path in downloaded:
        fname = Path(path).name
        lines.append(f"| {aid} | {name} | {fname} | CC0 |\n")
    lines.append(f"\nTotal: {len(downloaded)} HDRIs\n\n")
    lines.append("## Import into UE5\n")
    lines.append("1. Content Browser ->Import ->select .hdr or .exr files\n")
    lines.append("2. In import dialog: Texture type = HDR\n")
    lines.append("3. Create a new BP_Sky_Sphere or use SkyAtmosphere + HDRIBackdrop\n")
    lines.append("4. Assign HDRI to HDRIBackdrop ->CubemapTexture slot\n")
    idx.write_text("".join(lines), encoding="utf-8")

    print(f"  Downloaded {len(downloaded)} HDRIs ->{out}")
    return downloaded

# ============================================================
# AMBIENTCG — Free PBR Materials
# ============================================================

AMBIENTCG_SEARCHES = [
    ("Asphalt",   "road surface"),
    ("Concrete",  "building walls and sidewalks"),
    ("Brick",     "building facades"),
    ("Pavement",  "sidewalk tiles"),
    ("Metal",     "railings, fire escapes"),
    ("Gravel",    "alley surfaces"),
    ("Wood",      "door and window frames"),
    ("Tiles",     "shop floors"),
]

def download_ambientcg_materials():
    print("\n=== AmbientCG PBR Materials ===")
    out = ASSETS / "AmbientCG" / "Materials"
    out.mkdir(parents=True, exist_ok=True)

    all_results = []
    for query, purpose in AMBIENTCG_SEARCHES:
        try:
            r = requests.get(
                "https://ambientcg.com/api/v2/full_json",
                params={
                    "include": "displayData,downloadData",
                    "type":    "Material",
                    "q":       query,
                    "limit":   4,
                    "sort":    "Popular",
                },
                headers=HEADERS, timeout=15
            )
            data = r.json().get("foundAssets", [])
            for asset in data:
                all_results.append({
                    "id":      asset.get("assetId",""),
                    "name":    asset.get("displayData",{}).get("name",""),
                    "query":   query,
                    "purpose": purpose,
                })
            print(f"  {query}: {len(data)} results")
            time.sleep(0.3)
        except Exception as e:
            print(f"  Error searching {query}: {e}")

    # Write download guide (AmbientCG requires browser for actual download)
    guide = out / "AMBIENTCG_DOWNLOAD_GUIDE.md"
    lines = ["# AmbientCG PBR Materials — Download Guide\n\n",
             "All materials are CC0. Download the 2K or 4K ZIP from ambientcg.com.\n",
             "Each ZIP contains: BaseColor, Roughness, Metallic, Normal, AO maps.\n\n",
             "## Import into UE5\n",
             "```\n",
             "1. Extract ZIP to Assets/Downloaded/AmbientCG/Materials/{MaterialName}/\n",
             "2. In UE5: Content Browser ->Import ->select all texture files\n",
             "3. Right-click ->Create Material ->assign texture maps\n",
             "4. Or use Quixel Bridge (supports AmbientCG via plugin)\n",
             "```\n\n",
             "## Materials to Download\n\n",
             "| Search | Asset Name | ID | Purpose | URL |\n",
             "|--------|-----------|-----|---------|-----|\n"]

    for asset in all_results:
        url = f"https://ambientcg.com/view?id={asset['id']}"
        lines.append(f"| {asset['query']} | {asset['name']} | {asset['id']} "
                     f"| {asset['purpose']} | {url} |\n")

    lines.append(f"\nTotal: {len(all_results)} materials identified\n")
    guide.write_text("".join(lines), encoding="utf-8")

    print(f"  Found {len(all_results)} materials ->guide saved to {guide}")
    return all_results

# ============================================================
# SKETCHFAB — Free City Props
# ============================================================

SKETCHFAB_CITY_SEARCHES = [
    ("city building modular", "buildings"),
    ("street lamp post",      "lighting"),
    ("trash can dumpster",    "street props"),
    ("neon sign",             "signage"),
    ("fire hydrant",          "street props"),
    ("parking meter",         "street props"),
    ("bus stop bench",        "street furniture"),
    ("city fire escape",      "architecture detail"),
    ("manhole cover",         "ground detail"),
    ("vending machine",       "street props"),
]

def search_sketchfab_city_props():
    print("\n=== Sketchfab City Props ===")
    out = ASSETS / "Sketchfab" / "CityProps"
    out.mkdir(parents=True, exist_ok=True)

    all_results = []
    for query, category in SKETCHFAB_CITY_SEARCHES:
        try:
            r = requests.get(
                "https://api.sketchfab.com/v3/search",
                params={
                    "q":            query,
                    "downloadable": "true",
                    "type":         "models",
                    "count":        5,
                    "sort_by":      "-likeCount",
                },
                headers=HEADERS, timeout=15
            )
            for model in r.json().get("results", []):
                uid  = model.get("uid","")
                name = model.get("name","Unknown")
                auth = model.get("user",{}).get("displayName","?")
                lic  = model.get("license",{}).get("label","?")
                likes= model.get("likeCount",0)
                all_results.append({
                    "category": category,
                    "query":    query,
                    "uid":      uid,
                    "name":     name,
                    "author":   auth,
                    "license":  lic,
                    "likes":    likes,
                    "view_url": f"https://sketchfab.com/3d-models/{uid}",
                    "dl_url":   f"https://sketchfab.com/3d-models/{uid}/download",
                })
            print(f"  {query}: {r.json().get('results').__len__()} models")
            time.sleep(0.2)
        except Exception as e:
            print(f"  Error: {query}: {e}")

    # Write markdown
    guide = out / "CITY_PROPS_LINKS.md"
    lines = ["# Sketchfab City Props — Free Downloads\n\n",
             "All models are free and downloadable. Download FBX, import into UE5.\n\n"]

    by_cat = {}
    for r in all_results:
        by_cat.setdefault(r["category"], []).append(r)

    for cat, models in by_cat.items():
        lines.append(f"\n## {cat.upper()}\n\n")
        for m in models:
            lines.append(f"- **{m['name']}** by {m['author']} | {m['likes']} likes | {m['license']}\n")
            lines.append(f"  - View: {m['view_url']}\n")
            lines.append(f"  - Download: {m['dl_url']}\n")

    guide.write_text("".join(lines), encoding="utf-8")
    print(f"  Found {len(all_results)} city props ->{guide}")
    return all_results

# ============================================================
# KENNEY.NL — Free Game Assets (for blockout)
# ============================================================

def generate_kenney_guide():
    print("\n=== Kenney.nl Asset Guide ===")
    out = ASSETS / "Kenney"
    out.mkdir(parents=True, exist_ok=True)
    guide = out / "KENNEY_CITY_ASSETS.md"
    content = """# Kenney.nl — Free City Assets for Blockout

All Kenney assets are CC0. Use for initial level blockout before
replacing with Megascans production assets.

## Priority Downloads

| Pack | URL | Use For |
|------|-----|---------|
| City Kit (Roads) | https://kenney.nl/assets/city-kit-roads | Street layout |
| City Kit (Commercial) | https://kenney.nl/assets/city-kit-commercial | Shop buildings |
| City Kit (Suburban) | https://kenney.nl/assets/city-kit-suburban | Residential |
| Furniture Kit | https://kenney.nl/assets/furniture-kit | Interior props |
| Street Environment | https://kenney.nl/assets/modular-buildings | Modular buildings |
| Nature Kit | https://kenney.nl/assets/nature-kit | Park area |

## Import Steps
```
1. Download ZIP from kenney.nl (all free, no account needed)
2. Extract to Assets/Downloaded/Kenney/
3. UE5: Content Browser ->Import ->select FBX files
   - Import as Static Mesh
   - No skeleton needed
   - Auto-generate collision ON
4. Use for blockout only — replace with Megascans in production pass
```

## Blockout Strategy
Use Kenney assets to place every building footprint and road.
Once layout is approved, swap each Kenney mesh 1:1 with the
corresponding Megascans high-quality asset.
"""
    guide.write_text(content, encoding="utf-8")
    print(f"  Kenney guide saved ->{guide}")

# ============================================================
# MAIN
# ============================================================

if __name__ == "__main__":
    print("=" * 60)
    print("  Find Her — Environment Asset Downloader")
    print("=" * 60)

    hdris    = download_polyhaven_hdris()
    mats     = download_ambientcg_materials()
    props    = search_sketchfab_city_props()
    generate_kenney_guide()

    print("\n" + "=" * 60)
    print(f"  HDRIs downloaded:     {len(hdris)}")
    print(f"  PBR materials found:  {len(mats)}")
    print(f"  City props found:     {len(props)}")
    print(f"  Output: {ASSETS}")
    print("=" * 60)
