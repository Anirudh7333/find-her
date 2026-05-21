# Find Her — SFX Library

## Overview

All SFX organized by category with search terms for:
- **Sonniss GDC Bundle** (free annual release, 10GB+, search at sonniss.com/gameaudiogdc)
- **Freesound.org** (CC0 and CC-BY, API available)
- **Zapsplat.com** (free with account, attribution required on free tier)

UE5 asset prefix convention: `SFX_[Category]_[Name]`
Import all as: 48kHz, 24-bit, mono WAV (stereo for music/ambience only)

---

## Category 1 — Footsteps

*7 surface types × 3 variations = 21 files*
*See FootstepComponent.h for surface enum: Concrete, Gravel, Metal, Wood, Grass, Mud, Water*
*UE5 prefix: `SFX_Step_[Surface]_[01-03]`*

### Sonniss GDC Search Terms
```
"footstep concrete"      → find: [Year] Sonniss GDC → search field → concrete footstep
"footstep gravel"
"footstep metal grate"
"footstep wood plank"
"footstep grass"
"footstep mud squelch"
"footstep water splash puddle"
```

### Freesound.org Queries (CC0 filter)
```
q=footstep+concrete  &license=Creative Commons 0  → download 3 shortest clips
q=gravel+footstep
q=metal+footstep+grate
q=wood+footstep+floor
q=grass+footstep+walk
q=mud+footstep+squelch
q=puddle+footstep+water
```

### File Naming
```
SFX_Step_Concrete_01.wav  SFX_Step_Concrete_02.wav  SFX_Step_Concrete_03.wav
SFX_Step_Gravel_01.wav    SFX_Step_Gravel_02.wav    SFX_Step_Gravel_03.wav
SFX_Step_Metal_01.wav     SFX_Step_Metal_02.wav     SFX_Step_Metal_03.wav
SFX_Step_Wood_01.wav      SFX_Step_Wood_02.wav      SFX_Step_Wood_03.wav
SFX_Step_Grass_01.wav     SFX_Step_Grass_02.wav     SFX_Step_Grass_03.wav
SFX_Step_Mud_01.wav       SFX_Step_Mud_02.wav       SFX_Step_Mud_03.wav
SFX_Step_Water_01.wav     SFX_Step_Water_02.wav     SFX_Step_Water_03.wav
```

### UE5 Setup
- Create `Sound Cue` per surface: `SC_Step_Concrete`, etc.
- Inside cue: 3 × WavePlayer → Random node → Output
- Assign to `FootstepComponent::FootstepSounds[SurfaceType]` in BP

---

## Category 2 — Player Breathing

*Files: 4*
*UE5 prefix: `SFX_Breath_`*

| File                        | Use                              | Source                            |
|-----------------------------|----------------------------------|-----------------------------------|
| `SFX_Breath_Idle.wav`       | Calm loop — default state        | Freesound: "breathing relaxed"    |
| `SFX_Breath_Sprint.wav`     | Heavy breathing — sprinting      | Freesound: "breathing heavy exertion" |
| `SFX_Breath_Hide.wav`       | Controlled hold — hiding state   | Freesound: "breathing controlled quiet" |
| `SFX_Breath_Panic.wav`      | Fast, panicked — near witch      | Freesound: "breathing panic fast" |

### Sonniss Search
```
"breathing exertion" / "breath loop" / "heavy breathing stress"
```

### UE5 Setup
- All 4 are looping sounds spawned on `UAudioComponent` attached to player
- `FootstepComponent` or a dedicated `BreathingComponent` crossfades between them
  based on speed and hiding state
- Use a `Sound Cue` with a `Crossfade by Distance` node for sprint transition

---

## Category 3 — Heartbeat

*Files: 3*
*UE5 prefix: `SFX_Heartbeat_`*

| File                          | Use                               | Source                            |
|-------------------------------|-----------------------------------|-----------------------------------|
| `SFX_Heartbeat_Slow.wav`      | Idle — barely audible             | Freesound: "heartbeat slow"       |
| `SFX_Heartbeat_Fast.wav`      | Chase — prominent, driving        | Freesound: "heartbeat fast tense" |
| `SFX_Heartbeat_Panic.wav`     | Caught / cornered — very fast     | Freesound: "heartbeat panic rapid"|

### Sonniss Search
```
"heartbeat thump" / "heart beat rhythm" / "cardiac pulse"
```

### UE5 Setup
- `FindHerCameraManager` or `ChaseComponent` drives volume via `UAdaptiveMusicComponent`
- Heartbeat crossfades as `ChaseLevel` rises 0→1: Slow → Fast → Panic
- Played on `SC_SFX` with no spatial attenuation (it's a player-internal sound, 2D)

---

## Category 4 — City Ambience

*Files: 3 loop + 4 oneshots*
*UE5 prefix: `SFX_City_`*

| File                          | Type   | Use                               |
|-------------------------------|--------|-----------------------------------|
| `SFX_City_NightLoop.wav`      | Loop   | Base city ambience — always on    |
| `SFX_City_RainLoop.wav`       | Loop   | Rainy night variant               |
| `SFX_City_WindLoop.wav`       | Loop   | Wind through alley                |
| `SFX_City_CarPass.wav`        | One-shot | Distant car passing             |
| `SFX_City_NeonBuzz.wav`       | One-shot | Neon sign flicker/buzz          |
| `SFX_City_PigeonFlap.wav`     | One-shot | Startling ambient event         |
| `SFX_City_DistantSiren.wav`   | One-shot | Atmosphere, muffled far away    |

### Sonniss Search
```
"city night ambience" / "urban environment loop" / "rain city night"
"neon buzz flicker" / "car pass by distant"
```

### Freesound Queries
```
q=city+night+ambience&license=Creative Commons 0
q=neon+sign+buzz+electric
q=rain+city+street+night
```

### Zapsplat Search
```
"city ambience night" / "neon sign hum" / "distant traffic loop"
```

### UE5 Setup
- `SFX_City_NightLoop` → always-on `UAudioComponent` placed in level, 2D, `SC_Ambient`
- `SFX_City_RainLoop` → same but driven by weather system or timeline
- One-shots: placed as `Ambient Sound` actors in level, varying intervals

---

## Category 5 — Supernatural / Witch Sounds

*Files: 6*
*UE5 prefix: `SFX_Witch_`*

| File                          | Use                                     |
|-------------------------------|-----------------------------------------|
| `SFX_Witch_RevealSting.wav`   | Jumpscare/caught — non-attenuated 2D    |
| `SFX_Witch_Whisper_Loop.wav`  | Breath loop — SpawnSoundAttached 0.12v  |
| `SFX_Witch_Appear.wav`        | Witch spawns / enters player sightline  |
| `SFX_Witch_EchoAmbient.wav`   | Subtle wrongness — 20m attenuated       |
| `SFX_Witch_TransitionSting.wav`| Discovery / misidentification moment  |
| `SFX_Witch_NearMiss.wav`      | Witch passes within 2m without catching |

### Sonniss Search
```
"supernatural whisper" / "horror ambience sting" / "ghost breath loop"
"horror transition sting" / "supernatural reveal"
```

### Freesound Queries
```
q=supernatural+whisper&license=Creative Commons 0
q=horror+sting+one+shot
q=eerie+ambience+loop
```

### Production Notes
- `SFX_Witch_RevealSting.wav`: 1.5–3s, high impact, no reverb tail (add in post if needed)
  Should feel like an intrusion — a wrong sound that doesn't belong
- `SFX_Witch_Whisper_Loop.wav`: 4–8s seamless loop, very low fundamental, airy
  Pitch-shift down 2 semitones in post to match voice processing
- `SFX_Witch_EchoAmbient.wav`: 6–12s loop, subtle, feels like a presence not a sound

---

## Category 6 — Player Actions

*Files: 8*
*UE5 prefix: `SFX_Player_`*

| File                          | Use                               |
|-------------------------------|-----------------------------------|
| `SFX_Player_Mantle.wav`       | Mantle/vault — fabric rustle      |
| `SFX_Player_WallRun.wav`      | Wall run loop — shoes on surface  |
| `SFX_Player_Land_Light.wav`   | Light landing (<600 cm/s)         |
| `SFX_Player_Land_Heavy.wav`   | Heavy landing (>900 cm/s)         |
| `SFX_Player_EnterHide.wav`    | Sliding into hiding spot          |
| `SFX_Player_ExitHide.wav`     | Exiting hiding spot               |
| `SFX_Player_Peek.wav`         | Peek out from cover               |
| `SFX_Player_Crouch.wav`       | Crouch toggle                     |

### Sonniss Search
```
"cloth rustle movement" / "wall slide friction" / "landing impact body"
"crouch squat fabric" / "hide crouching"
```

### Freesound Queries
```
q=landing+impact+feet
q=fabric+rustle+movement
q=slide+friction+surface
```

### UE5 Setup
- `SFX_Player_Mantle` → play from `MantleComponent::ExecuteMantle()` via `PlaySoundAtLocation`
- `SFX_Player_WallRun` → looping `UAudioComponent`, start/stop in `WallRunComponent`
- `SFX_Player_Land_Heavy` → trigger from `FindHerCameraManager` landing shake callback
- Hiding sounds → `HidingComponent::EnterHide()` / `ExitHide()`

---

## Category 7 — UI Sounds

*Files: 7*
*UE5 prefix: `SFX_UI_`*

| File                       | Use                                |
|----------------------------|------------------------------------|
| `SFX_UI_Click.wav`         | Button press                       |
| `SFX_UI_Hover.wav`         | Button hover                       |
| `SFX_UI_MenuOpen.wav`      | Pause / phone open                 |
| `SFX_UI_MenuClose.wav`     | Resume / phone close               |
| `SFX_UI_ClueCollect.wav`   | New clue notification              |
| `SFX_UI_ClueReveal.wav`    | Clue detail expanded in phone      |
| `SFX_UI_AccusationResult.wav` | Accusation confirm tone         |

### Sources
- Freesound CC0: `q=ui+click+button` / `q=menu+open+whoosh`
- Zapsplat: "button click soft" / "notification alert soft"
- Can also use `UGameplayStatics::PlaySound2D` with `Sound Class = SC_UI` (add to hierarchy)

---

## Category 8 — Clue Interaction

*Files: 4*
*UE5 prefix: `SFX_Clue_`*

| File                      | Use                                         |
|---------------------------|---------------------------------------------|
| `SFX_Clue_Photo.wav`      | Photo clue discovered (camera click + tone) |
| `SFX_Clue_Audio.wav`      | Audio clue discovered (static burst)        |
| `SFX_Clue_Object.wav`     | Object clue discovered (tactile thud)       |
| `SFX_Clue_Memory.wav`     | Memory clue discovered (echo swell)         |

### Sources
```
Sonniss: "camera shutter" / "static burst radio"
Freesound CC0: q=camera+click / q=radio+static+burst
```

---

## Import Checklist

- [ ] All WAVs: 48kHz, 24-bit, mono (stereo only for `SFX_City_*` loops and music)
- [ ] In UE5: Edit → Project Settings → Audio → Sample Rate = 48000
- [ ] Import: drag to Content Browser → auto-creates USoundWave assets
- [ ] Set Compression = ADPCM on all voice/SFX, Opus on loops (better for streaming)
- [ ] Assign Sound Class on each imported asset (Details panel → Sound Class)
- [ ] Create Sound Cues where random variation is needed (footsteps, breathing)

## File Count Summary

| Category               | Files | Total |
|------------------------|-------|-------|
| Footsteps              | 21    | 21    |
| Breathing              | 4     | 25    |
| Heartbeat              | 3     | 28    |
| City Ambience          | 7     | 35    |
| Witch Supernatural     | 6     | 41    |
| Player Actions         | 8     | 49    |
| UI                     | 7     | 56    |
| Clue Interaction       | 4     | 60    |
| Voice (from VOICE_LINES.md) | 50 | 110  |
| Music Stems            | 4     | 114   |
