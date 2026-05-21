# Find Her — UE5 Sequencer Guide

## Overview

All cinematics are `Level Sequence` assets played via `UCinematicManager`.
This guide covers how to build each sequence in the UE5 Sequencer editor.

---

## Quick Reference — Sequence Asset Names

| Sequence Name          | Duration | Type          | Location                        |
|------------------------|----------|---------------|---------------------------------|
| SEQ_Opening            | 90s      | Opening       | Content/Cinematics/SEQ_Opening  |
| SEQ_Flashback_00       | 18s      | Flashback     | Content/Cinematics/Flashbacks/  |
| SEQ_Flashback_01       | 17s      | Flashback     | Content/Cinematics/Flashbacks/  |
| SEQ_Flashback_02       | 15s      | Flashback     | Content/Cinematics/Flashbacks/  |
| SEQ_Flashback_03       | 20s      | Flashback     | Content/Cinematics/Flashbacks/  |
| SEQ_Flashback_04       | 18s      | Flashback     | Content/Cinematics/Flashbacks/  |
| SEQ_WrongGirlReveal    | 10s      | Game Over     | Content/Cinematics/             |
| SEQ_Reunion            | 15s      | Win           | Content/Cinematics/             |

---

## Step 1 — Create a Level Sequence

1. Content Browser → right-click → Cinematics → Level Sequence
2. Name it per the table above
3. Double-click to open in Sequencer editor

Sequencer Settings (Sequence Settings → Details):
```
Display Rate:          30fps
Tick Resolution:       24000 (UE5 default — keep it)
Clock Source:          Tick
Evaluation Type:       With Sub-Sequences
```

---

## Step 2 — Add a Camera Cuts Track

1. In Sequencer: `+ Track` → Camera Cuts Track
2. For each shot, click `+ Camera` in the Camera Cuts track
3. This creates a `CinemaCamera Actor` in the level and adds a section to the track

### CinemaCamera Settings (per shot)

Select the CinemaCamera actor → Details:

```
Filmback Settings:
  Sensor Width:    36mm (35mm full-frame equivalent)
  Sensor Height:   24mm

Lens Settings:
  Current Focal Length:  varies per shot (see OPENING_CINEMATIC.md)
  Current Aperture:      varies per shot (F-stop)

Focus Settings:
  Focus Method:    Tracking (for shots following a character)
                   Manual  (for static shots)
  Manual Focus Distance: keyframed in Sequencer
  Debug Focus Plane: ON during setup, OFF for renders
```

---

## Step 3 — Add Actor Tracks

To possess actors that exist in the level:

1. Click `+ Track` → Actor to Sequencer
2. Select the actor from the level (BP_RealGirlCharacter, BP_WitchCharacter, etc.)
3. Inside the actor track, add sub-tracks:
   - `Animation` — drives skeletal mesh animations
   - `Transform` — drives position/rotation (for camera paths)
   - `Visibility` — show/hide the actor

### Animation Track Setup

Under the Actor track → `+ Track` → Animation:
1. Right-click in the track → `Add Animation` → pick the animation asset
2. Set the start frame where the animation begins
3. Drag the right edge to set duration

For character animations, use montage-style blending:
- Each shot gets its own Animation section
- Blend In/Out: 3-5 frames for smooth transitions

### Camera Transform Track

For camera movement (crane-up, tracking, drift):
1. Under CineCamera actor track → `+ Track` → Transform
2. Set keyframes at start and end positions
3. Right-click keyframe → interpolation: Cubic/Auto (smooth arcs)
4. For handheld simulation: use `Camera Shake` instead of manual Transform keyframes

---

## Step 4 — Camera Shake

For handheld and impact shakes, use a `Camera Shake Source Actor` in the level or
trigger via Event Track.

### Creating a Camera Shake Asset

Content Browser → Blueprints → Blueprint Class → parent: `UCameraShakeBase`

**CS_CinematicHandheld** (for natural handheld simulation):
```
Oscillation:
  Duration:           0 (loop — controlled by start/stop)
  Blend In:           0.5s
  Blend Out:          0.5s
  
  Rotation Oscillation:
    Pitch: Amplitude=0.3, Frequency=0.8
    Yaw:   Amplitude=0.2, Frequency=0.7
    Roll:  Amplitude=0.1, Frequency=0.5
    
  Location Oscillation:
    X: Amplitude=1.0, Frequency=0.9
    Y: Amplitude=0.8, Frequency=0.7
```

**CS_CinematicIntense** (for WrongGirl reveal mid-crack):
```
  Rotation Oscillation:
    Pitch: Amplitude=2.0, Frequency=15.0
    Yaw:   Amplitude=2.0, Frequency=12.0
  Location Oscillation:
    X: Amplitude=5.0, Frequency=18.0
    Y: Amplitude=5.0, Frequency=15.0
```

**CS_CinematicHeavy** (for WrongGirl full burst):
```
  Rotation Oscillation:
    Pitch: Amplitude=6.0, Frequency=20.0
    Yaw:   Amplitude=6.0, Frequency=18.0
  Location Oscillation:
    X: Amplitude=12.0, Frequency=22.0
    Y: Amplitude=12.0, Frequency=20.0
```

Trigger in Sequencer:
- Event Track → right-click → Add Key → `GetPlayerController().PlayerCameraManager.StartCameraShake(ShakeClass, Scale)`

---

## Step 5 — Post-Process Track (Optional — Handled in C++)

Post-process grades are driven by `UCinematicPostProcess` component in C++.
`CinematicManager::BeginCinematic()` calls `PP->SetGrade()` before the sequence plays,
so you do not need a Post-Process track in the sequence unless you need fine per-shot control.

**If you need per-shot post-process overrides:**
1. In Sequencer: `+ Track` → Add Actor to Sequencer → pick the `APostProcessVolume` in level
2. Under it: `+ Track` → Material Parameter Collection (or Blur Settings, etc.)
3. This lets you keyframe individual post-process values shot-by-shot

For the WrongGirl crack effect, add a MPC track:
```
+ Track → Material Parameter Collection → MPC_CinematicEffects
  → Add Parameter → "CrackProgress"
  Keyframes: frame_90=0.0, frame_180=1.0 (frames at 30fps = 3 seconds to 6 seconds)
```

Create `MPC_CinematicEffects` asset:
- Content Browser → right-click → Materials → Material Parameter Collection
- Add scalar parameter: `CrackProgress`, default=0.0

---

## Step 6 — Audio Tracks

In Sequencer: `+ Track` → Audio Track

1. Click `+ Audio` within the track
2. Pick the sound asset (`MUS_Reunion_Emotional`, `SFX_Witch_RevealSting`, etc.)
3. Set start frame
4. In the audio section properties: set `Volume` (overrides the sound asset volume)

**Volume fading:** Add keyframes to the Volume property:
- Right-click on the audio section → `Add Volume Key`
- Set fade-in (0→1 over first 30 frames) and fade-out (1→0 over last 30 frames)

Note: Audio in Sequencer plays the sound at the 3D location of the CineCamera if the sound
uses spatial attenuation. For music/ambient that should be 2D, set `Attenuation = None` on
the sound asset (or set Sound Class to SC_Music which is 2D).

---

## Step 7 — Event Track (Blueprint Communication)

Events let sequences call Blueprint/C++ functions at specific frames.

1. `+ Track` → Event Track
2. Right-click at desired frame → Add Key
3. In the event key details: select the function to call

**For calling CinematicManager methods:**
Event track calls must be routed through the Level Sequence's Director Blueprint.

Steps:
1. In the Sequence asset, click `Open Director Blueprint` (top-right)
2. In the Director Blueprint, create a custom event: `OnSequenceEvent`
3. Connect to: `Get Game Instance` → `Get Subsystem (CinematicManager)` → call method
4. In the Event Track key: set Function = `OnSequenceEvent`

**Common events used across sequences:**

| Time (approx)  | Sequence               | Function Call                          |
|----------------|------------------------|----------------------------------------|
| 0:01           | All                    | HUD::FadeFromBlack(StartFadeDuration)  |
| Various        | Opening                | HUD::FadeToBlack(0.5)                  |
| End-2s         | WrongGirl              | HUD::FadeToBlack(0.2)                  |
| End            | WrongGirl              | GameMode::ShowGameOver(Time)           |
| 0:07           | Reunion                | Music volume peak                      |
| End-2s         | Reunion                | HUD::FadeToBlack(0.6) with White color |
| End            | Reunion                | GameMode::BeginEscapeSequence()        |

---

## Step 8 — Letterbox (Blueprint Implementation)

`UCinematicManager::BeginCinematic()` calls `AFindHerHUD::ShowLetterbox(true, 0.4)`.
`AFindHerHUD::ShowLetterbox` fires the Blueprint event `OnLetterboxChanged(bVisible, Duration)`.

In `BP_FindHerHUD`, implement `OnLetterboxChanged`:

1. Create a UMG widget: `WBP_Letterbox`
   - Canvas panel: full screen, hit-test invisible
   - Top bar: anchored top, height = `LetterboxBarFraction * ScreenHeight` (12% = 108px at 1080p)
     Fill: black, opacity=1.0
   - Bottom bar: anchored bottom, same height
   - Add `PlayAnimation` function: `Anim_LetterboxIn` (bars slide in from top/bottom)
   - Add `Anim_LetterboxOut`

2. In `BP_FindHerHUD::OnLetterboxChanged`:
   ```
   If bVisible:
     Show WBP_Letterbox → Play Anim_LetterboxIn (duration = AnimDuration)
   Else:
     Play Anim_LetterboxOut → On Finished: Hide WBP_Letterbox
   ```

Add `WBP_Letterbox` to `AFindHerHUD::CreateAllWidgets` at ZOrder=90
(above everything else, including GameOver).

---

## Step 9 — Slow Motion in Sequencer

For Opening shots in slow-motion (50% speed):

In Sequencer → Global Timeline → right-click → Add Section → `Time Dilation Section`
Set dilation value to 0.5 for the desired range.

Or in C++, fire via Event Track:
```cpp
GetWorld()->GetWorldSettings()->TimeDilation = 0.5f;
// Restore:
GetWorld()->GetWorldSettings()->TimeDilation = 1.0f;
```

Note: Time dilation affects physics, AI, and gameplay systems.
During cinematics where all input is disabled, this is safe.
Restore to 1.0 before `EndCinematic()`.

---

## Step 10 — Dynamic Actor Binding

For WrongGirl and Reunion sequences, a runtime character must be bound:

**In Sequencer editor:**
1. Click `+ Track` → Track Type: `Spawnable` or `Possessable`
   - Use **Possessable** (binds to existing level actor)
2. Click the binding name → Details panel
3. Expand `Tags` → add a tag: `WitchActor` (or `RealGirlActor`)
4. This name is what `CinematicManager::BindDynamicActor()` searches for

**In C++:** `CinematicManager::BindDynamicActor()` already handles this.
It iterates the sequence's `FMovieSceneBinding` list, matches the name against the tag,
and calls `ULevelSequencePlayer::SetBinding()` before playback begins.

**Testing:** In PIE, call `UCinematicManager::Get(this)->PlayWrongGirlReveal(SomeWitch)`
from the Level Blueprint to test binding and playback.

---

## Checklist — Before QA

- [ ] All sequences play at correct FPS (30fps in viewport)
- [ ] All camera cuts are clean (no frame of wrong camera between shots)
- [ ] Audio tracks are 2D (no spatial attenuation on music/ambient tracks)
- [ ] Event track fires `BeginCinematic` and `EndCinematic` correctly
- [ ] `UCinematicPostProcess` component added to `BP_FindHerCharacter`
- [ ] `UFlashbackComponent` added to `BP_FindHerCharacter`
- [ ] All 5 flashback sequences assigned to `UCinematicManager::FlashbackSequences[0-4]`
- [ ] `SEQ_Opening` assigned to `UCinematicManager::OpeningSequence`
- [ ] `SEQ_WrongGirlReveal` and `SEQ_Reunion` assigned
- [ ] Binding tags `WitchActor` and `RealGirlActor` set on possessable bindings
- [ ] `WBP_Letterbox` implemented in `BP_FindHerHUD::OnLetterboxChanged`
- [ ] `MPC_CinematicEffects` with `CrackProgress` parameter created
- [ ] Witch face material `M_WitchFace_Reveal` wired to `MPC_CinematicEffects::CrackProgress`
- [ ] CS_CinematicHandheld, CS_CinematicIntense, CS_CinematicHeavy camera shake assets created
- [ ] Skip cinematic: Escape key fires `UCinematicManager::SkipCurrentCinematic()`

---

## Reference Links

- Naughty Dog cinematic pipeline (GDC 2017 / 2020) — YouTube: "Naughty Dog Storytelling"
- UE5 Sequencer documentation: docs.unrealengine.com → Cinematics → Sequencer
- UE5 CineCamera tutorial: YouTube → "UE5 Sequencer Cinematic Tutorial" by William Faucher
  (his channel has the best breakdown of rack focus, depth of field, and camera animation)
- Cinematography: "In the Mood for Love BTS" — the slow-motion technique is pure camera speed,
  not post-processing. 50% playback rate gives you the film texture naturally.
