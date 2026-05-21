// FindHerCameraManager.cpp
#include "Camera/FindHerCameraManager.h"
#include "Movement/ParkourComponent.h"
#include "StaminaComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

AFindHerCameraManager::AFindHerCameraManager()
{
    DefaultFOV = FOV_Walk;
}

void AFindHerCameraManager::UpdateCamera(float DeltaTime)
{
    Super::UpdateCamera(DeltaTime);

    // Cache component refs on first valid tick
    if (!Parkour && PCOwner)
    {
        if (APawn* Pawn = PCOwner->GetPawn())
        {
            Parkour = Pawn->FindComponentByClass<UParkourComponent>();
            Stamina = Pawn->FindComponentByClass<UStaminaComponent>();
        }
    }

    // --- FOV ---
    const float TargetFOV = ComputeTargetFOV();
    CurrentFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaTime, FOVInterpSpeed);
    SetFOV(CurrentFOV);

    // --- Post process ---
    ApplyPostProcessParams(DeltaTime);
}

float AFindHerCameraManager::ComputeTargetFOV() const
{
    if (Parkour)
    {
        const EParkourState PS = Parkour->GetParkourState();
        if (PS == EParkourState::WallRunning) return FOV_WallRun;
        if (PS == EParkourState::InCover || PS == EParkourState::Peeking) return FOV_Hidden;
    }

    const float Speed = GetOwnerSpeed();

    if (Speed >= 700.f) return FOV_Sprint;
    if (Speed >= 400.f) return FOV_Jog;
    return FOV_Walk;
}

void AFindHerCameraManager::ApplyPostProcessParams(float DeltaTime)
{
    const float Speed = GetOwnerSpeed();
    const float SpeedRatio = FMath::Clamp(Speed / ChromaMaxSpeed, 0.f, 1.f);
    const float TargetChroma = SpeedRatio * MaxChromaIntensity;

    CurrentChromaIntensity = FMath::FInterpTo(CurrentChromaIntensity, TargetChroma,
        DeltaTime, 4.f);

    if (CurrentChromaIntensity > 0.01f)
    {
        FPostProcessSettings PPSettings;
        PPSettings.bOverride_SceneFringeIntensity = true;
        PPSettings.SceneFringeIntensity = CurrentChromaIntensity;
        AddCachedPPBlend(PPSettings, 1.f);
    }
}

float AFindHerCameraManager::GetOwnerSpeed() const
{
    if (!PCOwner) return 0.f;
    const APawn* Pawn = PCOwner->GetPawn();
    if (!Pawn) return 0.f;
    return Pawn->GetVelocity().Size2D();
}

// ---------------------------------------------------------------------------
// Shakes
// ---------------------------------------------------------------------------

void AFindHerCameraManager::PlayLandingShake(float FallSpeed)
{
    if (!LandingShakeClass) return;

    // Scale shake intensity by fall speed
    const float Scale = FMath::Clamp(FallSpeed / 1200.f, 0.2f, 1.5f);
    StartCameraShake(LandingShakeClass, Scale);
}

void AFindHerCameraManager::PlayChaseShake()
{
    if (!ChaseShakeClass || ActiveChaseShake) return;
    ActiveChaseShake = StartCameraShake(ChaseShakeClass, 1.f);
}

void AFindHerCameraManager::StopChaseShake()
{
    if (!ActiveChaseShake) return;
    StopCameraShake(ActiveChaseShake, true);
    ActiveChaseShake = nullptr;
}
