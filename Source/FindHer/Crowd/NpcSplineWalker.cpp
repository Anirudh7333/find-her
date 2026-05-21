#include "Crowd/NpcSplineWalker.h"
#include "Components/SplineComponent.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"

UNpcSplineWalker::UNpcSplineWalker()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UNpcSplineWalker::BeginPlay()
{
    Super::BeginPlay();
    CurrentSpeed = FMath::RandRange(MinWalkSpeed, MaxWalkSpeed);
    SpeedTarget  = CurrentSpeed;
}

void UNpcSplineWalker::AssignSpline(USplineComponent* Spline, float StartDistance, bool bLoop)
{
    AssignedSpline = Spline;
    bLooping       = bLoop;

    if (Spline)
    {
        SplineLength = Spline->GetSplineLength();
        DistanceAlongSpline = (StartDistance >= 0.f)
            ? FMath::Clamp(StartDistance, 0.f, SplineLength)
            : FMath::RandRange(0.f, SplineLength);
    }

    WalkState    = ENpcWalkState::Walking;
    CurrentSpeed = FMath::RandRange(MinWalkSpeed, MaxWalkSpeed);
    SpeedTarget  = CurrentSpeed;
}

void UNpcSplineWalker::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    if (!AssignedSpline) return;

    switch (WalkState)
    {
        case ENpcWalkState::Walking:
        case ENpcWalkState::Resuming:
            TickWalking(DeltaTime);
            break;
        case ENpcWalkState::IdlePause:
        case ENpcWalkState::LookAround:
            TickPause(DeltaTime);
            break;
    }
}

// ---- Walking ---------------------------------------------------------------

void UNpcSplineWalker::TickWalking(float DeltaTime)
{
    // Smooth speed variation
    SpeedTargetTimer -= DeltaTime;
    if (SpeedTargetTimer <= 0.f) UpdateSpeedTarget();
    CurrentSpeed = FMath::FInterpTo(CurrentSpeed, SpeedTarget, DeltaTime, 1.5f);

    const float MoveDelta = CurrentSpeed * DeltaTime;
    DistanceAlongSpline += MoveDelta;

    if (DistanceAlongSpline >= SplineLength)
    {
        if (bLooping)
            DistanceAlongSpline = FMath::Fmod(DistanceAlongSpline, SplineLength);
        else
        {
            DistanceAlongSpline = SplineLength;
            BeginPause();
            return;
        }
    }

    // Move owner actor to spline position
    const FVector TargetLoc = AssignedSpline->GetLocationAtDistanceAlongSpline(
        DistanceAlongSpline, ESplineCoordinateSpace::World);
    const FVector TangentDir = AssignedSpline->GetTangentAtDistanceAlongSpline(
        DistanceAlongSpline, ESplineCoordinateSpace::World).GetSafeNormal();

    AActor* Owner = GetOwner();
    if (!Owner) return;

    Owner->SetActorLocation(TargetLoc, /*bSweep=*/true);

    // Smooth rotation toward movement direction
    if (!TangentDir.IsNearlyZero())
    {
        const FRotator TargetRot = TangentDir.ToOrientationRotator();
        const FRotator NewRot = FMath::RInterpConstantTo(
            Owner->GetActorRotation(), TargetRot, DeltaTime, RotationSpeed);
        Owner->SetActorRotation(NewRot);
    }

    // Random idle pause check
    if (WalkState == ENpcWalkState::Walking)
    {
        const float PauseChance = PauseChancePerMeter * MoveDelta;
        if (FMath::FRand() < PauseChance) BeginPause();
    }
    else if (WalkState == ENpcWalkState::Resuming)
    {
        // After pausing, resume at normal walking speed — switch back to Walking
        if (FMath::IsNearlyEqual(CurrentSpeed, SpeedTarget, 5.f))
            WalkState = ENpcWalkState::Walking;
    }
}

// ---- Pause -----------------------------------------------------------------

void UNpcSplineWalker::BeginPause()
{
    WalkState         = bLookAroundOnPause ? ENpcWalkState::LookAround : ENpcWalkState::IdlePause;
    PauseTimeRemaining = FMath::RandRange(MinPauseDuration, MaxPauseDuration);

    if (bLookAroundOnPause && GetOwner())
    {
        // Pick a yaw offset to look toward (±60 degrees from current)
        const float CurrentYaw = GetOwner()->GetActorRotation().Yaw;
        LookYawTarget  = CurrentYaw + FMath::RandRange(-60.f, 60.f);
        LookYawCurrent = CurrentYaw;
    }
}

void UNpcSplineWalker::TickPause(float DeltaTime)
{
    PauseTimeRemaining -= DeltaTime;

    if (WalkState == ENpcWalkState::LookAround && GetOwner())
    {
        LookYawCurrent = FMath::FInterpTo(LookYawCurrent, LookYawTarget, DeltaTime, 80.f);
        FRotator Rot = GetOwner()->GetActorRotation();
        Rot.Yaw = LookYawCurrent;
        GetOwner()->SetActorRotation(Rot);
    }

    if (PauseTimeRemaining <= 0.f) EndPause();
}

void UNpcSplineWalker::EndPause()
{
    WalkState    = ENpcWalkState::Resuming;
    SpeedTarget  = FMath::RandRange(MinWalkSpeed, MaxWalkSpeed);
    CurrentSpeed = MinWalkSpeed * 0.3f;  // ramp up from slow
}

// ---- Speed variation -------------------------------------------------------

void UNpcSplineWalker::UpdateSpeedTarget()
{
    SpeedTarget      = FMath::RandRange(MinWalkSpeed, MaxWalkSpeed);
    SpeedTargetTimer = FMath::RandRange(4.f, 12.f);
}
