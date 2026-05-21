# Find Her — MetaSounds Design: MS_MusicMaster

## Overview

`MS_MusicMaster` is a single MetaSound Source asset that hosts all four music stems
and is controlled entirely via float/bool/trigger parameters from `UAdaptiveMusicComponent`.
One AudioComponent plays this asset on loop; no stem switching or crossfade scripting needed.

---

## Parameters (Input Interface)

| Parameter Name   | Type    | Default | Set by AdaptiveMusicComponent                     |
|------------------|---------|---------|---------------------------------------------------|
| `TensionLevel`   | Float   | 0.0     | 0→1 based on nearest witch distance 60m→25m       |
| `ChaseLevel`     | Float   | 0.0     | 0→1 based on nearest witch distance 25m→8m        |
| `MusicEnabled`   | Bool    | true    | False during caught state, mute all               |
| `ReunionTrigger` | Trigger | —       | Fired once on correct accusation                  |

---

## Stem Files (assign in MS_MusicMaster asset)

| Stem             | File (import to Content/Audio/Music/) | Loop | Description                        |
|------------------|---------------------------------------|------|------------------------------------|
| Ambient          | MUS_Ambient_City.wav                  | Yes  | Base layer — always audible        |
| Tension          | MUS_Tension_Build.wav                 | Yes  | Strings/dissonance — fades in      |
| Chase            | MUS_Chase_Full.wav                    | Yes  | Full percussion + motif peak       |
| Reunion          | MUS_Reunion_Emotional.wav             | No   | One-shot on correct ending         |

All stems must be the same BPM and length so they stay in phase when layered.
Recommended: 2-minute loops, 120 BPM or free-time ambient, 48kHz 24-bit stereo WAV.

---

## Node Graph — Step by Step

Build this graph in the MetaSound editor (UE5 → Content Browser → right-click → MetaSound Source).

### Step 1 — Add Input Nodes

In the Inputs panel (left side of graph), add:

```
Input: TensionLevel   Type: Float   Default: 0.0
Input: ChaseLevel     Type: Float   Default: 0.0
Input: MusicEnabled   Type: Bool    Default: true
Input: ReunionTrigger Type: Trigger
```

Drag each onto the graph canvas. They appear as green nodes with one output pin.

---

### Step 2 — Wave Player Nodes (4 total)

Add 4 × `WavePlayer` nodes (right-click canvas → Search "Wave Player"):

```
WavePlayer_Ambient   → assign MUS_Ambient_City.wav   → Loop: ON
WavePlayer_Tension   → assign MUS_Tension_Build.wav  → Loop: ON
WavePlayer_Chase     → assign MUS_Chase_Full.wav     → Loop: ON
WavePlayer_Reunion   → assign MUS_Reunion_Emotional.wav → Loop: OFF
```

Each WavePlayer has an `Audio` (mono/stereo audio) output and a `Play` trigger input.

Wire `On Play` (the MetaSound graph's start node) → `Play` pin on all 4 WavePlayers.
This starts all stems simultaneously so they stay in sync.

---

### Step 3 — Amplitude (Volume) Control Per Stem

For each stem add a `Gain` node (Search: "Gain" or "Multiply"):

```
Gain_Ambient   — AudioIn ← WavePlayer_Ambient.Audio
Gain_Tension   — AudioIn ← WavePlayer_Tension.Audio
Gain_Chase     — AudioIn ← WavePlayer_Chase.Audio
Gain_Reunion   — AudioIn ← WavePlayer_Reunion.Audio
```

The `Gain` pin (float) controls volume 0→1. Wire as follows:

#### Ambient gain
```
Gain_Ambient.Gain ← [constant: 1.0]
(Always full volume — it is the base layer)
```

#### Tension gain
```
Gain_Tension.Gain ← TensionLevel (direct from Input node)
(TensionLevel 0→1 drives volume 0→1)
```

#### Chase gain
```
Gain_Chase.Gain ← ChaseLevel (direct from Input node)
```

#### Reunion gain — needs a latch
Add a `Bool To Float` node:
```
BoolToFloat_Reunion.Bool ← false (will be set by trigger latch below)
Gain_Reunion.Gain ← BoolToFloat_Reunion.Float   (outputs 0.0 or 1.0)
```

Add a `Trigger Latch` node:
```
TriggerLatch_Reunion.Set   ← ReunionTrigger (Input)
TriggerLatch_Reunion.Reset ← On Finished (MetaSound graph end)
TriggerLatch_Reunion.Value → BoolToFloat_Reunion.Bool
```

This makes the Reunion stem play exactly once and hold at full volume after trigger fires.

---

### Step 4 — MusicEnabled Gate

Add a `Bool To Float` node for the master mute:
```
BoolToFloat_Enable.Bool ← MusicEnabled (Input)
```

Add a `Gain` node after each stem's existing Gain:
```
Gate_Ambient.Gain ← BoolToFloat_Enable.Float
Gate_Tension.Gain ← BoolToFloat_Enable.Float
Gate_Chase.Gain   ← BoolToFloat_Enable.Float
Gate_Reunion.Gain ← BoolToFloat_Enable.Float
```

Chain: WavePlayer → Gain (volume) → Gain (gate) → Mixer

---

### Step 5 — Mix All Stems

Add a `Stereo Mixer` node (Search: "Mixer" → "Audio Mixer"):
```
Input 0 ← Gate_Ambient.Audio
Input 1 ← Gate_Tension.Audio
Input 2 ← Gate_Chase.Audio
Input 3 ← Gate_Reunion.Audio
```

Set Mixer Gain = 0.85 (prevents clipping when multiple stems peak simultaneously).

Wire `Mixer.Out` → `Output: Out Left` and `Output: Out Right`
(These are the MetaSound graph's audio outputs — the pink nodes on the right edge.)

---

### Step 6 — Smoothing (Optional but Recommended)

`TensionLevel` and `ChaseLevel` are already interpolated in `UAdaptiveMusicComponent`
(`ParameterInterpSpeed = 1.5`). The MetaSound receives pre-smoothed values, so no
additional smoothing nodes are required inside the graph.

If you want extra lag inside MetaSound:
- Add a `One Pole LP Filter` node between `TensionLevel` input and `Gain_Tension.Gain`
- Set CutoffFrequency to 0.5 Hz for ~2 second lag

---

## Final Graph Summary (Node List)

```
[On Play] ─────────────────────────────────────────────────┐
                                                            ▼
[Input: TensionLevel]  ──────────────────────► [Gain_Tension.Gain]
[Input: ChaseLevel]    ──────────────────────► [Gain_Chase.Gain]
[Input: MusicEnabled]  → [BoolToFloat_Enable] → [Gate_*.Gain ×4]
[Input: ReunionTrigger] → [TriggerLatch] → [BoolToFloat_Reunion] → [Gain_Reunion.Gain]

[WavePlayer_Ambient]  → [Gain_Ambient]  → [Gate_Ambient]  ─┐
[WavePlayer_Tension]  → [Gain_Tension]  → [Gate_Tension]  ─┤
[WavePlayer_Chase]    → [Gain_Chase]    → [Gate_Chase]    ─┤→ [Stereo Mixer] → [Out L/R]
[WavePlayer_Reunion]  → [Gain_Reunion]  → [Gate_Reunion]  ─┘
```

---

## UE5 Editor Setup Checklist

- [ ] Create asset: `Content/Audio/Music/MS_MusicMaster` (MetaSound Source)
- [ ] Import 4 WAV stems to `Content/Audio/Music/`
- [ ] Build node graph per steps 1–6 above
- [ ] Set `Quality` = High, `Sample Rate` = 48000 in MetaSound Settings
- [ ] Assign `MS_MusicMaster` to `UFindHerAudioManager::MusicMetaSound` UPROPERTY in BP
- [ ] Assign `SC_Music` Sound Class so volume is routed through mixer
- [ ] Test: Play PIE → `AdaptiveMusicComponent` tick → watch TensionLevel parameter
  change in MetaSound debugger (Window → MetaSound Debugger while PIE running)

---

## Music Sourcing Notes

### Free Sources (loop-friendly)
- **Pixabay Music** — search "dark ambient city", "tension strings", "chase action"
  Filter: License = Pixabay (free commercial use)
- **Free Music Archive** — filter by CC0 or CC-BY
  Search: "ambient urban night", "suspense underscore"
- **OpenGameArt.org** — search tag "horror ambient"

### Paid (if budget allows)
- **Epidemic Sound** — "Dark City", "Tense Waiting", "Chase Scene" playlists
- **Artlist.io** — perpetual license, "Cinematic Horror" collection

### Loop Points
All stems need clean loop points (seamless). In Audacity or Adobe Audition:
1. Find a zero-crossing near the end
2. Set loop region: from 0 to that point
3. Export as 48kHz 24-bit WAV mono or stereo

---

## Sound Class Routing

```
SC_Master
  └── SC_Music         (MusicVolume setting drives this)
        └── MS_MusicMaster plays here
  └── SC_Ambient       (not MetaSound — city ambience loop)
  └── SC_SFX
  └── SC_Dialogue
        ├── SC_RealGirlDialogue
        └── SC_WitchDialogue
```

Assign Sound Class in MS_MusicMaster asset Details panel → Sound Class = `SC_Music`.
