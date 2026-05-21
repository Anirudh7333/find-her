# Find Her — Movement Animation Guide
## Stage 9: ALS-Inspired Locomotion + Parkour Animations

---

## Animation Blueprint Architecture

```
ABP_FindHerCharacter (parent: UAnimInstance)
├── Locomotion State Machine (ground)
│   ├── Idle
│   ├── Walk
│   ├── Jog
│   ├── Sprint
│   └── Crouch
├── Parkour State Machine (overlay)
│   ├── WallRun_Left
│   ├── WallRun_Right
│   ├── Vault (upper body)
│   └── Mantle (full body)
├── Hiding Overlay
│   ├── Dumpster_FPP (blend to black)
│   └── Cover_Idle
└── Animation Notify routing
    └── AnimNotify_Footstep → FootstepComponent::PlayFootstep()
```

---

## Free Animation Sources

### 1. ALS Community (Recommended Base)
```
GitHub: https://github.com/dyanikoglu/ALS-Community
Compatible with: UE5.4 (use UE5 branch)
What it gives you:
  - Full locomotion blend space (8-directional, speed transitions)
  - Turn-in-place animations
  - Jump start / fall loop / land animations
  - Lean/tilt procedural via control rig

Migration steps:
  1. Clone ALS-Community into a separate UE5 project
  2. Migrate ABP_ALS_Character → your project Content/Animation/
  3. Reparent to FindHerAnimInstance (or use as reference for state machine structure)
  4. Replace ALS character mesh with MetaHuman RealGirl/Witch shared mesh
```

### 2. Mixamo (Free — requires Adobe account)
Site: mixamo.com
Search and download these animations as FBX for UE4 (auto-rigged):

| Animation | Search term | Use |
|-----------|-------------|-----|
| Wall Run Left | "wall run left" | WallRunning_Left state |
| Wall Run Right | "wall run right" | WallRunning_Right state |
| Vault Low | "vault" or "hurdle" | Vault montage |
| Climbing Ledge | "climb ledge" or "pull up" | Mantle montage |
| Jump Down | "jump down" or "falling land" | Fall/land |
| Roll | "forward roll" | Post-land roll (optional) |
| Crouch Walk | "crouch walk" | Car/cover hide movement |
| Sneak | "sneak walk" | Dumpster approach |

**Import settings for Mixamo FBX:**
```
Import Mesh: No (we have MetaHuman mesh)
Import Animations: Yes
Skeleton: SK_RealGirl_Skeleton (or retarget after import)
Animation Length: Exported Time
Frame Rate: 30fps
```

**Retargeting Mixamo → MetaHuman:**
```
1. IK Rig Editor → Create IK Rig for Mixamo skeleton (RTG_Mixamo)
2. IK Rig Editor → Create IK Rig for MetaHuman skeleton (RTG_MetaHuman)
3. IK Retargeter → Source: RTG_Mixamo, Target: RTG_MetaHuman
4. Preview, adjust chain mappings if feet/hands are off
5. Export retargeted animations to Content/Animation/Parkour/
```

### 3. Sonniss GDC Audio Bundle (Footsteps)
```
Free annual bundle: https://sonniss.com/gameaudiogdc
Search for "footstep" in the downloaded zip
Good packs: GameAudioGDC2018, GameAudioGDC2019

Alternatively: PolyHaven (https://polyhaven.com) has no audio, use:
  - Freesound.org (CC0 license filter)
    Search: "concrete footstep" | "metal footstep" | "gravel footstep"
```

---

## Animation State Machine Setup

### Locomotion Blend Space

Create `BS_Locomotion` (2D Blend Space):
```
X axis: Direction (-180 to 180, "Strafe Direction")
Y axis: Speed (0 to 900)

Samples:
  (0°, 0)    → Idle
  (0°, 200)  → Walk_Forward
  (0°, 450)  → Jog_Forward
  (0°, 800)  → Sprint_Forward
  (90°, 200) → Walk_Right
  (-90°, 200)→ Walk_Left
  (180°, 200)→ Walk_Back

Read from FindHerAnimInstance:
  Speed = character.GetVelocity().Size2D()
  Direction = CalculateDirection(velocity, actor_rotation)
```

### FindHerAnimInstance Variables (expose to ABP)

```cpp
// In FindHerAnimInstance.h (add these):
UPROPERTY(BlueprintReadOnly, Category="Locomotion")
float Speed;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
float Direction;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
EParkourState ParkourState;  // from ParkourComponent

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
EWallRunSide WallRunSide;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
bool bIsHiding;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
bool bIsInCover;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
bool bIsPeeking;

UPROPERTY(BlueprintReadOnly, Category="Locomotion")
float StaminaPercent;
```

Update in `NativeUpdateAnimation(float DeltaSeconds)`:
```cpp
void UFindHerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);
    
    APawn* Pawn = TryGetPawnOwner();
    if (!Pawn) return;
    
    Speed     = Pawn->GetVelocity().Size2D();
    Direction = CalculateDirection(Pawn->GetVelocity(), Pawn->GetActorRotation());
    
    if (UParkourComponent* P = Pawn->FindComponentByClass<UParkourComponent>())
    {
        ParkourState = P->GetParkourState();
        WallRunSide  = P->GetWallRunSide();
    }
    
    if (UHidingComponent* H = Pawn->FindComponentByClass<UHidingComponent>())
        bIsHiding = H->IsHiding();
    
    if (UCoverComponent* C = Pawn->FindComponentByClass<UCoverComponent>())
    {
        bIsInCover = C->IsInCover();
        bIsPeeking = C->IsPeeking();
    }
    
    if (UStaminaComponent* S = Pawn->FindComponentByClass<UStaminaComponent>())
        StaminaPercent = S->GetStaminaPercent();
}
```

---

## Parkour State Machine

### Transitions

```
Locomotion → WallRun_Left:
  Condition: ParkourState == WallRunning && WallRunSide == Left
  Blend: 0.15s Standard blend

Locomotion → WallRun_Right:
  Condition: ParkourState == WallRunning && WallRunSide == Right

WallRun_Left/_Right → Locomotion:
  Condition: ParkourState != WallRunning
  Blend: 0.2s

Locomotion → Vault (Montage slot override):
  Triggered by MantleComponent when EMantleType::Vault
  Montage slot: "Parkour" (full body)
  Duration: 0.45s, then auto-returns

Locomotion → Mantle (Montage slot override):
  Triggered by MantleComponent when EMantleType::Mantle
  Motion warping drives the root at MantleTarget warp point
```

### Wall Run Pose

In `WallRun_Left` state:
- Play `AM_WallRun_Left` (looping, 30fps)
- Add additive: lean 15° toward wall (spine1 roll)
- Foot IK disabled while wall running (feet float freely)

In `WallRun_Right` state: mirror of Left

---

## Animation Notify Setup

### AnimNotify_Footstep

Create a new Animation Notify class `AN_Footstep`:
```cpp
// Minimal — just passes foot side to component
UCLASS()
class UAN_Footstep : public UAnimNotify
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere)
    bool bLeftFoot = true;
    
    virtual void Notify(USkeletalMeshComponent* MeshComp,
        UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override
    {
        if (AActor* Owner = MeshComp->GetOwner())
        {
            if (UFootstepComponent* FC = Owner->FindComponentByClass<UFootstepComponent>())
            {
                FC->PlayFootstep(bLeftFoot);
            }
        }
    }
};
```

**Place notifies in walk/jog/sprint animations:**
```
Walk cycle (1.2s period):  Left at 0.0s,  Right at 0.6s
Jog cycle  (0.7s period):  Left at 0.0s,  Right at 0.35s
Sprint cycle (0.5s period): Left at 0.0s, Right at 0.25s
```

---

## Motion Warping for Mantle

In `AM_Mantle` montage at frame 0:
```
Add Motion Warping notify state:
  Start frame: 0
  End frame: 12 (of 60fps montage)
  Warp target name: "MantleTarget"
  Warp rotation: Facing
  Warp translation: XY + Z
```

This allows the motion warp to pull the character to any ledge height
within MantleMaxHeight regardless of exact ledge position.

---

## Gap Glide Visual

No dedicated animation — gap glide uses:
- Jump fall loop animation (existing)
- Post process: slight motion blur increase (camera manager applies automatically)
- Lean forward: add additive rotation on spine1 (-15° pitch) via ABP while
  `ParkourState == GapGliding`

---

## Cover / Peek Pose

When `bIsInCover == true`:
- Blend in `AM_CoverIdle` (character pressed against wall, head turned)
- When `bIsPeeking == true`:
  - Right peek: rotate head/spine toward right by 45° (AimOffset or procedural)
  - Left peek: mirror

Implement as AimOffset asset driven by PeekBlend variable in ABP.

---

## Download Checklist

```
[ ] ALS-Community cloned and animations migrated
[ ] Mixamo: WallRun_L, WallRun_R, Vault, ClimbLedge, JumpDown, Roll
[ ] Retargeting rigs created (RTG_Mixamo, RTG_MetaHuman)
[ ] Animations retargeted and placed in Content/Animation/Parkour/
[ ] AN_Footstep notify class created
[ ] Footstep notifies placed in all locomotion cycles
[ ] Sound cues created for 7 surface types in Content/Audio/Footsteps/
[ ] BS_Locomotion blend space created and wired in ABP
[ ] ABP parkour state machine transitions verified in PIE
```
