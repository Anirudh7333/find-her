# QA Guide — Find Her

---

## Phase 1 — Internal QA Sprint (Weeks 1–2)

**Team:** Developer + 1–2 close testers who know the design intent.
**Goal:** Catch crashes, softlocks, and broken progression before external players touch it.

### Day 1–3: Smoke Test

Run through each level start-to-finish without using any advanced mechanics. If anything prevents completion, stop and fix before continuing.

Checklist:
- [ ] Main menu loads, all buttons respond
- [ ] New game → Level 1 loads without black screen hang
- [ ] Player can move, chase begins
- [ ] At least one witch accused (right or wrong)
- [ ] Level 1 completes (either game over or advance to Level 2)
- [ ] Levels 2–5 each reachable and completable
- [ ] All 3 endings reachable (Good, Bittersweet, Dark)
- [ ] Game exits cleanly from main menu

### Day 4–7: Feature Pass

One feature per session. Use the play tester checklist below.

### Day 8–10: Regression Pass

After each bug fix, retest the affected level and any levels that share the fixed system.

---

## Phase 2 — External Playtesting (Weeks 3–4)

**Recruiting:** 10–20 players. Mix of:
- 5 players: action/horror game fans with no prior knowledge
- 5 players: puzzle/mystery game players
- 3–5 players: non-gamers or casual players (accessibility test)
- 2 players: speedrunners / completionists

**Format:** 90-minute session, think-aloud protocol encouraged. Observer takes notes. Do NOT hint or assist.

**Questions after session:**
1. At what moment did you understand the core mechanic?
2. Was there a point where you felt the difficulty spiked unfairly?
3. Did you notice the differences between witches and the real girl?
4. Which ending did you reach, and did it feel earned?
5. On a scale of 1–10: Tension (target 8+), Clarity (target 7+), Satisfaction (target 7+).

---

## Play Tester Checklist

### Core Mechanics

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Start chase in each level | Witch activates correctly | |
| Walk within accusation range | Accusation widget appears | |
| Accuse correct girl (real girl) | Win cutscene plays | |
| Accuse wrong girl (witch) | Wrong-girl cutscene, game over | |
| Get caught by witch (walked into) | Caught state triggers, counter increments | |
| Get caught 6× | Dark ending (TooManyMistakes) | |
| Collect all 5 clues in Level 1 | All flashbacks trigger | |
| Timer expires in Level 5 | Dark ending (TimedOut) | |
| Reach 80%+ accuracy, 80%+ clues, ≤2 caught | Good ending | |

### Level 2 — Night Market

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Stand near 4+ CrowdNPCs | Blend state activates | |
| Witch approaches while blended | Detection multiplier reduces (near-miss) | |
| Chase-witch nearby | Blend breaks | |
| Lantern lighting change at zone transitions | Visual shift noticeable | |

### Level 3 — Rainy Rooftops

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Lightning strikes at 5s interval in Zone C | Strike plays | |
| Witch ghost afterimage visible post-strike | 1.8s fade visible | |
| Walk on metal grating (wet) | Speed/friction reduced | |
| Return to dry surface for 1.2s | Normal movement restores | |

### Level 4 — Abandoned Subway

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Flashlight turns on | Spotlight follows camera | |
| Battery drains over time | HUD indicator drops | |
| Near "SubwayLamp" tag actor | Exposure compensation | |
| Witch speaks (echo) | Echo audible vs real girl (no echo) | |
| Mark real girl by voice | OnMarkResult correct=true fires | |

### Level 5 — Fog District

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Fog density increases over time | Visible thickening | |
| Near Queen (Phase 1) | No tells shown by Queen | |
| Queen auto-reveals at 10 minutes | Phase 2 transition | |
| Player within 4m of Queen | Phase 3 triggers | |
| Phase 3: witches converge on Zone E | Convergence circle visible | |

### Cinematics

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Game start | Opening cinematic plays (≈90s) | |
| Skip input during cinematic | Cinematic ends, game starts | |
| Clue collected (Level 1) | Flashback triggers within 2.5s | |
| Wrong girl accused | Wrong-girl cutscene plays | |
| Good ending triggered | Reunion cutscene plays | |
| All cinematic grades display | Nostalgic/Dream/Horror/Reunion visible | |

### UI / Settings

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Change graphics preset Low → High | CVars apply, visual change visible | |
| Toggle subtitles on/off | Subtitle bar appears/hides | |
| Switch language to Japanese | All UI text changes | |
| Remap a key | Remapped key works in gameplay | |
| Quit to menu mid-level | Level unloads cleanly, menu loads | |

### Performance

| Test | Expected | Pass/Fail |
|------|----------|-----------|
| Night Market (dense crowd) | ≥ 60 FPS on High preset RTX 3070 | |
| Subway darkness (flashlight) | ≥ 60 FPS | |
| Fog District Phase 3 | ≥ 55 FPS (dense fog + particles) | |
| Steam Deck: all levels | ≥ 40 FPS on Low preset | |

---

## Bug Severity Matrix

| Severity | Definition | Target Fix Time |
|----------|------------|----------------|
| S1 Blocker | Crash, softlock, progression blocked | Fix before any external testing |
| S2 Critical | Mechanic broken, wrong ending triggers, audio silent | Fix within 24h |
| S3 Major | Visual glitch visible in normal play, subtitle mismatch, FPS < target | Fix before launch |
| S4 Minor | Cosmetic pop, minor clipping, text overflow in one language | Fix in day-one patch |
| S5 Polish | Preference-level, animation polish, feel tweaks | Post-launch if time permits |

---

## Known Risk Areas

- **CrowdBlendComponent SphereOverlap**: polling 0.25s — could miss fast-entering crowd in tight alleys. Widen radius by 20% if missed activations reported.
- **AudioNavigationComponent confidence threshold (4s)**: may feel too long for players expecting instant feedback. Tune to 2.5–3s if external testers consistently miss subway marks.
- **WrongGirl crack material**: M_WitchFace_Reveal requires MPC_CinematicEffects to be present in level. Verify in all levels that use accusation widget.
- **Localization clipping**: Japanese and German text is typically 20–40% longer. Test all UI panels at 130% text scale to pre-empt overflow.
- **Steam Deck t.MaxFPS=40**: confirm VRR/frame pacing doesn't cause judder on physical device. Test on actual hardware, not emulation.
