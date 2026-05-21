# Real Girl Behavior Tree Setup Guide
## Asset: BT_RealGirlAI | Blackboard: BB_RealGirl (extends BB_WomanBase)
## AI Controller: ARealGirlAIController (C++)

---

## Additional Blackboard Keys (BB_RealGirl)

Inherit from BB_WomanBase, then add:

| Key Name | Type | Notes |
|----------|------|-------|
| RealGirlAIState | Enum (uint8) | Written by ARealGirlAIController |
| HidingSpotLocation | Vector | Written by FindAndSetHidingSpot() |
| FleeTargetLocation | Vector | Written by FindAndSetFleeTarget() |
| bPlayerHasClues | Bool | Set by ClueSubsystem via NotifyPlayerHasClues() |
| bWitchNearby | Bool | Set by ARealGirlAIController tick |
| NearestWitchLocation | Vector | For flee direction |

---

## Behavior Tree Structure

```
BT_RealGirlAI
└── Selector [ROOT]
    │
    ├── Sequence [RECOGNIZE] ← highest priority
    │   ├── Decorator: BB bPlayerHasClues == true
    │   ├── Decorator: BB RealGirlAIState == Recognize
    │   │
    │   ├── Rotate To Face BB Key: PlayerActor
    │   ├── Stop Movement (built-in: Clear Path)
    │   └── BTTask_PlayMontage (M_RealGirl_ReachOut → M_RealGirlReveal)
    │       ← Blueprint task: plays montage, fires OnPlayerRecognized event
    │
    ├── Sequence [FLEE]
    │   ├── Decorator: BB bWitchNearby == true
    │   │             Observer Aborts: Both
    │   │
    │   ├── BTTask_FindFleeTarget    ← Blueprint: calls FindAndSetFleeTarget()
    │   └── Move To: FleeTargetLocation (AcceptRadius: 200, MaxSpeed: 600)
    │
    ├── Sequence [CALL OUT]
    │   ├── Decorator: BB RealGirlAIState == CallOut
    │   └── BTTask_RealGirlCallOut  ← C++ task (3s whisper, then succeeds)
    │
    ├── Sequence [SCARED IDLE — at hiding spot]
    │   ├── Decorator: BB RealGirlAIState == ScaredIdle
    │   │
    │   ├── Wait (Duration: 3.0, RandomDeviation: 2.0) ← look around
    │   └── BTTask_LookAround        ← Blueprint: random yaw rotation ±45°
    │
    └── Sequence [HIDE — move to hiding spot]   ← fallback
        ├── BTTask_FindHidingSpot    ← Blueprint: calls FindAndSetHidingSpot()
        └── Move To: HidingSpotLocation (AcceptRadius: 150, MaxSpeed: 280)
```

---

## Decorator Notes

### "bWitchNearby" Flee Decorator
- Type: Blackboard
- Key: bWitchNearby
- Key Query: Is Set (true)
- Observer Aborts: **Both** — this must preempt even the CallOut task
  (witch nearby = immediate flee, no matter what)

### "bPlayerHasClues" + Recognize Decorator
- Add two decorators to the Recognize sequence:
  1. Blackboard: bPlayerHasClues == true
  2. Blackboard: RealGirlAIState == Recognize (4)
- Observer Aborts: Lower Priority only
  (don't interrupt flee with a recognize — that would be dangerous)

---

## Blueprint Tasks (create in Content/AI/BT_Tasks)

### BTTask_FindHidingSpot (Blueprint)
```
1. Cast OwnerComp.AIOwner → ARealGirlAIController
2. Call FindAndSetHidingSpot()
3. If returns true: Finish with Success
4. If returns false: Finish with Failed
   (BT will retry on next tick — acceptable fallback)
```

### BTTask_FindFleeTarget (Blueprint)
```
1. Cast → ARealGirlAIController
2. Call FindAndSetFleeTarget()
3. Finish Success/Failed based on return
```

### BTTask_PlayMontage_Recognize (Blueprint)
```
1. Get Pawn → Cast to AWomanCharacter
2. Play Montage: M_RealGirl_ReachOut (2s)
3. Wait 2s
4. Play Montage: M_RealGirlReveal (if it exists — camera event)
5. Call GameMode.OnPlayerFoundRealGirl()
6. Finish Success
```

### BTTask_LookAround (Blueprint)
```
1. Pick random yaw = CurrentYaw ± 45°
2. Interp rotation to target over 0.8s (RInterp)
3. Hold 0.5s
4. Return to base orientation
5. Finish Success
```

---

## EQS: EQS_HidingSpot

Used by BTTask_FindHidingSpot (via C++ FindAndSetHidingSpot which bypasses EQS
for simplicity — this EQS can replace it for richer scoring):

```
Generator: Actors of Class → BP_HidingSpotActor
  Tag filter: "HidingSpot"

Tests:
  1. Distance: from NearestWitchLocation (prefer FAR from witch)
     Scoring: Inverse (further = better)
     Weight: 3.0
  2. Distance: from RealGirl location (prefer reachable spots)
     Filter: max 2000 UU
     Weight: 1.0
  3. Trace: line of sight from spot to PlayerActor location
     Prefer spots where player CAN see the girl (she wants to be findable)
     Weight: 0.5

RunMode: Single Best Item
```

---

## Hiding Spot Actor Setup

Create: Content/Blueprints/AI/BP_HidingSpotActor
Parent: Actor
Components:
  - SceneComponent (root)
  - BoxComponent (trigger, 200×200×200) — collision = Overlap All
  - BillboardComponent (editor icon)
Actor Tags: ["HidingSpot"]

Place one in each of these locations (see DOWNTOWN_LAYOUT_DESIGN.md):
```
Zone A: Inside subway entrance (behind pillar)
Zone B: Cafe window booth (2nd building east, ground floor)
Zone B: Under fire escape stairwell
Zone C: Alley dead-end with dumpster cluster
Zone C: Doorway alcove, junction 2
Zone D: Behind market stall at night market south entry
Zone E: Behind security kiosk (only if witch not present)
Zone F: Behind concrete pillar, parking level 2
```

---

## Real Girl — Clue + Recognize Integration

The ClueSubsystem (Content/Blueprints/Systems/BP_ClueSubsystem) must call:
```cpp
// When player collects 3+ clue observations:
ARealGirlAIController* RGAIC = Cast<ARealGirlAIController>(
    RealGirlActor->GetController());
if (RGAIC) RGAIC->NotifyPlayerHasClues(true);
```

Or from Blueprint:
```
Get Real Girl Actor → Get AI Controller → Cast to ARealGirlAIController
→ Call NotifyPlayerHasClues(true)
```

The Recognize state can then trigger when the player walks within 4m.

---

## Audio: CallOut Whisper Asset

Create: Content/Audio/SFX_RealGirl_Whisper
Type: Sound Cue or MetaSound
Content:
  - 3–5 variations of "hey..." or soft name call (recorded breathy voice)
  - Random pitch 0.95–1.05
  - Volume: 1.0 at source (widget sets it to 10% via VolumeScale)
  - Attenuation: Linear, MaxDistance = 800cm (8m)

This means the player only hears it if they're within 8m of the real girl —
a meaningful discovery moment.
