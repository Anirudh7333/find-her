# Reference Image Library — How to Populate

## Quick Start (Automated)

Run the download script from the `Scripts/` folder:

```powershell
cd ..\Scripts
.\DownloadReferences.ps1 -UnsplashKey "YOUR_UNSPLASH_KEY" -PexelsKey "YOUR_PEXELS_KEY"
```

Get free API keys:
- **Unsplash**: https://unsplash.com/developers  (50 req/hr free)
- **Pexels**: https://www.pexels.com/api/         (200 req/hr free)

---

## Manual Sources (Save into _DOWNLOADS\ then sort)

| Site | Search | Folder |
|------|--------|--------|
| ArtStation | `neo-noir city concept art` | 04_Concept_Art_NeoNoir |
| ArtStation | `MetaHuman character realistic` | 02_Character_Women |
| Pinterest  | `cyberpunk realism` board | 04_Concept_Art_NeoNoir |
| Pinterest  | `Mirror's Edge environment` board | 01_City_Environment |
| Pexels     | `crowded market night` | 01_City_Environment |

---

## Folder Structure

```
References/
├── 01_City_Environment/     ← Tokyo streets, alleys, rooftops, neon
├── 02_Character_Women/      ← Face studies, full-body, expressions
├── 03_Character_Player/     ← Athletic male, running poses, parkour
├── 04_Concept_Art_NeoNoir/  ← Neo-noir mood, ArtStation, Pinterest
├── 05_Lighting_Mood/        ← Wet pavement reflections, fog, neon glow
└── _DOWNLOADS/              ← Unsorted manual downloads, sort before use
```

## Art Direction Notes

- **Color palette**: Deep navy blues, amber neon, magenta, teal reflections on wet asphalt
- **Time of day**: Late night / golden-hour rain
- **Atmosphere**: Dense fog, lens flares, volumetric light shafts
- **Architecture**: Mix of modern glass towers + narrow traditional alleyways (think: Shinjuku or Shibuya blended with Seoul)
- **The women**: Identical faces — uncanny valley intentional, slight visual glitch/distortion for witch reveals
- **Player**: Contemporary athletic streetwear, slightly disheveled (he's running for his life)
