// LightningRevealSystem.cpp
#include "Mechanics/LightningRevealSystem.h"
#include "Components/DirectionalLightComponent.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Materials/MaterialParameterCollection.h"
#include "Kismet/GameplayStatics.h"

ALightningRevealSystem::ALightningRevealSystem()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ALightningRevealSystem::BeginPlay()
{
    Super::BeginPlay();
    ScheduleNextStrike();

    // Ensure MPC starts clean
    SetMPCScalar("LightningRevealIntensity", 0.f);
    SetMPCScalar("GhostIntensity", 0.f);
}

void ALightningRevealSystem::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    switch (Phase)
    {
    case EStrikePhase::Flashing:
        PhaseTimer -= DeltaTime;
        if (PhaseTimer <= 0.f)
        {
            // Flash over — restore light, keep reveal active
            if (StormLight) StormLight->SetIntensity(StormBaseLux);
            SetMPCScalar("LightningRevealIntensity", 1.f);
            Phase = EStrikePhase::Revealing;
            PhaseTimer = RevealDuration;
        }
        break;

    case EStrikePhase::Revealing:
        PhaseTimer -= DeltaTime;
        if (PhaseTimer <= 0.f)
        {
            // Reveal done — start ghost fade
            SetMPCScalar("LightningRevealIntensity", 0.f);
            SetMPCScalar("GhostIntensity", 1.f);
            GhostAlpha = 1.f;
            Phase = EStrikePhase::GhostFade;
            PhaseTimer = GhostFadeDuration;
        }
        break;

    case EStrikePhase::GhostFade:
        PhaseTimer -= DeltaTime;
        GhostAlpha = FMath::Clamp(PhaseTimer / GhostFadeDuration, 0.f, 1.f);
        SetMPCScalar("GhostIntensity", GhostAlpha);
        if (PhaseTimer <= 0.f)
        {
            SetMPCScalar("GhostIntensity", 0.f);
            Phase = EStrikePhase::Idle;
        }
        break;

    default: break;
    }
}

// ---------------------------------------------------------------------------

void ALightningRevealSystem::TriggerLightningStrike()
{
    if (Phase != EStrikePhase::Idle) return;

    // Flash light
    if (StormLight) StormLight->SetIntensity(FlashLux);

    Phase = EStrikePhase::Flashing;
    PhaseTimer = FlashDuration;

    // Audio — immediate crack
    if (LightningCrackSound)
        UGameplayStatics::PlaySound2D(this, LightningCrackSound, 1.f);

    // Delayed thunder
    if (ThunderSound)
    {
        FTimerDelegate ThunderDelegate;
        ThunderDelegate.BindLambda([this]()
        {
            if (ThunderSound)
                UGameplayStatics::PlaySound2D(this, ThunderSound, 0.8f);
        });
        GetWorld()->GetTimerManager().SetTimer(ThunderTimer, ThunderDelegate, ThunderDelay, false);
    }

    OnLightningStrike.Broadcast();
    ScheduleNextStrike();
}

void ALightningRevealSystem::ScheduleNextStrike()
{
    const float Delay = FMath::Max(1.f,
        StrikeInterval + FMath::RandRange(-StrikeJitter, StrikeJitter));

    GetWorld()->GetTimerManager().SetTimer(StrikeTimer,
        this, &ALightningRevealSystem::TriggerLightningStrike, Delay, false);
}

void ALightningRevealSystem::SetMPCScalar(FName Param, float Value)
{
    if (!MPC_Weather) return;
    UMaterialParameterCollectionInstance* Inst =
        GetWorld()->GetParameterCollectionInstance(MPC_Weather);
    if (Inst) Inst->SetScalarParameterValue(Param, Value);
}
