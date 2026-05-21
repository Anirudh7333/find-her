# Find Her — Movement Integration Guide
## Stage 9: Wiring All Movement Components into FindHerCharacter

---

## Overview

After Stage 9, `AFindHerCharacter` orchestrates these components:

| Component | Responsibility |
|-----------|---------------|
| `UParkourComponent` | State machine — prevents conflicts |
| `UWallRunComponent` | Side wall detection + MOVE_Flying adhesion |
| `UMantleComponent` | Ledge trace + Motion Warping montage |
| `UCoverComponent` | Wall snap + camera peek offset |
| `UHidingComponent` | Dumpster/Car/Crowd entry + witch search timer |
| `AFindHerCameraManager` | Dynamic FOV + chromatic aberration |
| `UChaseAudioComponent` | Heartbeat + breathing proximity audio |
| `UFootstepComponent` | PhysicalMaterial → surface sound |

---

## Step 1 — Add Components to FindHerCharacter.h

```cpp
// Add to FindHerCharacter.h private/protected section:

#include "Movement/ParkourComponent.h"
#include "Movement/WallRunComponent.h"
#include "Movement/MantleComponent.h"
#include "Movement/CoverComponent.h"
#include "Movement/HidingComponent.h"
#include "Audio/ChaseAudioComponent.h"
#include "Audio/FootstepComponent.h"

// In class body (VisibleAnywhere so they show in BP details):
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Parkour",
    meta=(AllowPrivateAccess="true"))
UParkourComponent* ParkourComponent;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Parkour",
    meta=(AllowPrivateAccess="true"))
UWallRunComponent* WallRunComponent;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Parkour",
    meta=(AllowPrivateAccess="true"))
UMantleComponent* MantleComponent;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Cover",
    meta=(AllowPrivateAccess="true"))
UCoverComponent* CoverComponent;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Cover",
    meta=(AllowPrivateAccess="true"))
UHidingComponent* HidingComponent;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Audio",
    meta=(AllowPrivateAccess="true"))
UChaseAudioComponent* ChaseAudio;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Audio",
    meta=(AllowPrivateAccess="true"))
UFootstepComponent* FootstepComponent;
```

---

## Step 2 — Create Components in Constructor

In `FindHerCharacter.cpp` constructor:

```cpp
AFindHerCharacter::AFindHerCharacter()
{
    // ... existing code (CameraBoom, FollowCamera, StaminaComponent, etc.) ...

    ParkourComponent  = CreateDefaultSubobject<UParkourComponent>(TEXT("Parkour"));
    WallRunComponent  = CreateDefaultSubobject<UWallRunComponent>(TEXT("WallRun"));
    MantleComponent   = CreateDefaultSubobject<UMantleComponent>(TEXT("Mantle"));
    CoverComponent    = CreateDefaultSubobject<UCoverComponent>(TEXT("Cover"));
    HidingComponent   = CreateDefaultSubobject<UHidingComponent>(TEXT("Hiding"));
    ChaseAudio        = CreateDefaultSubobject<UChaseAudioComponent>(TEXT("ChaseAudio"));
    FootstepComponent = CreateDefaultSubobject<UFootstepComponent>(TEXT("Footstep"));
}
```

---

## Step 3 — Wire Camera Manager

In `BP_FindHerCharacter` (Blueprint subclass of AFindHerCharacter):
```
Details Panel → Pawn → Player Camera Manager Class → FindHerCameraManager
```

Or in C++ in FindHerCharacter.cpp constructor:
```cpp
// Include header:
#include "Camera/FindHerCameraManager.h"

// In constructor:
// APlayerController sets this, not the character. Do it in BeginPlay:
// GetController<APlayerController>()->PlayerCameraManagerClass = AFindHerCameraManager::StaticClass();
```

**Preferred**: Set in `BP_FindHerPlayerController`:
```
Details → Player Camera Manager Class → FindHerCameraManager
```

---

## Step 4 — Wire Input Actions

In `FindHerCharacter.cpp` `SetupPlayerInputComponent()`, add:

```cpp
// Wall jump (call on existing jump binding):
// In HandleJump():
void AFindHerCharacter::HandleJump()
{
    // Try wall jump first
    if (WallRunComponent && WallRunComponent->TryWallJump()) return;
    // Try mantle on upward press near wall
    if (MantleComponent && MantleComponent->TryMantle()) return;
    // Try gap assist if airborne
    if (ParkourComponent && ParkourComponent->TryGapJumpAssist()) return;
    // Default jump
    Jump();
}

// Cover toggle (in HandleHide()):
void AFindHerCharacter::HandleHide()
{
    // Prefer hiding (dumpster/car/crowd) over cover
    if (HidingComponent && HidingComponent->TryHide()) return;
    // Fall back to cover snap
    if (CoverComponent)  CoverComponent->ToggleCover();
}

// Peek input — wire strafe to cover peek while in cover:
void AFindHerCharacter::HandleMove(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();

    if (CoverComponent && CoverComponent->IsInCover())
    {
        // In cover: only allow peek via lateral input
        CoverComponent->SetPeekInput(Input.X);
        return; // block movement while in cover
    }

    // Normal movement
    // ... existing move code ...
}
```

---

## Step 5 — Landing Camera Shake

In `FindHerCharacter.cpp` override `Landed()`:

```cpp
void AFindHerCharacter::Landed(const FHitResult& Hit)
{
    Super::Landed(Hit);

    // Camera shake on land
    if (AFindHerCameraManager* CM = Cast<AFindHerCameraManager>(
        GetWorld()->GetFirstPlayerController()->PlayerCameraManager))
    {
        const float FallSpeed = FMath::Abs(GetCharacterMovement()->Velocity.Z);
        CM->PlayLandingShake(FallSpeed);
    }
}
```

---

## Step 6 — Chase Shake from Detection

In `DetectionComponent.cpp` or `WitchAIController.cpp`, fire the chase shake
when detection level crosses 0.5:

```cpp
// In DetectionComponent — in FlushFrameContributions():
// When ExposureLevel goes above 0.5 for the first time, notify camera:
if (ExposureLevel >= 0.5f && !bChaseShakeActive)
{
    bChaseShakeActive = true;
    // Find player camera manager and start shake
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (AFindHerCameraManager* CM = Cast<AFindHerCameraManager>(PC->PlayerCameraManager))
        {
            CM->PlayChaseShake();
        }
    }
}
else if (ExposureLevel < 0.3f && bChaseShakeActive)
{
    bChaseShakeActive = false;
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (AFindHerCameraManager* CM = Cast<AFindHerCameraManager>(PC->PlayerCameraManager))
        {
            CM->StopChaseShake();
        }
    }
}
```

---

## Step 7 — Footstep Animation Notify

1. Open `ABP_FindHerCharacter` in Animation Blueprint Editor
2. Open any locomotion animation (e.g., `AM_Jog_Fwd`)
3. In the notify track, right-click at foot-strike frame → Add Notify → `AN_Footstep`
4. In notify details: `bLeftFoot = true` (or false for right)
5. Repeat for all locomotion cycles

**Which frame is the foot strike?**
- In Mixamo animations: look for the frame where the foot is flat on the ground
- In ALS: notifies are pre-placed — migrate them if possible

---

## Step 8 — Blueprint Subclass Assignments

Open `BP_FindHerCharacter` in editor, select each component and assign assets:

**MantleComponent:**
```
VaultMontage  = AM_Vault   (from Content/Animation/Parkour/)
MantleMontage = AM_Mantle
```

**FootstepComponent:**
```
Sound_Concrete = SC_Footstep_Concrete
Sound_Metal    = SC_Footstep_Metal
Sound_Wood     = SC_Footstep_Wood
Sound_Gravel   = SC_Footstep_Gravel
Sound_Water    = SC_Footstep_Water
Sound_Grass    = SC_Footstep_Grass
Sound_Carpet   = SC_Footstep_Carpet
LeftFootBone   = "foot_l"
RightFootBone  = "foot_r"
WaterSplashVFX = NS_WaterSplash
```

**ChaseAudioComponent:**
```
HeartbeatSound = SC_Heartbeat (looping SoundCue)
BreathingSound = SC_Breathing (looping SoundCue)
CaughtSound    = SFX_Caught_Sting
```

**FindHerCameraManager:**
```
LandingShakeClass = CS_LandingImpact  (create in Content/Camera/Shakes/)
ChaseShakeClass   = CS_ChaseVibration
```

**Creating Camera Shake Classes:**
```
Content Browser → Add → Blueprint Class → CameraShakeBase
CS_LandingImpact:
  Oscillation Duration: 0.4s
  Oscillation Blend In/Out: 0.1s
  Pitch Oscillation: Amplitude 3.0, Frequency 15.0
  FOV Oscillation: Amplitude 2.0, Frequency 10.0

CS_ChaseVibration:
  Oscillation Duration: 0 (infinite — stopped programmatically)
  Pitch/Yaw Amplitude: 0.3, Frequency 6.0
  (Very subtle, player should barely notice)
```

---

## Step 9 — Prop Tags (Place in Level Editor)

Dumpster actors in the level: add tag `HidingDumpster`
Car actors in the level: add tag `HidingCar`
Crowd trigger volumes: add tag `HidingCrowd`
Witch characters (BP_WitchCharacter): add tag `Witch`

Without these tags, hiding and heartbeat detection won't work.

---

## Step 10 — PIE Test Sequence

```
1. Play in Editor (standalone, not viewport)
2. Run toward a tagged wall → press Space → confirm mantle plays
3. Sprint toward a parallel wall surface → airborne → confirm wall run starts
   (Check output log: "WallRun: Started Left" or "WallRun: Started Right")
4. During wall run → press Space → confirm wall jump launches you away
5. Sprint off a rooftop edge → press Space in air → gap glide engages
   (Character should float longer than normal gravity)
6. Sprint near a dumpster actor → press F → confirm character snaps inside
   (HUD detection meter should drop to 0)
7. Walk toward a wall → press F → cover snap
   Strafe left/right → peek camera offset
8. Approach a witch to 20m → listen for heartbeat volume increase
9. Sprint with low stamina → listen for heavy breathing
10. Land from a high jump → confirm landing camera shake
```

---

## Stamina Integration with Wall Run

Add to `WallRunComponent::TickWallRun()`:
```cpp
// Optional: drain stamina during wall run
if (UStaminaComponent* Stamina = GetOwner()->FindComponentByClass<UStaminaComponent>())
{
    Stamina->ConsumeStamina(15.f * DeltaTime); // drain 15/s during wall run
    if (Stamina->GetCurrentStamina() <= 0.f)
    {
        StopWallRun();
    }
}
```

---

## Common Issues

**Wall run not triggering**
- Check `MinRunSpeed` (450 cm/s) — character must be sprinting
- Check `WallNormalZTolerance` — surface must be nearly vertical
- Confirm wall surface uses WorldStatic collision channel

**Mantle not finding ledge**
- Enable debug traces: add `DrawDebugLine(World, Origin, WallEnd, FColor::Red, false, 2.f)` in `TraceForLedge()`
- Adjust `ForwardTraceDistance` (default 120cm) if traces miss

**Heartbeat not playing**
- Confirm witch actors have tag "Witch" exactly (case-sensitive)
- Check `HeartbeatSound` is assigned in BP_FindHerCharacter

**Footsteps silent**
- Confirm `AN_Footstep` notifies are placed in animation
- Confirm floor geometry has a PhysicalMaterial assigned (Project Settings → Physics → Physical Surface 1 = Concrete)
- Check bone names: `foot_l` and `foot_r` must match MetaHuman skeleton exactly
  (MetaHuman uses `foot_l` and `foot_r` by default — verify in Skeleton editor)
