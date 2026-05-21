# Level 5 — Fog-Covered Final District
## MAP_FogDistrict | 8 Witches + Witch Queen | AFogManager + AWitchQueenController

**Atmosphere:** The city at the edge of reality. Silent Hill geometry — familiar streets made wrong.
**Time of day:** Pre-dawn. That specific hour where nothing makes sense.
**Weather:** Supernatural fog. Not meteorological — the city is sick with something.
**Tone shift:** This is not a chase. This is a reckoning.
**Difficulty:** The hardest level. All learned skills required simultaneously.

---

## Zone Layout (Top-Down)

```
┌─────────────────────────────────────────────────────────────────┐
│  ZONE F: The Origin Point — where it started                    │
│  [Real Girl final position]  [Queen's Throne — abandoned store] │
│   Empty street, white fog, two figures, one choice              │
├──────────────────┬──────────────────────────────────────────────┤
│  ZONE D          │                  ZONE E                      │
│  The Hotel       │           The Plaza                          │
│  [Queen Phase 2] │   [Open square — fog convergence point]      │
│  Witches cluster │   [W5, W6, W7, W8 roam freely here]          │
├──────────┬───────┴──────────────────────────────────────────────┤
│  ZONE B  │               ZONE C                                 │
│  Alleys  │     The Shopping District (burned)                   │
│  [W2,W3] │   [Fog is thickest here — navigation challenge]      │
├──────────┴──────────────────────────┬───────────────────────────┤
│         ZONE A: Entry               │  ZONE G: Fog Observatory  │
│   [Player spawn, Level 1 callback]  │  [Witch Queen Phase 1]    │
│   Recognizable street, now wrong    │  [She's up here, watching]│
└─────────────────────────────────────┴───────────────────────────┘
Scale: each zone ≈ 60m × 60m
```

---

## Zone Details

### Zone A — Entry (Player Spawn)
**The callback:** This is a recognizable street from Level 1. The same alley geometry.
But the lanterns from Level 2 are here too — unlit, wrong, out of place.
The neon signs are there. But none of them display words.
The city is remembering itself wrongly.

**Gameplay:** Opening beats, fog introduction.
- Fog at spawn: BaseFogDensity (0.025) — player can see ~30m
- W1 and W2 patrol here (easiest two — let players reacclimate)
- Intuition Mode prompt appears ("You've been here before. Focus.")
- IntuitionModeComponent: when activated, briefly clearer fog (FogManager::TriggerIntuitionPulse)
- One of 5 Level 5 clues is directly on the ground at spawn — a photograph

**W1 (Zone A):** Tell: wrong blink timing. Speed: 220. Easy.
**W2 (Zone A-B border):** Tell: no shadow. Speed: 235. Medium.

### Zone G — Fog Observatory (Witch Queen Phase 1)
**Function:** The Witch Queen is visible from here — on an elevated structure.
She appears to be watching the city. She's too still. She looks down at the player.
But she makes no move — she's disguised, doing what real girls do (standing, watching, waiting).

**Design intent:** Players who look up see a woman on the observation deck.
Is she the real girl? She looks right. She shows no tells. She's perfectly still.
The meta-tell: real people don't stand perfectly still watching strangers below.
But players won't know that yet. They'll be drawn up here eventually.

Queen Phase 1 behavior:
- She's on the observation deck. Not moving.
- If approached: she turns, makes eye contact, smiles slightly, says nothing.
- No witch dialogue plays. No tells activate. She's silent.
- Players who approach within 50m trigger the "proximity reveal" check in WitchQueenController.

### Zone B — Alleys
**Function:** Dense maze of fog, tight spaces, pure disorientation.
**Fog density:** 0.04 here — higher than Zone A. Visibility ~15m.
**Hiding:** Standard dumpster/niche hiding from HidingComponent — these work normally.
**W3 (Zone B):** Tell: voice echo. She calls out from alleys. Direction is hard to track.
**W4 (Zone B):** Tell: footsteps don't match stride (audio discrepancy). Speed: 260.

Zone B contains Clue 2 (Object): A familiar item — something the player "remembers" from the opening cinematic. The bracelet she was wearing.

### Zone C — Burned Shopping District
**The fog is thickest here: 0.055.** Visibility ~8m.
Burned storefronts, ash on the ground, no light sources.
The fog itself seems to have weight here — players feel slower (it's visual; movement isn't actually changed).
IntuitionMode is the only tool that helps in Zone C.

**W5, W6 (Zone C):** No specific tells — in this fog, tells aren't visible. Players must use:
- Footstep sounds (directional audio)
- Breathing (SFX_Witch_Whisper_Loop is louder here — post-process reverb)
- The UAudioNavigationComponent if player acquired it (carries from Level 4 — see note)

**Note on progression:** AudioNavigationComponent persists to Level 5.
Players who mastered Level 4 can identify witches by voice echo in Level 5 fog.
Players who didn't: they're navigating on partial information. Intended.

Zone C contains Clue 3 (Memory): Flashback_02 — the perfume flashback. Triggered by finding a perfume bottle on a burned counter.

### Zone D — The Hotel (Queen Phase 2)
**Queen Phase 2 triggers here.**
If player reaches Zone D: they've likely identified 3+ witches → QueenController.RevealThreshold met.
OR: 8 minutes elapsed → auto-reveal.

The Queen descends from Zone G to Zone D — she enters through the hotel doors.
Phase 2 cutscene (in-engine, not a full Sequencer sequence):
- Screen desaturates slightly (Horror post-process at 30% blend)
- She turns to face the player directly for the first time
- DIA_Queen_Reveal_01: "You're still looking. After everything."
  (Voice: same as real girl voice, but with echo. She's revealing she was always mimicking.)

**Zone D gameplay:**
- Fog: 0.06 (dense, threatening)
- Queen moves faster now (RevealedSpeedMultiplier = 1.35×)
- She doesn't chase — she intercepts. She knows where the real girl is.
- She'll position herself between player and Zone F.

**W7, W8 (Zone D):** Both in Phase 2 behavior — faster, more aggressive.
One is the "fake leader" — she points toward Zone F (giving the player a false direction).

Zone D contains Clue 4 (Audio): Hotel lobby intercom — her voice over a broadcast, clean.

### Zone E — The Plaza (Convergence)
**When Queen reaches Phase 3:** All 8 witches converge on this plaza.
The Queen stops moving. The 8 women arrange themselves in a circle in the fog.
They stand still. Waiting.

**Phase 3 visual:**
- Fog: 0.10 — maximum. Visibility ~4m.
- Through the fog: 8 identical women, barely visible, surrounding the player.
- The sound: 8 women humming the same note (VO_Witch_Hum — single choral loop)
- This is the moment of maximum dread.

**Mechanical out:**
The circle has gaps. Players can run through and reach Zone F.
But if they touch a witch while passing: caught.
IntuitionMode shows which gaps are safe for 4 seconds (fog clears locally).
Without Intuition: run and hope.

### Zone F — The Origin Point (Final)
**Reach here by passing through Zone E's circle.**
**This is where it started — revealed in the final moments.**

The fog here is the lightest in Level 5: 0.01 (almost clear).
The supernatural fog recedes at this specific location.
It's just a street. Late at night. Like Level 1, before any of it happened.

The real girl is here. She's standing in the middle of the street.
She's looking at you.

**No witches in Zone F.** The Queen stopped them at Zone E.
This is between you and her.

DIA_Girl_Recog_05: "Find me. Not her. Not any of them. Me. Please."
Then: AccusationWidget appears. One choice. One figure. No other options.
This is the final accusation.

The EndingManager calculates the ending based on all accumulated data.
UCinematicManager plays the corresponding ending cutscene.

---

## Witch Queen — Level 5 Encounter Design

**Phase 1 (Disguised, 0-8 minutes or until RevealThreshold):**
- Location: Zone G observation deck
- Behavior: STATIC. Doesn't patrol. Watches.
- Tell: None visible. That IS the tell.
- She won't approach or chase.
- Design note: Some players will avoid her entirely. Some will be drawn up.
  Either is valid — she reveals herself eventually.

**Phase 2 (Revealed, until real girl found):**
- Location: Zone D → intercept position between player and Zone F
- Speed: 350 (fastest character in the game)
- She speaks: DIA_Queen_Reveal lines (3 lines only — she's not verbose)
- She doesn't shout. She doesn't run at the player directly.
  She walks. Confidently. She knows the fog works for her.
- New mechanic: she can cause localized fog spikes (FogManager gets queen proximity data)
  When she's near: visibility drops from 15m → 8m temporarily

**Phase 3 (Commanding — triggered by finding real girl, or by timer):**
- Location: Zone E (static)
- The circle is her final move.
- She's not hunting. She's orchestrating.

---

## 5 Level Clues

| # | Type   | Location                         | Reveals                      |
|---|--------|----------------------------------|------------------------------|
| 1 | Photo  | Zone A — on ground at spawn      | Her, in fog, this street     |
| 2 | Object | Zone B — bracelet on ground      | Identical to Opening cinematic|
| 3 | Memory | Zone C — perfume bottle          | Flashback_02                 |
| 4 | Audio  | Zone D — hotel intercom          | Clean voice broadcast        |
| 5 | Object | Zone F — necklace on ground      | The pendant. Right where she is|

Clue 5 is placed at Zone F deliberately — it's the last confirmation before the final accusation. The pendant is on the ground. The real girl's hand is at her throat where it should be. She lost it running. It's here now. You followed it home.

---

## Three Endings — Cinematic Integration

After AccusationWidget confirms the final accusation, UCinematicManager plays one of:

**Good Ending:** SEQ_Ending_Good (see ENDINGS.md)
**Bittersweet Ending:** SEQ_Ending_Bittersweet
**Dark Ending:** SEQ_Ending_Dark

EndingManager::CalculateEnding() → selects correct sequence.

---

## Fog District Atmosphere Reference

**Silent Hill (1999, 2003):**
The fog is not a technical limitation. It's the world's illness.
Use it the same way: the fog is wrong. It feels aware.
Do NOT over-explain. Players should feel unease they can't articulate.

**Key visual language:**
- Objects appear and disappear from fog as player approaches. Normal for fog. But timed wrong.
- Shadows that exist without light sources (MPC_Fog "GhostShadow" parameter → witch material edge)
- Fog moves slightly toward the player. Imperceptible. Just feels wrong.
  Implement: wind emitter near player subtly pointed inward (very low force)
