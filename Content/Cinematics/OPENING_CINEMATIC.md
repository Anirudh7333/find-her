# Find Her — Opening Cinematic
## SEQ_Opening | 90 Seconds | ECinematicType::Opening

**Post-process grade:** Nostalgic (warm 35mm, lifted shadows, heavy grain)
**Music:** MUS_Reunion_Emotional.wav fades in at 0:05, transitions to MUS_Ambient_City at 0:52

Film references:
- "In the Mood for Love" (Wong Kar-wai) — slow motion, saturated negative space, bodies that suggest not show
- "Drive" (Nicolas Winding Refn) — sparse silence, single actions carrying enormous weight
- "Blade Runner 2049" (Denis Villeneuve) — vast environments that dwarf the personal

---

## Shot List

### BLOCK 1 — THE MEMORY (0:00 – 0:32)

```
SHOT 01  |  0:00 – 0:08  |  8 seconds
Camera:    EXTREME CLOSE-UP. Her hand in his. Fingers interlaced.
           Camera is level with the hands, slightly out of focus on the city background.
           Handheld — breathing movement, barely perceptible.
Action:    Her thumb moves slightly. That's it. The whole world is in that movement.
Audio:     Silence. Wind barely audible. Then piano note — single, held.
Grade:     Full Nostalgic. Heavy grain. Almost too much.

Sequencer:
  - CineCamera_01: FOV 35mm, F-stop 1.4, Focus Actor: Hands
  - Post-Process track: Grade = Nostalgic, BlendWeight keyframe 0.0→1.0 over first 4s
  - Audio track: SFX_City_WindLoop at 0.05 volume
  - Audio track: MUS_Reunion_Emotional at 0.0 → 0.4 over 0 to 0:08
```

```
SHOT 02  |  0:08 – 0:18  |  10 seconds
Camera:    MEDIUM SLOW-MOTION (50% speed). Waist-up. They're walking.
           City lights are bokeh blurs behind them — all orange and yellow.
           Camera tracks lateral, slightly ahead of them, like it's waiting.
Action:    She says something. He laughs. She looks up at him.
           Rack focus: pulls from her face to his, then back to her.
Audio:     Their voices are inaudible — only the music. This is memory, not documentary.
Grade:     Nostalgic. Slow motion adds natural film stutter effect.

Sequencer:
  - CineCamera_02: FOV 50mm, F-stop 2.0, slow motion 0.5x
  - Transform track: camera tracks right-to-left, smooth tangent
  - Focus Distance: animated keyframes for rack focus effect
  Note: In UE5, set Global Time Dilation = 0.5 in Sequencer event track, restore at shot end
```

```
SHOT 03  |  0:18 – 0:24  |  6 seconds — QUICK CUT MONTAGE (3 × 2s)

CUT A — DINER BOOTH
Camera:    CLOSE. Two coffee cups. His hands around one, hers around the other.
           Pull back slightly to show them laughing across the table.
Audio:     Beat of the music punctuates the cut.

CUT B — ROOFTOP
Camera:    WIDE. She's sitting on the edge of a rooftop, reading. City sprawls behind.
           He enters frame, sits beside her. She doesn't look up but leans into him.
Audio:     Second beat.

CUT C — DIM APARTMENT — NIGHT
Camera:    OVERHEAD, looking down. He's asleep. She's awake, watching him.
           She reaches out, touches his hair. Stops herself. Lets him sleep.
Audio:     Third beat. Music swells slightly.

Sequencer:
  - Camera Cuts track: 3 cameras, hard cuts (no transition)
  - Each camera is pre-placed in its scene location
  - All on 0.5x time dilation for slow-motion feel
```

```
SHOT 04  |  0:24 – 0:32  |  8 seconds
Camera:    WIDE. Night street. Beautiful city.
           Camera is still. Fixed tripod. Wide angle — 24mm.
Action:    They walk in frame, small against the architecture. 
           In the far background — a figure. Standing still. Not moving with the crowd.
Audio:     The music note that's been sustaining — it bends. Just slightly. Wrong.
Grade:     Nostalgic starts fading. Something shifts.

Sequencer:
  - CineCamera_04: Wide, static
  - Background witch character: AnimationTrack → idle
  - Post-Process track: begin blending slightly toward Horror (5% blend)
  - Audio: MUS_Reunion_Emotional begins subtle pitch bend in MetaSound
```

---

### BLOCK 2 — THE EVENT (0:32 – 1:05)

```
SHOT 05  |  0:32 – 0:42  |  10 seconds
Camera:    MEDIUM CLOSE. Her face.
Action:    She stops walking. Something caught her eye.
           Wind picks up. Her hair moves. She turns — slowly — to look behind her.
           Beat: she sees it. Her expression changes. Not fear yet. Confusion.
Audio:     Music stops. Just wind. Then — a sound under the wind. Breathing. Not theirs.
Grade:     Transition: Nostalgic → halfway between Nostalgic and Horror.

Sequencer:
  - CineCamera_05: FOV 85mm (compressed, intimate)
  - Character animation: idle → look_behind (drive with Matinee or animation montage)
  - Post-Process: ColorSaturation keyframe drop (desaturating)
  - Wind audio: SFX_City_WindLoop volume ramps from 0.05 → 0.4
```

```
SHOT 06  |  0:42 – 0:52  |  10 seconds
Camera:    OVER-THE-SHOULDER, his POV. He turns to see what she sees.
           The street behind them. Empty at first.
           Then — a woman appears. Same height. Same coat. Same hair.
           Then another, beside her. Then another.
           Not moving. Just watching.
Action:    The crowd of witches accumulates. Silent. Patient.
Audio:     Sub-bass hum builds. Not music — a frequency.
           SFX_Witch_EchoAmbient begins very low.
Grade:     Horror now. Cold, desaturated. Tight vignette.

Sequencer:
  - CineCamera_06: over-shoulder, slight dutch tilt (-3°)
  - Witch characters: spawn/appear sequentially, start idle
  - Post-Process: full Horror grade (blend weight 1.0)
  - Audio: SFX_Witch_EchoAmbient 0.0 → 0.3
```

```
SHOT 07  |  0:52 – 1:02  |  10 seconds — THE SEPARATION
Camera:    HANDHELD. Urgently close.
Action:    He grabs her hand. The women begin to move.
           She's pulled — not by force but by the crowd's momentum. Surrounded.
           His hand reaches. Her fingers slip.
           CUT TO: extreme close-up of their hands separating. Frame by frame.
           CUT TO: she's gone. The identical women stand where she was. All looking at him.
Audio:     SFX_Witch_RevealSting — but half-volume. Something worse is coming.
           He says her name. Silent. We see his mouth but hear nothing.
Grade:     Horror. Maximum grain. Chromatic aberration peaks.

Sequencer:
  - Handheld simulation: camera shake (small amplitude, medium frequency)
  - CineCamera: FOV switches 85mm → 35mm → extreme close (hand separation)
  - Camera shake class: CS_CinematicIntense
  - Character alpha: real girl fades, replaced by witch grouping
```

```
SHOT 08  |  1:02 – 1:05  |  3 seconds
Camera:    EXTREME CLOSE-UP. His face. One tear. Just one.
           He doesn't blink. He doesn't look away from where she was.
Audio:     Silence.
```

---

### BLOCK 3 — THE WAKE (1:05 – 1:30)

```
SHOT 09  |  1:05 – 1:20  |  15 seconds
Camera:    WIDE, looking down from above. He's alone in the alley.
           The witches are gone. The street is empty.
           Camera begins pulling back — slowly, crane move upward.
           He's very small against the city.
Action:    He stands. He looks at his hand — the one that held hers.
           He closes his fingers.
Audio:     City ambience returns. SFX_City_NightLoop at normal volume.
           Music: MUS_Ambient_City fades in — the game's main theme. Haunting.
Grade:     Transition back toward natural. Not Nostalgic anymore. Just cold real.
           The memory is over. This is now.

Sequencer:
  - CineCamera_09: crane arm up, 24mm wide, 30m above alley at peak
  - Character transform: player stands from ground
  - Post-Process: rapid transition to game default (Grade::None, 2.0s transition)
  - Audio: MUS_Ambient_City at 0.0 → 0.6 over 8 seconds
```

```
SHOT 10  |  1:20 – 1:30  |  10 seconds — TITLE CARD
Camera:    CLOSE-UP. His eyes. Determined now.
           Hold for 4 seconds.
           Cut to black.
           Title fades in over black: "FIND HER"
           Font: Cormorant Garamond, tracking +200, size 72, white.
           Hold 4 seconds. Fade out.
Audio:     Music continues. Subtle.

Sequencer:
  - Fade to black: Event track → call AFindHerHUD::FadeToBlack(1.0)
  - Title card: UMG widget triggered via Event Track → ShowTitleCard()
    or: use a Text track in Sequencer (available in UE5.3+)
  - OnSequenceFinished → UCinematicManager fires OnCinematicEnded
  - GameMode responds to OnCinematicEnded by calling AFindHerHUD::ShowGameHUD()
```

---

## Sequencer Track Structure (SEQ_Opening)

```
SEQ_Opening
├── Camera Cuts Track
│     Shot01_Hands       → CineCamera_01
│     Shot02_Walking     → CineCamera_02
│     Shot03A_Diner      → CineCamera_03A
│     Shot03B_Rooftop    → CineCamera_03B
│     Shot03C_Apartment  → CineCamera_03C
│     Shot04_Street      → CineCamera_04
│     Shot05_HerFace     → CineCamera_05
│     Shot06_Witches     → CineCamera_06
│     Shot07_Separation  → CineCamera_07
│     Shot08_Tear        → CineCamera_08
│     Shot09_Alone       → CineCamera_09
│     Shot10_Eyes        → CineCamera_10
│
├── Actor Tracks
│     BP_RealGirlCharacter      (placed in scene)
│     BP_PlayerCharacter        (possess during cinematic)
│     BP_WitchCharacter × 5    (appear in Shot06)
│
├── Post-Process Track (override via CinematicPostProcess component)
│     BlendWeight keyframes across shots
│
├── Audio Tracks
│     MUS_Reunion_Emotional    (0:00 – 0:52)
│     MUS_Ambient_City         (1:05 – end)
│     SFX_City_WindLoop        (constant, volume varies)
│     SFX_Witch_EchoAmbient    (0:42 – 1:02)
│     SFX_Witch_RevealSting    (at 0:56)
│
├── Event Track
│     0:00  → UCinematicManager::BeginCinematic
│     1:20  → AFindHerHUD::FadeToBlack(1.0)
│     1:22  → ShowTitleCard()
│     1:30  → UCinematicManager::EndCinematic
│
└── Fade Track
      0:00  Start dark
      0:01  Fade from black (StartFadeDuration)
      1:20  Fade to black
```

---

## Cinematography Reference Notes

**"In the Mood for Love" technique:**
- Let the actors breathe in frame. Don't rush to the next shot.
- Hold on an almost-empty frame longer than feels comfortable.
- Use slow motion not for action but for the weight of small gestures.
- Color: the richness of the Nostalgic grade here mirrors Doyle's deep saturation.

**"Drive" technique:**
- Use silence aggressively. The city sound comes and goes. Silence is dread.
- The hero barely speaks. His face in Shot 08 (one tear, doesn't blink) is pure Ryan Gosling.
- Single shots that do enormous work through composition alone.

**"Blade Runner 2049" technique:**
- Scale. Shot 09 with the crane move should make him look impossibly small.
- The camera is not sympathetic. It observes from distance.
- Sound design as equal partner: the sub-bass hum in Shot 06 is diegetic emotion.
