# Witch Behavior Tree Setup Guide
## Asset: BT_WitchAI | Blackboard: BB_WomanBase
## AI Controller: AWitchAIController (C++)

---

## Blackboard Asset: BB_WomanBase

Create: Content/AI/BB_WomanBase

| Key Name | Type | Notes |
|----------|------|-------|
| PlayerActor | Object (Actor) | Set by AWomanAIController on sight |
| LastKnownPlayerLocation | Vector | Updated by WitchCoordinator |
| PatrolSplineActor | Object (Actor) | Set at spawn by Level Blueprint |
| PatrolTargetLocation | Vector | EQS result or spline point |
| bCanSeePlayer | Bool | Written by perception callback |
| bPlayerHeard | Bool | Written by hearing callback |
| bIsNightTime | Bool | Updated each tick from DayNightCycle |
| DetectionLevel | Float | 0.0–1.0, written by BTService_UpdateDetection |
| WitchAIState | Enum (uint8) | Written by AWitchAIController |
| FlankTargetLocation | Vector | Written by WitchCoordinator via BTTask_SharePlayerLocation |
| WitchRole | Enum (uint8) | Chaser/FlankerLeft/FlankerRight/Rooftop |
| bClimbRequired | Bool | Set by WitchAIController when Rooftop route needs wall |
| ClimbTargetLocation | Vector | Surface position for BTTask_WitchClimb |

---

## Behavior Tree Structure

```
BT_WitchAI
└── Selector [ROOT] ← BTService_UpdateDetection (Interval: 0.1s)
    │
    ├── Sequence [CATCH] ← Decorator: BB bCanSeePlayer == true
    │   │                  Decorator: BB WitchAIState == Catch
    │   └── BTTask_WitchCatch
    │
    ├── Sequence [CHASE / FLANK]
    │   │  Decorator: BB bCanSeePlayer == true
    │   │       OR BB WitchAIState == Chase
    │   │       OR BB WitchAIState == Flank
    │   │
    │   ├── BTTask_SharePlayerLocation       ← instant, always runs first
    │   │
    │   ├── Selector [Role-based movement]
    │   │   ├── Sequence [CHASER]
    │   │   │   ├── Decorator: BB WitchRole == Chaser
    │   │   │   └── Move To: PlayerActor (AcceptRadius: 200, bAllowPartial: true)
    │   │   │
    │   │   ├── Sequence [FLANKER]
    │   │   │   ├── Decorator: BB WitchRole == FlankerLeft OR FlankerRight
    │   │   │   └── Move To: FlankTargetLocation (AcceptRadius: 300)
    │   │   │
    │   │   └── Sequence [ROOFTOP]
    │   │       ├── Decorator: BB WitchRole == Rooftop
    │   │       ├── BTTask_WitchClimb       ← only if bClimbRequired
    │   │       └── Move To: FlankTargetLocation (AcceptRadius: 300)
    │
    ├── Sequence [SEARCH]
    │   │  Decorator: BB WitchAIState == Search
    │   │
    │   ├── Move To: LastKnownPlayerLocation (AcceptRadius: 300)
    │   │
    │   └── Selector [Look around at last known location]
    │       ├── Wait (Duration: 2.0)          ← scan pause
    │       └── BTTask_RotateTo (built-in)    ← look around sweep
    │
    └── Sequence [PATROL] ← always fallback
        ├── BTTask_FindPatrolPoint           ← (Blueprint task: EQS or spline)
        └── Move To: PatrolTargetLocation (AcceptRadius: 100)
```

---

## Decorators Setup

### "bCanSeePlayer == true" Decorator
- Type: Blackboard
- Key: bCanSeePlayer
- Key Query: Is Set
- Observer Aborts: Both (so chase/catch can interrupt patrol immediately)

### "WitchAIState == Chase" Decorator
- Type: Blackboard
- Key: WitchAIState
- Key Query: Is Equal To Value → 2 (Chase = 2 in EWitchAIState enum)
- Observer Aborts: Lower Priority

### Detection Level Decorator (for Search trigger)
- Type: Blackboard
- Key: DetectionLevel
- Key Query: Is Greater Than → 0.10
- Observer Aborts: Lower Priority

---

## EQS Setup: EQS_PatrolPoint

For the PATROL subtree's BTTask_FindPatrolPoint:

```
Query: EQS_PatrolPoint
Generator: Points on Spline (use SplineActor from BB key PatrolSplineActor)
  Point spacing: every 200 UU along spline
  Radius from last point: 100–600 UU

Tests:
  1. Trace: line of sight to self (exclude unreachable points)
  2. Distance: from current AI location (prefer closer points)
     Weight: 1.0
  3. Path length: AI nav path (exclude disconnected points)
     Weight: 0.5

RunMode: Single Closest Item
```

---

## EQS Setup: EQS_FlankApproach

For the FLANKER subtree:

```
Query: EQS_FlankApproach
Generator: Grid (radius 600 UU around EQSContext_WitchFlank location, step 200)

Tests:
  1. Trace: line of sight from point to PlayerActor location (prefer points WITH sight to player)
     Weight: 1.5 (flankers need to close in from the side)
  2. Distance: from AI location (prefer reachable points not too far)
     Weight: 1.0
  3. Distance: from LastKnownPlayerLocation (prefer points 300-800 UU from player)
     Filter: in range [300, 800]
     Weight: 2.0
  4. Distance: from Chaser (prefer points NOT on the same line as chaser)
     Weight: -0.5 (penalize being on same axis as chaser)

RunMode: Single Best Item
```

---

## EQS Setup: EQS_RooftopRoute

For ROOFTOP role:

```
Query: EQS_RooftopRoute
Generator: Grid (radius 2000 UU around LastKnownPlayerLocation, step 400)

Tests:
  1. Height: prefer points with Z > player location Z + 200 (rooftop level)
     Weight: 3.0
  2. Trace: reachable from AI (excludes floating points)
  3. Path length: nav mesh path (prefer shorter routes)
     Weight: 1.0

RunMode: Single Best Item
```

---

## Behavior Tree Blueprint Tasks (create in Content/AI/BT_Tasks)

### BTTask_FindPatrolPoint (Blueprint)
```
1. Get BB key PatrolSplineActor
2. Cast to Actor, get USplineComponent
3. Pick random distance along spline
4. GetLocationAtDistanceAlongSpline(Dist, World)
5. Write to BB key PatrolTargetLocation
6. Finish with Success
```

### BTTask_SetClimbTarget (Blueprint)
```
1. LineTrace forward from witch 200cm
2. If hit wall (normal.Z < 0.3):
   - Set BB ClimbTargetLocation = hit.Location + (0, 0, 200)
   - Set BB bClimbRequired = true
3. Finish Success
```

---

## Patrol Spline Assignment

In your Level Blueprint or a dedicated manager actor:
```blueprint
BeginPlay:
  For each BP_Witch in level:
    Get AIController → Cast to AWitchAIController
    Get BB Component
    BB.SetValueAsObject("PatrolSplineActor", SplineActorForThisZone)
```

Witch zones:
- Witch 1: Zone B spline SP_ZoneB_Main_East
- Witch 2: Zone C spline SP_ZoneC_Alley_01
- Witch 3: Zone C spline SP_ZoneC_Alley_02
- Witch 4: Zone A spline SP_ZoneA_Square_Loop
- Witch 5: Zone B spline SP_ZoneB_FoodAlley
- Witch 6: Zone B spline SP_ZoneB_Main_West
- Witch 7: Zone A→D transit SP_ZoneA_East_BusRoute

---

## Night Behavior Changes

Night detection is handled automatically by AWitchAIController:
- `ApplyNightSpeedBoost(true)` when `IsNightTime()` returns true
- Sight radius updated in perception config (40m → 60m)
- All these changes happen in C++ Tick — no BT changes needed

To show night mode in the BT for debugging, add a service:
```
BTService_UpdateDetection also writes bIsNightTime
Add a debug label to display "NIGHT MODE" when bIsNightTime == true
```
