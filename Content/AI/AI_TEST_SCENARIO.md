# Find Her — AI Test Scenario
## 4 Witches Hunt in Downtown District
## Level: L_Downtown_01 | Start Time: 10:00pm

---

## Test Objective

Verify that 4 witches coordinate correctly to hunt the player through Zone B
(Main Street) and Zone C (Back Alleys), demonstrating:

- Patrol → Search → Chase state transitions
- Coordinator role assignment (1 Chaser, 2 Flankers, 1 Rooftop)
- Night speed boost active (10pm = IsNightTime())
- Detection meter builds when player is visible, decays when hiding
- Catch sequence triggers on contact within 2m
- Real Girl stays hidden and whispers occasionally

---

## Setup Checklist

### Actors to place in L_Downtown_01:

**Witch 1 (EyeFlicker)** — Zone B, Food stall cluster
```
Actor: BP_Witch_EyeFlicker
AI Controller: AWitchAIController
Patrol Spline: SP_ZoneB_FoodAlley
BB PatrolSplineActor: → SP_ZoneB_FoodAlley
Actor Tag: "Witch"
```

**Witch 2 (ShadowGlitch)** — Zone C, Alley junction
```
Actor: BP_Witch_ShadowGlitch
Patrol Spline: SP_ZoneC_Alley_01
Actor Tag: "Witch"
```

**Witch 5 (HairSmoke)** — Zone B, Alley mouth
```
Actor: BP_Witch_HairSmoke
Patrol Spline: SP_ZoneB_Main_East
Actor Tag: "Witch"
```

**Witch 6 (FingerElongate)** — Zone B, Window shopping
```
Actor: BP_Witch_FingerElongate
Patrol Spline: SP_ZoneB_Main_West
Actor Tag: "Witch"
```

**Real Girl (Variant 0)** — Zone C, Alley dead-end
```
Actor: BP_RealGirl
AI Controller: ARealGirlAIController
Hiding Spots: place BP_HidingSpotActor at 3 locations in Zone C
Actor Tag: (none — she's not tagged as "Witch")
```

**Player Start** — Zone A, transit plaza

**BP_EnvironmentManager** — persistent, DayNightCycle StartHour=22, WeatherSystem bAutoProgress=true

**WitchCoordinator** — add UWitchCoordinator component to BP_FindHerGameState

**Detection Meter** — add WBP_DetectionMeter to player HUD Blueprint (WBP_PlayerHUD)

---

## Wiring in Level Blueprint

```blueprint
BeginPlay:

1. Get all witches:
   WitchActors = GetAllActorsWithTag("Witch")

2. Create crowd NPCs via CrowdManager (target 20 for test)

3. Register WitchCoordinator:
   Coordinator = GameState.FindComponentByClass(WitchCoordinator)
   For each WitchActor: Coordinator.RegisterWitch(WitchActor)  [done in OnPossess too]

4. Bind detection meter to player:
   PlayerPawn = GetPlayerCharacter(0)
   DetectionComp = PlayerPawn.FindComponentByClass(DetectionComponent)
   HUD.GetWidget(WBP_DetectionMeter).BindToDetectionComponent(DetectionComp)

5. Set weather to HeavyRain after 30s (for dramatic test):
   Delay(30) → BP_EnvironmentManager.WeatherSystem.SetWeather(HeavyRain, 8.0)
```

---

## Expected AI Behavior Sequence

### T+0:00 — Game Start
- All 4 witches patrol their assigned spline paths
- Real girl walks to nearest hiding spot (Zone C dead-end)
- Detection meter: hidden
- Night mode: active (10pm), all witches at 120% speed

### T+0:20 — Player Enters Zone B (Main Street)
- Witch 1 (near food stall) is within 60m night sight range
- Witch 1's DetectionLevel begins building: visible player, no cover
- Detection meter: appears (amber) at 0.30 exposure
- Witch 1 transitions: Patrol → Search

### T+0:25 — Player Sprints Away
- Hearing system: footsteps within 15m (Witch 5 hears player)
- Witch 5: Search state (heard, not seen yet)
- Detection meter: pulses amber as Witch 1 builds to 0.60
- Player enters crowd NPC cluster: hiding modifier -70%
- Detection rate drops: 0.40 → 0.15 per second

### T+0:30 — Player Breaks Into Open
- Witch 1 achieves DetectionLevel = 1.0: CHASE state
- WitchCoordinator.UpdatePlayerLocation() called
- Role assignment:
  - Witch 1 → Chaser (closest, has sight)
  - Witch 5 → FlankerLeft
  - Witch 6 → FlankerRight
  - Witch 2 → Rooftop
- Detection meter: red, pulsing
- Witch 2 runs to Zone C alley → BTTask_WitchClimb fires at fire escape
- Player sees 3 witches converging from different angles

### T+0:45 — Player Hides Behind Dumpster (Zone C)
- Hiding modifier: -100% (EHidingSpotType::Dumpster)
- Witch 1 loses LOS: bCanSeePlayer = false
- TimeSinceLoS begins counting
- Detection meter: slowly decays (0.25 per second)
- Witches enter Search state: converge on LastKnownPlayerLocation
- Wait 15s in search before timeout

### T+1:00 — Player Stays Hidden
- SearchTimeout (15s) reached: witches return to Patrol
- WitchCoordinator.ClearPlayerLocation()
- Detection meter: fully decays to 0, hidden
- Real Girl: still at dead-end, ScaredIdle state
- After ~30s CallOutInterval: RealGirl transitions to CallOut
  - BTTask_RealGirlCallOut fires whisper sound
  - If player is within 8m: audio clue heard!

### T+1:30 — Player Approaches Real Girl
- Real Girl: ScaredIdle → if bPlayerHasClues: Recognize state
- Plays M_RealGirl_ReachOut montage
- GameMode.OnPlayerFoundRealGirl() triggers win condition
- If bPlayerHasClues == false: she does NOT recognize, runs away (Flee)

### T+1:45 — Catch Test (Reset player near Witch 1)
- Player walks directly into Witch 1
- Within 2m: AWitchAIController.IsPlayerInCatchRange() = true
- WitchAIState → Catch
- BTTask_WitchCatch executes:
  - Witch faces player
  - TriggerReveal() plays 3.5s VFX/animation
  - GameMode.OnPlayerCaught() → game over screen

---

## Debug Commands (PIE console)

```
ShowDebug AI           → shows BT state, BB values per witch
ShowDebug PERCEPTION   → shows sight/hearing cones
ai.debug.rerun.eqs.named EQS_FlankApproach   → visualize EQS scoring
log LogBehaviorTree verbose    → full BT trace to output log
log LogAIPerception verbose    → perception events

Custom (via FindHerCheatManager Blueprint extension):
  TestWitch.ForceState Chase   → forces all witches to Chase state
  TestWitch.ForceState Patrol  → resets all to Patrol
  TestPlayer.SetClues 3        → gives player 3 clue observations
  TestWeather Rain             → triggers rain immediately
```

---

## Pass/Fail Criteria

| Test | Pass Condition |
|------|---------------|
| Patrol | All 4 witches walk their splines without nav errors |
| Search trigger | Search state fires within 3s of player entering 60m range at night |
| Role coordination | Exactly 1 Chaser, 2 Flankers, 1 Rooftop after sight |
| Climb | Witch 2 scales fire escape within 10s of getting Rooftop role |
| Dumpster hide | Detection decays to 0 within 30s when player hides in dumpster |
| Crowd hide | Detection rate visibly slower in NPC crowd vs open street |
| LoS timeout | Witches return to Patrol exactly 20s after losing sight |
| Catch | Reveal animation plays when player within 2m, game over after 3.5s |
| Whisper audio | Real girl whisper heard within 8m, inaudible at 12m |
| Night speed | Witches visibly faster than daytime; SetTimeOfDay(14.0) to compare |
| Detection meter | Meter appears at 0.30, turns red at 0.60, full at 1.0 |

---

## Reference: Free AI Assets and Tutorials

### Unreal Marketplace (search these):
- **"Advanced AI System"** — free, includes BT templates and EQS examples
- **"Stealth Game AI"** — paid (~$40), includes vision cone mesh and detection bar
- **"City Sample Crowd"** — free Fab asset, NPC crowd with spline walkers

### YouTube tutorials to watch:
- Search: `"UE5 Behavior Tree tutorial stealth"`
- Search: `"UE5 EQS flanking AI"`
- Search: `"UE5 AI perception sight hearing tutorial"`
- Channel: **Matt Aspland** — comprehensive BT + EQS series for UE5
- Channel: **Gorka Games** — stealth AI specifically with detection meters

### GitHub open-source examples:
- `tomlooman/ActionRoguelike` — UE5 C++ AI with behavior trees, open-source
- `mikeroyal/Unreal-Engine-Guide` — EQS and BT reference aggregator
- Search GitHub: `unreal-engine-5 behavior-tree stealth`

### Documentation:
- Behavior Trees: docs.unrealengine.com → Artificial Intelligence → Behavior Trees
- EQS: docs.unrealengine.com → Artificial Intelligence → Environment Query System
- AI Perception: docs.unrealengine.com → Artificial Intelligence → AI Perception
