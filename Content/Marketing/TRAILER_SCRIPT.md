# Trailer Script — Find Her (90 seconds)

Edit in DaVinci Resolve. Target: Steam store page + YouTube. No voiceover — music and titles only.

---

## Tone Reference

- *In the Mood for Love* — longing, memory, restraint
- *Blade Runner 2049* — pacing, atmospheric silence, sudden dread
- *A Ghost Story* — stillness before movement
- Opening 15 seconds: no music, only ambient city sound.

---

## Music

**Track 1 (0:00–0:25):** `Music/MS_Ambient_stem.wav` — piano loop, slow, minor key  
**Track 2 (0:25–0:55):** Add tension stem (`Music/MS_Tension_stem.wav`) — strings enter under ambient  
**Track 3 (0:55–1:20):** Full chase music (`Music/MS_Chase_stem.wav`) — full ensemble, driving  
**Track 4 (1:20–1:30):** Silence → single piano note → reunion stem swell (cut to black)

If licensed music needed: search Epidemic Sound "melancholic chase thriller" or Musicbed "tension romantic".

---

## Shot List

### BLOCK 1 — MEMORY (0:00–0:22)

**Shot 01 [0:00–0:04]** — Black screen. City rain sound. Fade in slowly.  
*No music.*

**Shot 02 [0:04–0:10]** — Extreme close-up: two hands intertwined. Shallow DOF. Warm, faded grade.  
*Piano begins — single notes.*  
Cut: slow dissolve.

**Shot 03 [0:10–0:15]** — Real girl's face, laughing, blurred background of a café. Shot through a window, rain on glass. Nostalgic grade.  
*Piano continues.*  
Cut: slow dissolve.

**Shot 04 [0:15–0:18]** — The same café from outside, at night. Empty. Her silhouette is gone.  
*Music drops. Rain only.*  
Cut: hard cut to black.

---

**TITLE CARD [0:18–0:22]** — *"She disappeared."*  
Font: Cormorant Garamond, 42pt, white on black. Fade in over 0.5s. Hold 2s. Fade out.

---

### BLOCK 2 — THE SEARCH (0:22–0:55)

**Shot 05 [0:22–0:27]** — Wide: player enters Night Market at dusk. Thousands of lanterns. Dozens of women in the crowd.  
*Tension stem enters quietly.*

**Shot 06 [0:27–0:31]** — Quick cut series (2–3 frames each): player approaches woman → she turns, wrong face → player pulls back. Three times. Fast.  
*Strings accelerate.*

**Shot 07 [0:31–0:36]** — Level 2 crowd blend: player dissolves into market crowd, detection HUD indicator drops. Witch walks past without noticing.  
*Full tension mix.*

**Shot 08 [0:36–0:40]** — Rainy rooftop. Lightning flash. For one frame: ghost afterimage of witch revealed in the lightning burst. Player flinches back.  
*Thunder crack on audio.*

**Shot 09 [0:40–0:44]** — Abandoned subway. Darkness. A single flashlight beam sweeps left. Far end of tunnel: a figure. Standing still.  
*Silence under rain.*

**Shot 10 [0:44–0:49]** — Fog District ground level. Fog rolls thick across the frame. Three silhouettes emerge from it. Identical. Player stops. Which one?  
*Low drone begins.*

---

**TITLE CARD [0:49–0:55]** — *"Not all of them are her."*  
Same font, white on black. Slow fade in/out.

---

### BLOCK 3 — THE THREAT (0:55–1:17)

**Shot 11 [0:55–1:00]** — Close on a woman's face. She smiles at the player. Everything looks right. Camera holds on her eyes.  
*Chase music enters — full.*

**Shot 12 [1:00–1:04]** — Her face begins to crack. Black smoke seeps from the hairline. The smile doesn't change.  
*Music cuts to a single sustained chord.*

**Shot 13 [1:04–1:08]** — Wide: five witches running in formation across fog-covered street toward camera. Player is small in the foreground.  
*Music resumes — driving.*

**Shot 14 [1:08–1:12]** — Rapid cut sequence: phone clue journal → locket glowing → accusation widget hovering over a woman → player's hand shaking on the confirm button.  
*Music peaks.*

**Shot 15 [1:12–1:17]** — Slow motion: player reaches toward the real girl's hand. Fingers almost touching. The fog surges between them.  
*Music drops to silence.*

---

### BLOCK 4 — RESOLUTION (1:17–1:30)

**Shot 16 [1:17–1:22]** — Reunion cutscene excerpt: she recognizes him. The fog parts slightly. One step toward him. Camera pulls back slowly. Warm grade washes in.  
*Single piano note. Then reunion stem begins, soft.*

**Shot 17 [1:22–1:26]** — Cut to: the Night Market from above. Empty now. One lantern sways.  
*Music sustains.*

---

**TITLE CARD [1:26–1:30]** — Black screen.  
*"FIND HER"*  
Cormorant Garamond, 72pt. Fades in over 1s. Music swells into silence. Hold 2s.

*Logo and platform icons fade in beneath title (Steam, PS5, Xbox).*  
*Release window: "2026"*

---

## DaVinci Resolve Assembly Notes

1. Create timeline: 1920×1080, 24fps, color space: Rec.709
2. Import all game capture clips — record at 4K, downscale in Resolve
3. Use Resolve Color page for grade matching: LUT starting point = `LUT_Nostalgic_Rec709.cube` (create manually from PP preset values)
4. Audio mix: ambient city bed at -18 dB, music at -12 dB, thunder/sfx at -6 dB (peak). Final loudness target: -14 LUFS for YouTube, -23 LUFS for broadcast
5. Export: H.264 4K for YouTube, H.264 1080p for Steam store page embed
6. Add subtitles in SRT format for YouTube accessibility

---

## Capture Settings (in-game)

- Resolution: 3840×2160
- `r.MotionBlurQuality=4` — cinematic motion blur
- `r.DepthOfFieldQuality=4` — full DOF
- `t.MaxFPS=24` — 24fps for cinematic feel
- `r.ScreenPercentage=100` — no upscaling for capture
- Disable HUD: `showflag.HUD=0`
- Disable game UI: `showflag.WidgetComponents=0`
- Start recording: `stat unit` off, then `HighResShot 3840x2160`
- Or use Movie Render Queue in UE5 editor for highest quality (anti-aliased, multi-sample)
