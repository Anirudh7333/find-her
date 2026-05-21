# Find Her — Memory Flashbacks
## 5 Sequences | SEQ_Flashback_00 through SEQ_Flashback_04
## 15–20 seconds each | First-Person POV | ECinematicType::Flashback

**Post-process grade:** Dream (desaturated midtones, heavy bloom, strong DOF, shallow focus)
**Camera:** First-person — no character body visible. Pure POV.
**Trigger:** Each triggered by UFlashbackComponent on clue collection (2.5s delay).
**Music:** Thin piano note or silence. No full music track. The void where music should be.

---

## Production Notes — All Flashbacks

**DOF and Focus:**
The Dream grade sets `DepthOfFieldFocalDistance = 80cm`, `Fstop = 1.2`.
This means objects at arm's length are sharp; everything else is soft.
Each flashback stages something at arm's length that is the emotional core of the shot.

**Color:**
Warm midtones, desaturated edges. Memories don't have the full color range of the present.
The bloom means light sources bleed into surrounding areas — warmth bleeding, containment failing.

**Camera Movement:**
All flashbacks use a `UCinematicCameraComponent` attached to a floating point 
that moves on splines — no physics, no collision. Pure cinematic float.
Slight forward drift on all shots (camera always moving slightly toward the subject).

**Audio:**
No dialogue. Characters speak but we don't hear words — only tone, only feeling.
What we do hear: ambient textures (record scratch, distant radio, rain), and one musical note.

---

## FLASHBACK 0 — THE PENDANT

**Trigger:** Object Clue (Silver Pendant)
**Sequence:** SEQ_Flashback_00
**Duration:** 18 seconds

```
SHOT A  |  0:00 – 0:08  |  8 seconds
Setting:   Interior. Afternoon. Warm window light.
Camera:    First-person. Looking at her from behind, slightly above — she's sitting.
Action:    Hands enter frame — our hands, his hands — holding the silver crescent pendant.
           We reach forward. She tilts her head, lifts her hair with both hands.
           We clasp the pendant around her neck. 
           She lets her hair fall.
Audio:     Soft cloth sounds. Distant traffic. 
           Single piano note at the moment the clasp clicks.

Sequencer notes:
  - POV_Camera_00A attached to spline, drifts forward 15cm over 8 seconds
  - Skeletal mesh hands (SKM_Hands_Male) animated: reach → clasp
  - Real girl: hair-up animation blend at 0:02, hair-down at 0:06
  - DOF focal distance: 60cm → 80cm (follows pendant, then neck)
```

```
SHOT B  |  0:08 – 0:18  |  10 seconds
Camera:    She turns. Now we're looking at each other.
           Her face fills the frame — soft, close, the pendant visible at her collar.
           She touches it, looks down at it, looks up at us.
           She says something. We can't hear it. Lip-reading: "Thank you."
           She smiles.
Action:    Camera drifts almost imperceptibly backward. Pulling away.
           Bloom intensifies slightly as if memory is already fading.
           Cut to black.
Audio:     The piano note sustains, bends slightly flat (memory degrading), fades.
           Before black: our breathing. One exhale. The sound of wanting to stay.

Sequencer notes:
  - POV_Camera_00B: backward drift 20cm over 10 seconds
  - BloomIntensity keyframe: 3.0 → 4.0 over 5 seconds
  - Fade to black: Event track at 0:16 → HUD::FadeToBlack(0.8)
  - Real girl: smile animation, lip sync "thank you" (no audio, just facial animation)
```

---

## FLASHBACK 1 — THE SONG

**Trigger:** Audio Clue (Kitchen Recording)
**Sequence:** SEQ_Flashback_01
**Duration:** 17 seconds

```
SHOT A  |  0:00 – 0:05  |  5 seconds
Setting:   Small kitchen. Morning. Overexposed window. Radio on low.
Camera:    First-person. Entering the kitchen doorway.
           She doesn't know we're there yet. Her back to us.
Action:    She's making coffee. She's singing — barely audible, to herself.
           The song is in the sound design: faint, unidentifiable, hers.
Audio:     Radio static low. Her voice — not words, just melody. A hum becoming a tune.
           The singing stops as she senses someone behind her.

Sequencer:
  - POV_Camera_01A: doorway position, static (we're standing still, watching)
  - Real girl: idle-cook animation blended with head-bop
  - Audio: SFX_City_RainLoop very low (rain outside), radio static 0.1 volume
  - Real girl audio: VO_Humming_01 (a 5-second hum recording without lyrics)
```

```
SHOT B  |  0:05 – 0:14  |  9 seconds
Camera:    She turns. Sees us. Startled — then laughs.
           She holds up the phone she's been recording herself with.
           She holds it toward us accusatorially: "You're recording me?"
           No audio, just her expression — amused outrage.
Action:    She lunges for the phone. We pull back (camera moves backward, playfully).
           She catches the phone. Holds it to her chest triumphantly.
Audio:     Her laugh — real, unguarded. The most human sound in the game.
           But we hear it as if through water, slightly delayed.

Sequencer:
  - Camera spline: backward retreat 40cm (playful, unsteady)
  - Real girl: lunge, grab animations
  - Audio: SFX_Girl_Laugh_01 at 0.3 volume with LPF filter (memory muffling)
```

```
SHOT C  |  0:14 – 0:17  |  3 seconds
Camera:    She looks at the phone. Then at us. Then back at the phone.
           She presses delete. Smiles, satisfied.
           Cut to black.
Audio:     Phone delete sound effect. Then silence.
```

---

## FLASHBACK 2 — THE PERFUME

**Trigger:** Object Clue (Jasmine Perfume Bottle)
**Sequence:** SEQ_Flashback_02
**Duration:** 15 seconds

```
SHOT A  |  0:00 – 0:06  |  6 seconds
Setting:   Bathroom mirror. Evening. Getting ready to go out.
Camera:    First-person. Looking in the mirror — but we're behind her.
           Mirror shows her face and our reflection (male figure, face not detailed).
Action:    She raises a perfume bottle. Sprays her neck. Her wrist.
           She pauses. Turns to us — half-turn, bottle extended.
Audio:     Perfume spray sound (soft aerosol hiss).
           Silence otherwise. Bathroom acoustics.

Sequencer:
  - Mirror setup: render target reflection (pre-baked or real-time, either works)
  - Prop: SM_PerfumeBottle animated (raise, spray, extend toward camera)
  - DOF: 70cm focus (bottle at arm's reach)
```

```
SHOT B  |  0:06 – 0:15  |  9 seconds
Camera:    She sprays our wrist. Our arm enters frame.
           She takes our wrist in both hands. Brings it to her nose.
           Looks up at us: satisfied. "Now you'll remember me."
           No audio on the words. But the movement says everything.
           She lets go. We stand holding our wrist as she leaves frame.
           We look at our wrist. Alone in the mirror.
           Cut to black.
Audio:     Single note. Her footsteps leaving. Silence.
           Final sound before cut: our own breathing.

Sequencer:
  - Skeletal mesh arm (SKM_Arm_Male): enters frame, held by real girl
  - Real girl: hold-wrist → look-up → exit frame animations
  - Camera: no movement (we're looking at our own wrist)
  - Fade at 0:13: HUD::FadeToBlack(0.6)
```

---

## FLASHBACK 3 — THE AFTERNOON

**Trigger:** Photo Clue (Her Face in Afternoon Light)
**Sequence:** SEQ_Flashback_03
**Duration:** 20 seconds

```
SHOT A  |  0:00 – 0:10  |  10 seconds
Setting:   Bedroom. Late afternoon. Golden light through blinds. 
           Strips of light and shadow across everything.
Camera:    First-person. Lying down, looking sideways across the bed at her.
           She's lying facing us, also sideways.
           Camera is very low — bed level. Intimate proximity.
Action:    She's awake. Watching us. Not doing anything.
           Our hand reaches toward her face — slowly. 
           Thumb traces the mole on her left cheek.
           She catches our hand. Holds it against her cheek.
           Her eyes close.
Audio:     Almost nothing. The sound of breathing. Cloth moving. A car somewhere far below.
           Strips of silence.

Sequencer:
  - POV_Camera_03A: static, bed-level, extreme proximity (face fills 60% of frame)
  - DOF: 45cm focus (her face at very close range)
  - Skeletal mesh hand: trace-to-mole animation (slow, deliberate)
  - Real girl: catch-hand animation, eyes-close blend
  - Lighting: late afternoon through blinds (directional light, low angle, warm)
```

```
SHOT B  |  0:10 – 0:20  |  10 seconds
Camera:    We stay. The light changes — time passing. Imperceptibly slow.
           The stripes of light move across her face.
           Our hand is still in hers. She's still.
           We watch her like she might disappear.
Action:    Slow push: camera drifts forward 5cm over 10 seconds.
           We're trying to get closer. We can't.
           At 0:18: the light goes. As if a cloud passed.
           Then black. As if we woke.
Audio:     A clock somewhere. Very faint. Then nothing.

Sequencer:
  - Camera spline: 5cm forward drift over 10 seconds
  - Lighting: directional light intensity keyframe 1.0 → 0.3 over 0:10 to 0:18
  - Fade: HUD::FadeToBlack(0.8) at 0:18
  - This is the longest, most still flashback — restraint is the technique
```

---

## FLASHBACK 4 — THE ARGUMENT

**Trigger:** Memory Clue (Written Note / Voicemail)
**Sequence:** SEQ_Flashback_04
**Duration:** 18 seconds

```
SHOT A  |  0:00 – 0:08  |  8 seconds
Setting:   Living room. Night. The windows show rain.
Camera:    First-person. She's standing. We're standing. Across the room from each other.
           The distance between them is the subject of this shot.
Action:    She's saying something — clearly arguing. Her hands are moving.
           She's upset. Not crying — furious. The kind of furious that's really scared.
           We can't hear the words. Only the shape of them.
Audio:     Muffled voices (adults-from-downstairs effect). Tonal only.
           Rain on windows. Quite loud — nature indifferent to the argument.

Sequencer:
  - Camera: static. Across the room.
  - Real girl: full-body argue animation (arm gestures, weight shifts)
  - Rain audio: SFX_City_RainLoop at 0.5 volume (prominent, ominous)
  - Voice audio: SFX_Breath_Panic at 0.1 volume (muffled, tonal substitute)
```

```
SHOT B  |  0:08 – 0:14  |  6 seconds
Camera:    Then — something absurd. Unclear what. Maybe the cat knocked something over.
           Maybe the rain made a sound at exactly the wrong moment.
           She stops mid-sentence.
           We stop.
           She looks at us. Then she starts laughing.
           The argument dissolves. Gone. Just like that.
           We're laughing too. Neither of us knows why.
Audio:     Her laugh. His laugh. Real, unguarded, embarrassed.
           The rain continues.

Sequencer:
  - Real girl: argue → stop → burst-laugh animation (quick transition)
  - Camera: slight forward drift during laughter (we're moving toward her now)
  - Audio: both laugh tracks (VO_Laugh_Real_Girl, VO_Laugh_Player) 0.4 volume with LPF
```

```
SHOT C  |  0:14 – 0:18  |  4 seconds
Camera:    She wipes her eyes. Still smiling.
           She crosses the room — toward us.
           Just before she reaches us: cut to black.
           She never quite arrives.
Audio:     Her footsteps. Three steps. Cut.
           The silence after the cut is louder than the laugh.

Sequencer:
  - Real girl: walk-toward-camera animation
  - Hard cut to black at exactly 3 footsteps (0:17)
  - No fade — the abruptness is intentional
  - Note: This is the only flashback that hard-cuts instead of fading.
          The door was closed mid-step. That's what grief is.
```

---

## Sequencer Setup Template (same structure for all 5)

```
SEQ_Flashback_XX (15-20 seconds)
├── Camera Cuts Track
│     Shot A → POV_Camera_XX_A (CineCamera, FOV 50mm, F-stop 1.2)
│     Shot B → POV_Camera_XX_B
│     Shot C → POV_Camera_XX_C  (if applicable)
│
├── Actor Tracks
│     BP_RealGirlCharacter (possess: facial and body animation)
│     SKM_Hands_Male       (appear when hands needed in shot)
│
├── Event Track
│     0:00    → UCinematicManager::BeginCinematic(Flashback)
│     t-2.0s  → HUD::FadeToBlack (varies per flashback)
│     end     → UCinematicManager::EndCinematic
│
└── Audio Track
      Ambient texture (varies per flashback)
      Single piano note or silence
```

## Blueprint Integration

In `BP_FindHerCharacter`, add `UFlashbackComponent`:
```
FlashbackComponent:
  TriggerDelay:  2.5 seconds
  Cooldown:      60 seconds
  bFlashbacksEnabled: true
```

Override `MapClueToFlashback(ClueIndex, ClueType)` if the default 1:1 mapping doesn't match your clue collection order. Default behavior: clue 0 → flashback 0, clue 1 → flashback 1, etc.

The component handles the rest automatically: listens to `UClueSubsystem::OnClueCollected`, waits `TriggerDelay` seconds, then calls `UCinematicManager::PlayFlashback(index)`.
