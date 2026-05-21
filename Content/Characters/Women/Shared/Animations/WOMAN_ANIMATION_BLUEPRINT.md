# Woman Character — Animation Blueprint Design
## File: ABP_WomanBase (shared by all 8 variants)
## Subclasses: ABP_RealGirl, ABP_WitchBase (→ ABP_Witch1 … ABP_Witch7)

---

## AnimInstance Variables (set each tick from WomanAnimInstance.cpp)

```cpp
// Locomotion
float Speed;          // current velocity magnitude
float Direction;      // -180→180 yaw delta vs facing
bool  bIsMoving;
bool  bIsRunning;

// State
EWomanType WomanType; // RealGirl or Witch
EWomanState WomanState;

// Tell-specific (only one will be non-default per instance)
float FingerElongateAlpha; // Witch 6 — read from Tell_FingerElongate
bool  bIsRevealing;
float RevealProgress;      // 0→1

// Behavioral
bool  bIsScared;     // RealGirl: true when player nearby
bool  bIsPredatory;  // Witch: true in idle chase state
```

---

## State Machine: SM_WomanLocomotion

```
┌──────────────────────────────────────────────────────────────────────┐
│                                                                      │
│   ┌──────────┐  Speed>15    ┌──────────────────────────────┐         │
│   │  IDLE    │─────────────▶│  LOCOMOTION (BlendSpace)     │         │
│   │          │◀─────────────│  BS_Woman_Walk_Run           │         │
│   └─────┬────┘  Speed<5     └──────────────────────────────┘         │
│         │                                                            │
│         ├──── bIsRevealing ──▶ REVEAL (plays M_WitchReveal)          │
│         │                                                            │
│         └──── WomanType==Witch ──▶ IDLE_PREDATORY                   │
│                WomanType==Real  ──▶ IDLE_SCARED                     │
│                                                                      │
└──────────────────────────────────────────────────────────────────────┘
```

### Idle Variants
- **IDLE_SCARED** (Real Girl): uses `AM_RealGirl_IdleScared`
  - Slight forward hunch, arms crossed, weight shifting
  - Head turns left/right searching every 3-5s
  - Occasional look-down, look-up sequence
- **IDLE_PREDATORY** (All Witches): uses `AM_Witch_IdlePredatory`
  - Unnaturally upright, minimal body sway
  - Very slow head rotation (360° over 8s, unbroken)
  - No fidget animations
  - Hands at sides, fingers slightly splayed

### Locomotion Blend Space: BS_Woman_Walk_Run
```
X-axis: Speed (0 → 350)
  0:    Idle pose (transition frame)
  80:   Walk (AM_Woman_Walk)
  200:  FastWalk (AM_Woman_FastWalk)
  350:  Run (AM_Woman_Run — witches only; real girl uses AM_RealGirl_Run_Scared)

Y-axis: Direction (-180 → 180)
  Used only for witch strafe
```

---

## Witch-Only Animations (loaded only by ABP_WitchBase subclass)

| Montage | Source | Notes |
|---------|--------|-------|
| M_Witch_ClimbWall | Mixamo "Wall Run" + custom | Plays full-body; witch walks ON VERTICAL SURFACE for 2s |
| M_Witch_Idle_Glance | Mixamo "Neck Crack" retarget | Head rotation unnaturally far |
| M_Witch_Lunge | Custom keyframes | Reaching toward player during catch |
| M_WitchReveal | Custom keyframes | 3.5s full-body distort; plays during reveal |

### Wall Climb Implementation (Witch special)
```
1. Witch AI triggers TryClimbWall() when player goes up stairs/fire escape
2. Character: bUseControllerRotationYaw = true temporarily
3. GetCharacterMovement()->SetMovementMode(MOVE_Flying)
4. Motion Warping target: wall surface normal
5. M_Witch_ClimbWall montage plays (full body override)
6. After 2s: restore MOVE_Walking, bUseControllerRotationYaw = false
```

---

## Real Girl Animations

| Montage | Trigger | Notes |
|---------|---------|-------|
| M_RealGirl_ReachOut | TriggerReachOut() | Extends hand toward player |
| M_RealGirl_CallSoftly | TriggerCallSoftly() | Turns toward player, soft wave |
| M_RealGirl_Huddle | When cornered | Shrinks against wall, arms up |
| M_RealGirl_Run_Scared | Running state | Arms less pumping, looks behind |
| M_RealGirl_LookBehind | Every 6–12s while walking | Head turns sharply while walking |

---

## Finger Elongation Bone Transforms (Witch 6 — ABP_Witch6 only)

Add these "Transform (Modify) Bone" nodes in AnimGraph (after SM_WomanLocomotion):

```
For each finger bone (8 bones per hand × 2 hands = 16 nodes):
  Bone:            index_03_r, middle_03_r, ring_03_r, little_03_r (×2)
  Transform Mode:  Scale
  Scale:           Lerp(1.0, 1.45, FingerElongateAlpha) on X axis
  Space:           Local
```
Source: read FingerElongateAlpha from Tell_FingerElongate component each tick.

---

## Mixamo Downloads Needed for Women

Add to the general Mixamo download list (`MIXAMO_DOWNLOAD_LIST.md`):

| # | Search | Save As | Used By |
|---|--------|---------|---------|
| A1 | `Female Idle` | woman_idle.fbx | Base idle |
| A2 | `Female Walking` | woman_walk.fbx | Both |
| A3 | `Female Running` | woman_run.fbx | Both |
| A4 | `Female Scared` | woman_idle_scared.fbx | Real Girl |
| A5 | `Frightened` | woman_run_scared.fbx | Real Girl |
| A6 | `Catwalk Walk` | woman_walk_predatory.fbx | Witch base |
| A7 | `Wall Run` | witch_climb_wall.fbx | All Witches |
| A8 | `Reaching` | realgirl_reach.fbx | Real Girl |
| A9 | `Waving While Walking` | realgirl_call.fbx | Real Girl |
| A10| `Neck Crack` | witch_glance.fbx | All Witches |
