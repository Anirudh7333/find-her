# Clue Photo Sources

## Manual Download Instructions

All photos are free from Unsplash (Unsplash License — commercial use OK, no attribution required).

| Clue ID | Search Query | Use | Download |
|---------|-------------|-----|----------|
| CLUE_01_portrait | woman portrait necklace jewelry close-up | Clue 1 (Silver Pendant) — Pin in Zone B apartment window | [Unsplash](https://unsplash.com/s/photos/woman%20portrait%20necklace%20jewelry%20close-up) |
| CLUE_02_apartment | woman city window night portrait cinematic | Clue 2 background — audio log found with this photo | [Unsplash](https://unsplash.com/s/photos/woman%20city%20window%20night%20portrait%20cinematic) |
| CLUE_04_cheek | woman portrait close-up cheek skin natural | Clue 4 (Mole) — memory flashback reference image | [Unsplash](https://unsplash.com/s/photos/woman%20portrait%20close-up%20cheek%20skin%20natural) |
| CLUE_05_skin | woman portrait warm golden skin tone bokeh | Clue 5 (Warmer Skin Tone) — pinned photo Zone D | [Unsplash](https://unsplash.com/s/photos/woman%20portrait%20warm%20golden%20skin%20tone%20bokeh) |
| MISC_crowd | crowd people street night city blur | Texture for dropped photo prop in Zone C | [Unsplash](https://unsplash.com/s/photos/crowd%20people%20street%20night%20city%20blur) |

## Processing
After downloading, rename files to match the Clue ID above.
Run this script with PIL installed to auto-process: `pip install Pillow`
Processed images will be 512x512 JPEG with photo-paper aesthetic.

## Import into UE5
Content Browser -> Import -> select JPEG -> Texture Type: 2D Texture
Assign to UClueDataAsset -> JournalImage field
