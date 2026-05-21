// ParkourComponent.cpp
#include "Movement/ParkourComponent.h"
#include "Movement/WallRunComponent.h"
#include "Movement/MantleComponent.h"
#include "Movement/CoverComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"

UParkourComponent::UParkourComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

void UParkourComponent::BeginPlay()
{
    Super::BeginPlay();

    AActor* Owner = GetOwner();
    WallRun = Owner->FindComponentByClass<UWallRunComponent>();
    Mantle   = Owner->FindComponentByClass<UMantleComponent>();
    Cover    = Owner->FindComponentByClass<UCoverComponent>();
}

void UParkourComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (bGapGlideActive)
    {
        TickGapGlide(DeltaTime);
    }
}

// ---------------------------------------------------------------------------
// State management
// ---------------------------------------------------------------------------

void UParkourComponent::RequestState(EParkourState NewState, EWallRunSide Side)
{
    if (CurrentState == NewState) return;

    // Conflict rules: mantling blocks wall-run and vice versa
    if (NewState == EParkourState::WallRunning && CurrentState == EParkourState::Mantling) return;
    if (NewState == EParkourState::Mantling    && CurrentState == EParkourState::WallRunning) return;

    const EParkourState Old = CurrentState;
    CurrentState    = NewState;
    CurrentWallSide = (NewState == EParkourState::WallRunning) ? Side : EWallRunSide::None;

    if (NewState == EParkourState::GapGliding)
    {
        bGapGlideActive = true;
        GapGlideTimer   = 0.f;

        if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
        {
            Char->GetCharacterMovement()->GravityScale = GapGlideGravityScale;
        }
    }

    OnParkourStateChanged.Broadcast(Old, NewState);
}

void UParkourComponent::ClearState(EParkourState StateToClear)
{
    if (CurrentState != StateToClear) return;

    const EParkourState Old = CurrentState;
    CurrentState    = EParkourState::None;
    CurrentWallSide = EWallRunSide::None;

    if (bGapGlideActive)
    {
        EndGapGlide();
    }

    OnParkourStateChanged.Broadcast(Old, EParkourState::None);
}

float UParkourComponent::GetEffectiveSpeedFactor() const
{
    switch (CurrentState)
    {
    case EParkourState::WallRunning: return 1.15f;
    case EParkourState::GapGliding:  return 1.05f;
    case EParkourState::Peeking:     return 0.0f;
    case EParkourState::InCover:     return 0.0f;
    default:                         return 1.0f;
    }
}

// ---------------------------------------------------------------------------
// Gap jump assist
// ---------------------------------------------------------------------------

bool UParkourComponent::TryGapJumpAssist()
{
    // Already gliding or in a conflicting state
    if (CurrentState != EParkourState::None && CurrentState != EParkourState::WallRunning)
        return false;

    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    // Must be airborne (jumped from a rooftop edge)
    if (Char->GetCharacterMovement()->IsMovingOnGround()) return false;

    const FVector Target = FindGapLandingTarget();
    if (Target.IsZero()) return false;

    // Compute a flat velocity that reaches Target in GapGlideDuration seconds
    const FVector Delta = Target - Char->GetActorLocation();
    const FVector HorizVel = FVector(Delta.X, Delta.Y, 0.f) / GapGlideDuration;
    const float   VertVel  = Delta.Z / GapGlideDuration - 0.5f * 980.f * GapGlideGravityScale * GapGlideDuration;

    FVector LaunchVelocity = HorizVel;
    LaunchVelocity.Z = VertVel;
    Char->LaunchCharacter(LaunchVelocity, true, true);

    RequestState(EParkourState::GapGliding);
    return true;
}

void UParkourComponent::TickGapGlide(float DeltaTime)
{
    GapGlideTimer += DeltaTime;

    if (GapGlideTimer >= GapGlideDuration)
    {
        EndGapGlide();
        return;
    }

    // Land early if we touch ground
    if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
    {
        if (Char->GetCharacterMovement()->IsMovingOnGround())
        {
            EndGapGlide();
        }
    }
}

void UParkourComponent::EndGapGlide()
{
    bGapGlideActive = false;
    GapGlideTimer   = 0.f;

    if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
    {
        Char->GetCharacterMovement()->GravityScale = 1.f;
    }

    if (CurrentState == EParkourState::GapGliding)
    {
        const EParkourState Old = CurrentState;
        CurrentState = EParkourState::None;
        OnParkourStateChanged.Broadcast(Old, EParkourState::None);
    }
}

FVector UParkourComponent::FindGapLandingTarget() const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return FVector::ZeroVector;

    const FVector Origin = Char->GetActorLocation();
    const FVector Forward = Char->GetActorForwardVector();

    // Sweep forward for a flat surface the player can land on
    FHitResult Hit;
    const FVector TraceEnd = Origin + Forward * GapScanRange + FVector(0, 0, -500.f);

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Char);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Origin, TraceEnd,
        ECC_WorldStatic, Params);

    if (bHit && Hit.Normal.Z > 0.7f) // roughly flat surface
    {
        return Hit.ImpactPoint;
    }

    return FVector::ZeroVector;
}
