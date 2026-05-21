# Find Her — Cutscenes
## Wrong-Girl Reveal & Reunion

---

# WRONG-GIRL REVEAL
## SEQ_WrongGirlReveal | ~10 seconds | ECinematicType::WrongGirl

**Triggered by:** Player correctly accuses a character who is a witch (wrong accusation)
**Post-process grade:** Horror (cold, desaturated, high contrast, tight vignette)
**Dynamic binding tag:** "WitchActor" — bound to the specific witch the player accused

This is not a fair cutscene. It should feel like an ambush.

---

## Shot Breakdown

```
SHOT 01  |  0:00 – 0:02  |  2 seconds
Camera:    CLOSE. 85mm. Her face — the witch's face.
           She's looking at the player, very still.
           This shot starts with horror grade already applied — no transition.
           The grade snaps in with the cut, not before.
Action:    Nothing. She just looks at us.
           The stillness is the warning we didn't take.
Audio:     Silence. City ambience cut completely.
           Breath — hers, barely audible. SFX_Witch_Whisper_Loop at 0.2.

Sequencer:
  - CineCamera_WG_01: 85mm, F-stop 2.8, static
  - Focus on: witch face, front
  - Post-process snap to Horror grade at sequence start (no lerp, instant)
```

```
SHOT 02  |  0:02 – 0:03  |  1 second
Camera:    SAME SHOT. She smiles.
           Not a human smile. A remembered smile.
           Lips moving in the right shape with nothing behind it.
Action:    Just the smile. One second.
Audio:     SFX_Witch_TransitionSting begins — very low.

Sequencer:
  - Same camera, same frame
  - Facial animation: neutral → smile (morph target blend, 0.4s)
  - The smile reaching the eyes: no (this is the tell — the eyes don't move)
```

```
SHOT 03  |  0:03 – 0:06  |  3 seconds — THE CRACK
Camera:    SAME FRAME. Hold the smile for one beat.
           Then: the crack.
           Starting at the corner of her mouth, a hairline fracture appears in the skin.
           Not violent — delicate. Like porcelain.
           The crack spreads upward, toward the eye. Down the jaw.
Action:    Black smoke begins seeping from the crack. Very thin. Like incense.
           Then more. Then the face is splitting.
           The smile never leaves.
Audio:     Sound of porcelain cracking. Thin, crystalline. 
           Then: SFX_Witch_RevealSting at full volume.
           Sub-bass hits the same frame the face cracks.

Sequencer:
  - Material parameter track: "CrackProgress" float 0.0 → 1.0 over 3 seconds
    (requires a crack mask material on witch face material — see SEQUENCER_GUIDE.md)
  - Niagara system: NS_SmokeSeep spawned at crack origin point
  - Camera shake: CS_CinematicIntense at scale 0.5 starting at 0:04
  - Audio: SFX_Crack_Porcelain at 0:03, SFX_Witch_RevealSting at 0:04
```

```
SHOT 04  |  0:06 – 0:09  |  3 seconds — THE BURST
Camera:    WIDE PULL. Camera violently pulls back 3 meters in 1 second.
           (Not organic — mechanical, like something is dragging the camera away.)
Action:    The witch's face fully cracks open. Black smoke pours out.
           She doesn't scream. She just opens.
           The camera shakes hard. Chromatic aberration maxes out.
           Two frames of pure white flash (as if a light source just died).
Audio:     SFX_Witch_RevealSting sustains. Distorted.
           Everything goes to a single tone — then silence.

Sequencer:
  - Camera transform: aggressive backward lerp (-300cm in 1s, Ease In)
  - Post-Process: SceneFringeIntensity max at 0:06 (3.0), then 0.0 at 0:07
  - Exposure override: spike to +3.0 for 2 frames (white flash), then 0.0
  - Camera shake: CS_CinematicHeavy at scale 1.5 from 0:06 to 0:08
  - Niagara: NS_SmokeExplosion at witch location
```

```
SHOT 05  |  0:09 – 0:10  |  1 second
Camera:    Hard cut to black. Complete.
Audio:     Single frame of tinnitus-ring SFX. Then silence.
           Then: HUD::ShowGameOver fires.

Sequencer:
  - Event track at 0:09: HUD::FadeToBlack(0.1)  (instant/near-instant)
  - Event track at 0:10: UCinematicManager::EndCinematic
  - CinematicManager::OnCinematicEnded → GameMode responds with ShowGameOver(survivalTime)
```

---

## Witch Face Crack Material Setup

In UE5 Material Editor, create `M_WitchFace_Reveal`:

1. Normal witch face material as base
2. Add scalar parameter: `CrackProgress` (0.0–1.0)
3. Crack mask texture: `T_CrackMask_Face` — white lines on black, radiating from corner of mouth
4. Use `CrackProgress` to lerp:
   - Emissive: 0 → black smoke color (dark purple-black) along crack lines
   - Opacity mask: crack lines become transparent, revealing inner void (black/smoke)
5. Apply to witch skeletal mesh face material slot only (not body)

Sequencer drives `CrackProgress` via Material Parameter Collection track:
```
Track: Material Parameter Collection → MPC_CinematicEffects → "CrackProgress"
Keyframe: 0:03 → 0.0, 0:06 → 1.0 (curve: linear)
```

---

# REUNION
## SEQ_Reunion | ~15 seconds | ECinematicType::Reunion

**Triggered by:** Player correctly accuses real girl (correct accusation)
**Post-process grade:** Reunion (golden, warm, soft bloom)
**Dynamic binding tag:** "RealGirlActor" — bound to the specific character identified as real

---

## Shot Breakdown

```
SHOT 01  |  0:00 – 0:03  |  3 seconds
Camera:    MEDIUM. 50mm. She's some distance away — 10 meters.
           She hasn't seen us approach yet. Head down.
Action:    She looks up. Sees the player.
           Her expression — the moment of recognition. 
           She doesn't move. She's afraid this might be wrong.
           She watches us.
Audio:     MUS_Reunion_Emotional begins. Very quiet. Just the piano.
           City ambience remains — the world doesn't care yet.
Grade:     Reunion grade fades in over 3 seconds (starting at 0).

Sequencer:
  - CineCamera_RE_01: 50mm, wide-ish, real girl in center
  - Binding: real girl actor by RealGirlActor tag
  - Real girl: idle → look-up → recognition-still (animation sequence)
  - Post-process: ECinematicGrade::Reunion, TransitionSeconds=1.2
  - Music: MUS_Reunion_Emotional at 0.0 → 0.35 volume over 3 seconds
```

```
SHOT 02  |  0:03 – 0:07  |  4 seconds
Camera:    WIDE. 35mm. The full space between them.
           She takes a step forward. Then another. Then she's running.
Action:    She runs to the player. Not graceful — urgent, stumbling.
           The camera stays wide, tracking her approach.
           At 2 seconds in: she's close enough that we can see her face properly.
           Cut.
Audio:     Her footsteps. Her breathing accelerating.
           Music swells: volume 0.35 → 0.75.

Sequencer:
  - Camera: tracking shot following her, stays wide (35mm)
  - Real girl: run animation, face blend (fear → relief → tears)
  - Camera: gentle follow via spring arm tracking
```

```
SHOT 03  |  0:07 – 0:11  |  4 seconds — THE EMBRACE
Camera:    EXTREME CLOSE-UP → PULL BACK.
           Starts on her face as she arrives. Then the embrace.
           The camera starts close and pulls back — slowly, organically.
Action:    She collides into the player. Arms around him. She's crying.
           She's saying his name — we see her mouth. We don't hear it.
           The camera pulls back to wide over 4 seconds.
           By the end of the pull: they're small against the city.
           The city is still there, indifferent, but the world is different now.
Audio:     Music: full. Everything.
           Her cry — a single exhale of relief. Then muffled by the embrace.
           The city sound comes back — but it sounds different. Warmer.

Sequencer:
  - CineCamera_RE_03: starts 80cm from faces, pulls to 12m over 4 seconds
  - Transform spline: smooth backward arc, rising slightly (crane-up component)
  - Real girl: embrace animation, looping cry-hold
  - Skeletal mesh arms: embrace reciprocate
  - Music: MUS_Reunion_Emotional → full volume 1.0 at 0:08
  - SFX_Breath_Panic (repurposed as emotional exhale): 0.2 volume
```

```
SHOT 04  |  0:11 – 0:15  |  4 seconds — ESCAPE BEGINS
Camera:    WIDE. They separate slightly. She takes his hand.
           She looks at the alley — the way out.
           She looks back at him. Nods.
Action:    They run. Together.
           The camera holds as they move away — gets smaller.
           At 0:13: fade to white (not black — white, hope).
           Hold white. 
           At 0:15: title/epilogue card or escape gameplay begins.
Audio:     Music continues.
           Their footsteps fading.
           At fade-to-white: music fades out over 2 seconds.
           Silence. Then: player regains control / escape sequence begins.

Sequencer:
  - Camera: static wide shot (the city watching them go)
  - Fade track: StartCameraFade(0→1) with White color at 0:13
  - Event at 0:15: UCinematicManager::EndCinematic
  - GameMode::OnCinematicEnded: begin escape sequence or show credits
```

---

## Blueprint Wiring

### For WrongGirlReveal
Called from `UAccusationWidget::Confirm_Clicked()` when `!bCorrect`:
```
WrongGirlReveal currently calls ShowGameOver — modify to:
  1. Call UCinematicManager::Get()->PlayWrongGirlReveal(AccusedCharacter)
  2. CinematicManager::OnCinematicEnded → GameMode → HUD::ShowGameOver(SurvivalTime)
```

### For Reunion
Called from `UAccusationWidget::Confirm_Clicked()` when `bCorrect`:
```
Currently calls OnAccusationResult(true) — modify to:
  1. HideAccusation()
  2. Call UCinematicManager::Get()->PlayReunion(AccusedCharacter)
  3. CinematicManager::OnCinematicEnded → begin escape sequence
```

---

## Dynamic Binding Setup in Sequencer

For both cutscenes, the accused character must be bound at runtime.

In Sequencer editor (SEQ_WrongGirlReveal and SEQ_Reunion):
1. Add a `Possessable` binding (Bind to Character slot)
2. With binding selected, open Details panel
3. Find `Tags` → add tag: `WitchActor` (or `RealGirlActor`)
4. This tag is what `CinematicManager::BindDynamicActor()` searches for

In `CinematicManager.cpp`, `BindDynamicActor()` finds the binding by matching the tag
string against binding names. The named binding gets the runtime actor injected before play.

If the binding lookup fails (tag mismatch), a warning logs to console:
`CinematicManager: BindingTag 'WitchActor' not found in sequence`
Sequence still plays — just without the possessed character.
