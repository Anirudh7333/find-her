// FogManager.cpp
#include "Mechanics/FogManager.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Women/WomanCharacter.h"
#include "AI/WitchQueenController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AFogManager::AFogManager()
{
    PrimaryActorTick.bCanEverTick   = true;
    PrimaryActorTick.TickInterval   = 0.1f;
}

void AFogManager::BeginPlay()
{
    Super::BeginPlay();

    // Find the level's ExponentialHeightFog
    TArray<AActor*> FogActors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(),
        AExponentialHeightFog::StaticClass(), FogActors);
    if (FogActors.Num() > 0)
        HeightFog = Cast<AExponentialHeightFog>(FogActors[0]);

    CurrentDensity = BaseFogDensity;
    if (HeightFog)
        HeightFog->GetComponent()->SetFogDensity(CurrentDensity);
}

void AFogManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    LevelElapsedTime += DeltaTime;

    if (bIntuitionActive)
    {
        IntuitionTimer -= DeltaTime;
        if (IntuitionTimer <= 0.f)
            bIntuitionActive = false;
    }

    TargetDensity  = ComputeTargetDensity();
    CurrentDensity = FMath::FInterpTo(CurrentDensity, TargetDensity, DeltaTime, FogLerpSpeed);
    ApplyFogDensity(CurrentDensity);
}

// ---------------------------------------------------------------------------

void AFogManager::SetQueenCommandingPhase(bool bCommanding)
{
    bQueenCommanding = bCommanding;
}

void AFogManager::TriggerIntuitionPulse(float Duration)
{
    bIntuitionActive = true;
    IntuitionTimer   = Duration;
    IntuitionDuration = Duration;
}

// ---------------------------------------------------------------------------

float AFogManager::ComputeTargetDensity() const
{
    if (bQueenCommanding) return CommandingPhaseDensity;
    if (bIntuitionActive) return IntuitionFogDensity;

    float Density = BaseFogDensity;

    // Time progression — fog slowly thickens
    Density += (LevelElapsedTime / 60.f) * TimeProgressionRatePerMin;

    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return FMath::Clamp(Density, BaseFogDensity, MaxFogDensity);

    const FVector PlayerLoc = PC->GetPawn()->GetActorLocation();

    // Queen influence — denser near queen
    if (QueenController)
    {
        AActor* QueenPawn = QueenController->GetPawn();
        if (QueenPawn)
        {
            const float QueenDist = FVector::Dist(PlayerLoc, QueenPawn->GetActorLocation());
            const float QueenFactor = 1.f - FMath::Clamp(QueenDist / QueenInfluenceRadius, 0.f, 1.f);
            Density += QueenFactor * (MaxFogDensity - BaseFogDensity) * 0.7f;
        }
    }

    // Real girl clearing — lighter near real girl (subtle tell)
    if (RealGirlActor)
    {
        const float GirlDist = FVector::Dist(PlayerLoc, RealGirlActor->GetActorLocation());
        if (GirlDist < RealGirlClearRadius)
        {
            const float ClearFactor = 1.f - GirlDist / RealGirlClearRadius;
            Density -= ClearFactor * (BaseFogDensity * 0.5f);  // subtle — max 50% reduction
        }
    }

    return FMath::Clamp(Density, IntuitionFogDensity, MaxFogDensity);
}

void AFogManager::ApplyFogDensity(float Density)
{
    if (HeightFog)
        HeightFog->GetComponent()->SetFogDensity(Density);

    // Normalize for MPC
    const float Norm = FMath::Clamp(
        (Density - IntuitionFogDensity) / (MaxFogDensity - IntuitionFogDensity), 0.f, 1.f);
    SetMPCScalar("FogDensityNorm", Norm);
}

void AFogManager::SetMPCScalar(FName Param, float Value)
{
    if (!MPC_Fog) return;
    UMaterialParameterCollectionInstance* Inst = GetWorld()->GetParameterCollectionInstance(MPC_Fog);
    if (Inst) Inst->SetScalarParameterValue(Param, Value);
}
