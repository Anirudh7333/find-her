# Find Her — Spatial Audio Setup Guide

## UE5 Project Settings

Open **Edit → Project Settings → Audio**:

```
Enable Hardware-Accelerated Audio: ON
Spatialization Plugin:  Binauralizer (built-in, UE5.3+)
  If "Binauralizer" is not listed, use "Built-In Spatialization"
Reverb Plugin:          Built-In
Occlusion Plugin:       Built-In

Default Resonance Audio Settings → leave default (only needed if using Google Resonance)
```

Then open **Edit → Project Settings → Engine → Audio**:
```
Max Concurrent Sounds: 64
Voice Count: 64
Quality Levels: High
```

---

## Sound Attenuation Assets

Create these 4 assets in `Content/Audio/Attenuation/`.
Right-click in Content Browser → Sound → Sound Attenuation.

---

### SA_RealGirlWhisper
*For proximity whispers — player within 5m only*

```
Attenuation Shape:        Sphere
Inner Radius:             100.0 cm   (1m — full volume)
Falloff Distance:         400.0 cm   (fades to zero at 5m)
Falloff Curve:            Logarithmic

Spatialization:
  Enable Spatialization:  ON
  Spatialization Method:  Binaural
  Override Attenuation:   OFF

Reverb:
  Enable Source Data Override: OFF  (no reverb — intimate, dry)
  Reverb Send Method:          Manual
  Manual Reverb Send Level:    0.0

Occlusion:
  Enable Occlusion:       ON
  Occlusion Trace Channel: Visibility
  Occlusion Low Pass Cutoff: 800 Hz  (heavily muffled if wall between)
  Occlusion Volume Attenuation: 0.5

Air Absorption: OFF  (too short a range to matter)
```

---

### SA_RealGirlCallout
*For callout lines — player can hear her from up to 40m*

```
Attenuation Shape:        Sphere
Inner Radius:             200.0 cm   (2m — full volume)
Falloff Distance:         3800.0 cm  (fades to zero at 40m)
Falloff Curve:            Logarithmic

Spatialization:
  Enable Spatialization:  ON
  Spatialization Method:  Binaural
  Override Attenuation:   OFF

Reverb:
  Enable Reverb Send:     ON
  Reverb Send Method:     Linear
  Min Send Level:         0.0
  Max Send Level:         0.20
  (20% reverb send at far edge — small alley ambience)

Occlusion:
  Enable Occlusion:       ON
  Occlusion Trace Channel: Visibility
  Occlusion Low Pass Cutoff: 1200 Hz
  Occlusion Volume Attenuation: 0.7

Air Absorption:
  Enable Air Absorption:  ON
  Low Frequency Gain Min: 1.0  Max: 1.0
  Mid Frequency Gain Min: 1.0  Max: 0.9
  High Frequency Gain Min: 1.0 Max: 0.6
  (high frequencies roll off at distance — sounds further away)
```

---

### SA_WitchWhisper
*For witch search-state whispers — spatial, max 20m, direction-accurate*

```
Attenuation Shape:        Sphere
Inner Radius:             150.0 cm   (1.5m — full volume)
Falloff Distance:         1850.0 cm  (fades to zero at 20m)
Falloff Curve:            Logarithmic

Spatialization:
  Enable Spatialization:  ON
  Spatialization Method:  Binaural
  Non-Spatialized Radius: 0.0  (always binaural — no near-field pan)
  3D Stereo Spread:       0.0

Reverb:
  Enable Reverb Send:     ON
  Reverb Send Method:     Linear
  Min Send Level:         0.10
  Max Send Level:         0.35
  (witches sound slightly reverberant — supernatural quality)

Occlusion:
  Enable Occlusion:       ON
  Occlusion Trace Channel: Visibility
  Occlusion Low Pass Cutoff: 600 Hz   (very muffled through walls)
  Occlusion Volume Attenuation: 0.4

Low-Pass Filter (Distance):
  Enable:                 ON
  LPF Frequency Min:      8000 Hz  (at inner radius — full clarity)
  LPF Frequency Max:      1500 Hz  (at max falloff — heavily filtered)
  (witch becomes more "veiled" the further away she is)
```

---

### SA_WitchChase
*For witch chase-state vocalizations — louder, more present*

```
Attenuation Shape:        Sphere
Inner Radius:             300.0 cm   (3m — full volume)
Falloff Distance:         2700.0 cm  (fades to zero at 30m)
Falloff Curve:            Logarithmic

Spatialization:
  Enable Spatialization:  ON
  Spatialization Method:  Binaural

Reverb:
  Enable Reverb Send:     ON
  Manual Reverb Send Level: 0.15

Occlusion:
  Enable Occlusion:       ON
  Occlusion Low Pass Cutoff: 1500 Hz
  Occlusion Volume Attenuation: 0.6

LPF Distance Filter: OFF  (chase lines should be clear and present)
```

---

## Reverb Effect Setup

Create a **Reverb Effect** asset: `Content/Audio/FXPresets/REV_SmallAlley`

```
Decay Time:         1.2 s
Density:            0.6
Diffusion:          0.7
Gain:               0.32
Gain HF:            0.85
Decay HF Ratio:     0.45
Reflections Gain:   0.20
Reflections Delay:  0.012 s
Late Reverb Gain:   0.30
Late Reverb Delay:  0.028 s
Air Absorption:     0.994
```

Apply in Level Editor: place a `Audio Volume` actor around the alleyway level geometry.
In its `Reverb Settings` → assign `REV_SmallAlley`, set `Volume`: 0.6, `Fade Time`: 1.5.

---

## Sound Class Setup

Create all Sound Classes in `Content/Audio/SoundClasses/`.
Right-click → Sound → Sound Class.

### Hierarchy
```
SC_Master
  SC_Music       (volume: 1.0)
  SC_Ambient     (volume: 1.0)
  SC_SFX         (volume: 1.0)
  SC_Dialogue    (volume: 1.0)
    SC_RealGirlDialogue  (volume: 1.0)
    SC_WitchDialogue     (volume: 1.0)
```

Set each parent in the child's asset Details panel → `Parent Class`.

### Sound Class Properties (per class)
```
SC_Dialogue:
  Send to radio filter: OFF
  Default 2D reverb send amount: 0.0  (reverb comes from attenuation, not class)
  Stereo blend: 0.0
  IsUISound: false

SC_RealGirlDialogue / SC_WitchDialogue:
  Inherit from parent: yes (leave all defaults)
```

---

## Sound Mix Setup

Create: `Content/Audio/FindHerMasterMix` (Sound Mix)

```
Sound Mix Modifiers:
  [0] SC_Master:          Volume: 1.0  Pitch: 1.0  FadeInTime: 0.0
  [1] SC_Music:           Volume: 1.0  Pitch: 1.0  FadeInTime: 0.5
  [2] SC_Ambient:         Volume: 1.0  Pitch: 1.0  FadeInTime: 0.5
  [3] SC_SFX:             Volume: 1.0  Pitch: 1.0  FadeInTime: 0.0
  [4] SC_Dialogue:        Volume: 1.0  Pitch: 1.0  FadeInTime: 0.0
  [5] SC_RealGirlDialogue:Volume: 1.0  Pitch: 1.0  FadeInTime: 0.0
  [6] SC_WitchDialogue:   Volume: 1.0  Pitch: 1.0  FadeInTime: 0.0
```

Assign `FindHerMasterMix` to `UFindHerAudioManager::MasterMix` UPROPERTY in Blueprint.

Push the mix in `UFindHerAudioManager::Initialize()`:
```cpp
UGameplayStatics::PushSoundMixModifier(this, MasterMix);
```

---

## Binaural HRTF Notes

UE5's built-in binaural works with headphones. On speakers it falls back to standard panning.
No additional configuration required beyond enabling the plugin above.

To test binaural: PIE with headphones → the witch voice should appear to come from a
specific direction in 3D space, not just left/right pan.

The -2 semitone pitch shift and 48ms echo on witch lines (from SoundCue or post-processing)
work alongside HRTF without interference — apply them at the SoundCue/WavePlayer level,
HRTF spatialization happens downstream in the audio engine.

---

## Witch-Specific Spatial Behavior

Per `WitchAudioComponent` defaults:
- Search whispers: use `SA_WitchWhisper` (20m, binaural, low-pass at distance)
- Chase vocalizations: use `SA_WitchChase` (30m, binaural, less filtering)
- Breath loop: spawned at `0.12` volume with `SA_WitchWhisper` — this is the always-on
  supernatural ambient that makes the player aware of a nearby witch even between dialogue lines

## Real Girl Spatial Behavior

Per `RealGirlAudioComponent` defaults:
- Within 5m: `SA_RealGirlWhisper` — intimate, binaural, dry, nearly inaudible beyond 5m
- Beyond 5m: `SA_RealGirlCallout` — audible up to 40m, reverb send, air absorption rolloff

The contrast between the two attenuations creates the feeling that you have to physically
get close to her to hear clearly, which reinforces the game's tension loop.

---

## Blueprint Wiring Checklist

- [ ] Assign `SA_WitchWhisper` to `UWitchAudioComponent::WhisperAttenuation` in BP_WitchCharacter
- [ ] Assign `SA_WitchChase` to `UWitchAudioComponent::ChaseAttenuation` in BP_WitchCharacter
- [ ] Assign `SA_RealGirlWhisper` to `URealGirlAudioComponent::WhisperAttenuation` in BP_RealGirlCharacter
- [ ] Assign `SA_RealGirlCallout` to `URealGirlAudioComponent::CalloutAttenuation` in BP_RealGirlCharacter
- [ ] Assign `FindHerMasterMix` to `UFindHerAudioManager::MasterMix`
- [ ] Place `Audio Volume` actor in main alleyway level with `REV_SmallAlley`
- [ ] Set Project Settings → Spatialization Plugin to Binauralizer
- [ ] Test with headphones: witch directional audio, real girl whisper range
