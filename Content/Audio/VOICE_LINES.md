# Find Her — Complete Voice Lines Script
## 30 Real Girl Lines + 20 Witch Lines

All lines recorded using ElevenLabs (commercial license required for game release).
Or hire on Voices.com / Fiverr (specify "whispered, scared, intimate" for real girl;
"flat, overly calm, subtly wrong" for witches).

---

## ElevenLabs Recording Specs

### Real Girl — Voice Profile
```
Character: Young woman, late 20s, educated, terrified but trying to stay composed
Voice Style: Whispered urgency, occasional trembling, genuine fear
ElevenLabs:
  Voice model: "Rachel" or "Charlotte" (closest to intimate whisper)
  Stability: 0.45  (allow natural variation — fear sounds different each time)
  Similarity Boost: 0.72
  Style Exaggeration: 0.35
  Speaking Rate: 0.90  (slightly slower than normal — deliberate, scared)
  In-editor: Import → apply -3dB, 400Hz high-pass (remove rumble)
  Add subtle room reverb in UE5 (Reverb send 15% to REV_SmallAlley)
```

### Witches — Voice Profile
```
Character: Same woman, but wrong. Every line is just slightly off.
Voice Style: Flat. Even. No fear. Mimicry without understanding.
ElevenLabs:
  Voice model: Same as real girl (critical — same base voice)
  Stability: 0.90  (very stable — no natural variation = uncanny)
  Similarity Boost: 0.95
  Style Exaggeration: 0.05  (minimal — removes all emotion)
  Speaking Rate: 0.95  (almost normal but measured)
  In-editor: Apply pitch shift -2 semitones (subtle, adds unease)
  Add tight echo 48ms (barely perceptible — the "voice echo" tell)
```

---

## REAL GIRL — 30 Lines

### Category A: Proximity Whispers (player within 5m)
*UE5 asset prefix: DIA_Girl_Prox_*

```
DIA_Girl_Prox_01
"You're close. Don't look at me directly. They'll know."
[Whispered, barely above breath. Eyes downcast delivery.]

DIA_Girl_Prox_02
"Keep walking. I'll follow when it's safe."
[Hushed urgency. Slight catch in voice.]

DIA_Girl_Prox_03
"It's me. I promise. Listen to my voice — there's no echo."
[Self-aware. She knows the tells. Desperate for you to listen carefully.]

DIA_Girl_Prox_04
"I've been hiding here so long. I thought no one would come."
[Exhaustion, relief bleeding through the fear.]

DIA_Girl_Prox_05
"Don't touch me yet. They're watching."
[Quick, urgent. A warning not an insult.]

DIA_Girl_Prox_06
"The pendant. Do you see it? Around my neck. Silver. Crescent."
[She's giving you a clue. Very deliberate. She's thought about this.]

DIA_Girl_Prox_07
"My hands are shaking. Sorry. I'm so scared."
[Vulnerable. A small honest admission.]

DIA_Girl_Prox_08
"You smell different from them. Warmer. Human."
[Strange thing to say. But she means it. The witches smell wrong.]

DIA_Girl_Prox_09
"Go. Come back when there are fewer of them."
[Protective — pushing you away to keep you safe.]

DIA_Girl_Prox_10
"I know you've been looking. Thank you for not giving up."
[Emotional. Said like someone who's been truly alone.]
```

### Category B: Danger Warnings (witch within 15m of real girl)
*UE5 asset prefix: DIA_Girl_Danger_*

```
DIA_Girl_Danger_01
"She's right behind you. Don't run."
[Barely a breath. Controlled panic.]

DIA_Girl_Danger_02
"Act normal. Walk. Please."
[Simple instruction. She's done this before.]

DIA_Girl_Danger_03
"Her voice is wrong — did you hear it? That slight delay?"
[The tell. She's pointing you toward the clue.]

DIA_Girl_Danger_04
"Don't look at her hands. Just... don't."
[A warning she won't explain. Something she's seen.]

DIA_Girl_Danger_05
"She doesn't blink right. Keep that in mind."
[Quiet dread. Eye flicker tell reference.]

DIA_Girl_Danger_06
"I can hear her echo from here. She is not me."
[Said with certainty. Almost relieved to say it out loud.]

DIA_Girl_Danger_07
"She's looking at you. Smile. Look ordinary."
[Coaching. Protective. She's been managing this longer than you have.]

DIA_Girl_Danger_08
"We have maybe ten seconds before she turns this way."
[Clock is ticking. Counts quietly in her head.]
```

### Category C: Hiding Encouragements (player is hiding nearby)
*UE5 asset prefix: DIA_Girl_Hide_*

```
DIA_Girl_Hide_01
"Smart. Stay quiet. They'll pass."
[Approving. She's relieved you chose to hide.]

DIA_Girl_Hide_02
"I can see the alley from here. One more passes and they'll give up."
[Information. She can see what you can't.]

DIA_Girl_Hide_03
"Breathe slow. They hear fast breathing."
[Practical. She's learned this the hard way.]

DIA_Girl_Hide_04
"I've hidden in places like this for three nights. You get used to it."
[Said without self-pity. But it's heartbreaking anyway.]

DIA_Girl_Hide_05
"The one in black — she's the worst. Very fast. Very patient."
[Warning about a specific witch. Gameplay hint.]

DIA_Girl_Hide_06
"Count to thirty. By thirty, they move on."
[She knows their patterns. Count with her.]

DIA_Girl_Hide_07
"You're doing well. Truly."
[Quiet, genuine. Said like someone who needed to hear it themselves once.]
```

### Category D: Recognition Dialogue (player has 3+ clues, within range)
*UE5 asset prefix: DIA_Girl_Recog_*

```
DIA_Girl_Recog_01
"You know me now, don't you? You've been paying attention."
[Relief. She sees it in how you move around her.]

DIA_Girl_Recog_02
"The mole. You saw it. Left side. Three millimeters. You're the one."
[The physical tell confirmed. Emotional weight.]

DIA_Girl_Recog_03
"I wear jasmine. Always have. Did it lead you here?"
[Wondering. Grateful. Like finding out a map actually worked.]

DIA_Girl_Recog_04
"My voice is clean. You noticed. I've been hoping someone would."
[The voice echo tell. She's aware of her own tell. It matters to her.]

DIA_Girl_Recog_05
"Find me. Not her. Not any of them. Me. Please."
[The heart of the game. Said plainly. No performance. Just need.]
```

---

## WITCH LINES — 20 Lines
*All lines are wrong versions of real girl lines. Same words, wrong soul.*

### Category A: Callout / Mimicry (Search state, imitating real girl)
*UE5 asset prefix: DIA_Witch_Call_*
*Note: Apply -2 semitone pitch shift and 48ms echo in SoundCue*

```
DIA_Witch_Call_01
"You are close. I am here."
[Correct information. Wrong music. No fear. States facts like a list.]

DIA_Witch_Call_02
"I have been waiting. You came."
[Missing the relief. A report, not a feeling.]

DIA_Witch_Call_03
"The pendant. Silver. Around my neck. See it?"
[Listing. The real girl describes it with weight. The witch catalogs it.]

DIA_Witch_Call_04
"I am scared. Come find me. I am scared."
[Repetition. The witch doesn't understand why people don't repeat themselves.]

DIA_Witch_Call_05
"My voice is different. No echo. Listen."
[Self-describing her own trait. Real people don't do this. Too on-the-nose.]

DIA_Witch_Call_06
"Do not look at my hands."
[The real girl says this to warn you about WITCHES. This witch says it for another reason.]

DIA_Witch_Call_07
"Stay. I am here. Do not leave."
[Commanding. Not pleading. The register is completely wrong.]

DIA_Witch_Call_08
"The jasmine is mine. I wear it. It belongs to me."
[Possessive. Brittle. The real girl says 'I wear jasmine' with ease. This witch claims it.]
```

### Category B: Search State
*UE5 asset prefix: DIA_Witch_Search_*

```
DIA_Witch_Search_01
"Where are you. I know you are near."
[Flat. Declarative. No question mark in the delivery.]

DIA_Witch_Search_02
"I can hear your heartbeat. Come out."
[She can't, but she says it anyway. An attempt at intimacy.]

DIA_Witch_Search_03
"Why are you hiding. There is no reason."
[Doesn't understand fear. Genuine puzzlement.]

DIA_Witch_Search_04
"I will find you. It is only a matter of time."
[Stated as fact. Not a threat. A schedule.]

DIA_Witch_Search_05
"Show yourself. I mean no harm."
[Too formal. People in alleyways don't talk like this.]

DIA_Witch_Search_06
"Come to me. It is safe now."
[Said regardless of whether it's true.]

DIA_Witch_Search_07
"You cannot hide from all of us."
[Reveals plurality. A mistake. The real girl would never say this.]
```

### Category C: Chase State
*UE5 asset prefix: DIA_Witch_Chase_*

```
DIA_Witch_Chase_01
"Stop. Stop running."
[No heat. No desperation. Just instruction.]

DIA_Witch_Chase_02
"You are fast. I am also fast."
[Oddly clinical. Like narrating a footrace.]

DIA_Witch_Chase_03
"Do not make this difficult."
[Corporate language. No authenticity.]

DIA_Witch_Chase_04
"Stay. Stay. Stay."
[Repetition reveals the loop. Uncanny.]

DIA_Witch_Chase_05
"I only want to help you."
[Said while chasing. The paradox doesn't register for her at all.]
```

---

## Production Notes

### Recording Order
Record real girl first → then process witches from same session with settings changes.
This ensures vocal consistency even if using different takes.

### File Format
- Sample rate: 48000 Hz (UE5 standard for spatial audio)
- Bit depth: 24-bit
- Channels: Mono (spatialization applied by UE5 attenuation)
- Format: WAV (import → UE5 compresses to ADPCM or Opus)

### UE5 Import Settings
```
For all dialogue:
  Compression: ADPCM
  Quality: 100
  Sound Class: SC_Dialogue → SC_RealGirlDialogue or SC_WitchDialogue
  Attenuation: None at import (assigned per DialogueComponent)
```

### SoundCue Setup (per line)
```
For real girl lines: Direct WavePlayer → Output (no processing in cue)
  Room reverb added via ReverbEffect on listener or Reverb Send on AudioComponent

For witch lines: WavePlayer → Modulator (Pitch min/max: 0.887) → Output
  The modulator applies the -2 semitone shift (0.887 = 2^(-2/12))
  The 48ms echo: Add a second WavePlayer node delayed by 48ms at 0.25 volume
```

---

## Fiverr / Voices.com Brief

```
PROJECT: Find Her (indie mystery game)
CHARACTER: Young woman (2 versions)

VERSION 1 — "The Real Girl"
- Tone: Terrified but composed. Whispered throughout.
- Think: "Someone hiding from danger who has to stay very quiet"
- Emotion: Genuine fear, occasional desperate hope, exhaustion
- Delivery: Every word chosen carefully. Slow, deliberate.
- Reference: Horror film protagonist hiding in a closet scene

VERSION 2 — "The Witch" (same actor, different direction)
- Tone: Flat. Even. Emotionally hollow.
- Think: "Someone reading the emotional script without understanding it"
- Emotion: None. Remove all peaks and valleys. Every line same volume, same pace.
- Delivery: Measured, clinical, slightly too slow
- Reference: Voice synthesis AI trying to imitate human speech patterns
- Technical: Apply -2 semitone pitch shift in post if possible

DELIVERY: WAV 48kHz 24-bit, mono, no music/SFX, -18 LUFS integrated loudness
RATE: Suggest 30 lines Real Girl + 20 lines Witch = 50 lines total
```
