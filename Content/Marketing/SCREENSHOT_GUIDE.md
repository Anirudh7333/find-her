# Screenshot Guide — Find Her

20 required screenshots for Steam / Epic Games Store / press kit.
Steam requires a minimum of 5 at launch — capture all 20 for full coverage.

---

## Technical Setup

Before capturing:

```
; In UE5 console (~ key in Play mode):
showflag.HUD 0
showflag.WidgetComponents 0
r.MotionBlurQuality 4
r.DepthOfFieldQuality 4
r.ScreenPercentage 100
t.MaxFPS 0
```

Resolution: Capture at 3840×2160. Downscale to 2560×1440 for Steam (max upload size 20 MB).

Use **Movie Render Queue** (UE5 Editor → Window → Cinematics → Movie Render Queue) for maximum quality:
- Anti-aliasing: Temporal + Spatial samples 8×8
- Output: PNG, 3840×2160
- Color output: sRGB

For in-gameplay shots: use `HighResShot 3840x2160` in console.

Automated capture: `python Scripts/CaptureScreenshots.py --all` (requires Remote Control API).

---

## The 20 Shots

### GROUP A — Key Art (Shots 1–5)
*These are Steam's featured screenshots. They must sell the game in a thumbnail.*

**Shot 1 — `opening_wide`**  
Scene: Night Market alley, dusk. Player in mid-ground. Real girl silhouette far end, surrounded by warm bokeh lanterns.  
Grade: Nostalgic (warm, faded).  
Camera: Wide angle (24mm sensor equiv), f/2.8, slight tilt down.  
Notes: This is the strongest compositional shot. It should appear first.

**Shot 2 — `fog_district_queen`**  
Scene: Fog District. Witch Queen silhouette in supernatural mist — center frame, not facing camera. Player visible as tiny figure in foreground.  
Grade: Horror (cold, desaturated, heavy vignette).  
Notes: Conveys scale and dread. Second featured slot.

**Shot 3 — `lightning_reveal`**  
Scene: Rainy Rooftops. Lightning flash frame — witch ghost afterimage visible mid-air, rain streaks, wet surfaces reflecting the burst.  
Grade: None (let lightning light naturally).  
Notes: This must be a frame with ghost visible. Time the capture to the lightning peak.

**Shot 4 — `reunion_embrace`**  
Scene: Good ending — fog parting, warm afternoon light washing in, figures in loose embrace. Camera pulled far back.  
Grade: Reunion (warm gain, soft bloom).  
Notes: Contrast to Shot 2. Shows the emotional range of the game.

**Shot 5 — `flashback_memory`**  
Scene: Flashback 2 (café date). Real girl across a small table, blurred warm background, shallow DOF, dreamy double-exposure overlay.  
Grade: Dream (desaturated, heavy bloom, chromatic aberration).  
Notes: This screenshot should look different from the others — it signals there's a past worth finding.

---

### GROUP B — Gameplay (Shots 6–12)

**Shot 6 — `crowd_blend_night_market`**  
Scene: Player mid-crowd blend. NPC crowd dense around player. Witch walking past in background, unaware.  
Notes: Show the mechanic clearly — player half-faded into crowd.

**Shot 7 — `hud_accusation`**  
Scene: Accusation widget visible, player facing real girl (correct one). HUD radial at edge.  
Notes: Show what the UI looks like at its most critical moment. Must be a moment of tension — player visibly hesitating.

**Shot 8 — `witch_tell_earring`**  
Scene: Close-up on a witch's ear — the mismatched earring tell clearly visible. Shallow DOF, side-lit by lantern.  
Notes: This teaches the player what the game is about without text. Use the earring tell (Tell 1).

**Shot 9 — `clue_close_up`**  
Scene: The locket clue — close-up in player's hand (first person perspective), glowing faintly, engraved initials visible.  
Grade: Nostalgic.  
Notes: Props should feel precious. Use the locket (Clue 3), it photographs best.

**Shot 10 — `phone_map_open`**  
Scene: Phone HUD extended — clue journal on left, district map on right. Two clues filled, three empty.  
Notes: Show the UI clearly but in context — catch a moment where the player is mid-run.

**Shot 11 — `rooftop_chase_over_city`**  
Scene: Chase — player at edge of rooftop, city lights far below in rain, neon reflections. Witch arm visible in frame left.  
Notes: Maximum tension + maximum beauty. Rain particles dense.

**Shot 12 — `subway_darkness`**  
Scene: Abandoned Subway tunnel. Single flashlight cone — a figure stands at the far end. Not clearly visible. Player is small.  
Notes: Extremely dark — trust the contrast. This is an atmosphere shot, not a clarity shot.

---

### GROUP C — World / Environment (Shots 13–18)

**Shot 13 — `night_market_establishing`**  
Scene: Night Market wide establishing shot — market at full life, all stalls lit, crowd dense. Shot from slightly above eye level.  
Notes: This is the "wow, this is a real place" shot. Make sure Nanite geometry looks its best.

**Shot 14 — `rainy_rooftops_wide`**  
Scene: Rainy Rooftops overhead view — looking down from highest platform, rain, neon, water pooling on metal grating below.  
Notes: Vertical composition. Try 2:1 aspect ratio crop for Steam.

**Shot 15 — `subway_moonlight_shaft`**  
Scene: Abandoned Subway — moonlight shaft through collapsed ceiling grate. Bioluminescent moss on tracks. Misty volumetric light.  
Notes: This is the most artistically distinctive shot in the game. Take extra time here.

**Shot 16 — `fog_district_street`**  
Scene: Fog District street — ash trees on both sides, ground-level fog, faint outlines of figures ahead.  
Notes: Shot from low angle looking up the street — oppressive, closing in.

**Shot 17 — `bittersweet_ending`**  
Scene: Bittersweet ending — real girl mid-stride, looking back once over her shoulder. Player behind her. Warm, distant bokeh.  
Grade: Nostalgic.  
Notes: One of the most emotionally specific shots. She's leaving. Get it right.

**Shot 18 — `opening_title_card`**  
Scene: The title card — "FIND HER" in Cormorant Garamond, white on very dark alley. Rain streaks visible in title glow.  
Notes: This is the last screenshot in the gallery. It's the one they see after everything else. End on the title.

---

### GROUP D — Additional / Bonus (Shots 19–20)

**Shot 19 — `dark_ending_empty`**  
Scene: Dark ending (TooManyMistakes) — Zone F completely empty. Player in center. Witches arranged behind him in the distance — he doesn't see them. Dead-on camera facing player.  
Grade: Horror.  
Notes: Deeply unsettling composition. Witches must be clearly visible behind player but player's eyes are forward.

**Shot 20 — `wrong_girl_reveal`**  
Scene: Wrong-girl cutscene — crack spreading across the witch's face, black smoke beginning to seep. Her expression still smiling.  
Grade: Horror.  
Notes: This is the game-over moment. It should be equal parts horrifying and beautiful.

---

## Post-Processing in Resolve

After capture, do light touch in DaVinci Resolve:
- Slight S-curve on each group for contrast
- Group A: add very slight warm grade (+2 temp)
- Group B: no additional grade — keep UI readable
- Group C: environment shots — bring up shadows slightly to show detail
- Export: PNG-24, no compression, 2560×1440 final

Steam max file size per screenshot: 20 MB. 2560×1440 PNG typically 3–8 MB — all clear.
