// AdaptiveMusicComponent.cpp
#include "Audio/AdaptiveMusicComponent.h"
#include "Audio/FindHerAudioManager.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

UAdaptiveMusicComponent::UAdaptiveMusicComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.f; // every frame for smooth interp
}

void UAdaptiveMusicComponent::BeginPlay()
{
    Super::BeginPlay();

    if (!MusicMetaSound) return;

    MusicAC = UGameplayStatics::SpawnSoundAttached(MusicMetaSound,
        GetOwner()->GetRootComponent(), NAME_None,
        FVector::ZeroVector, EAttachLocation::SnapToTarget,
        false, 1.f, 1.f, 0.f, nullptr, nullptr, false);

    if (MusicAC)
    {
        MusicAC->SetBoolParameter(Param_MusicEnabled, true);
    }
}

void UAdaptiveMusicComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (!MusicAC) return;

    TickDistanceScan(DeltaTime);
    TickPhaseTransition(DeltaTime);
    TickParameterInterp(DeltaTime);
}

// ---------------------------------------------------------------------------

void UAdaptiveMusicComponent::TickDistanceScan(float DeltaTime)
{
    ScanTimer += DeltaTime;
    if (ScanTimer < ScanInterval) return;
    ScanTimer = 0.f;
    CachedWitchDist = GetNearestWitchDistance();
}

void UAdaptiveMusicComponent::TickPhaseTransition(float DeltaTime)
{
    if (CurrentPhase == EMusicPhase::Reunion ||
        CurrentPhase == EMusicPhase::Caught  ||
        CurrentPhase == EMusicPhase::Silent  ||
        CurrentPhase == EMusicPhase::MainMenu) return;

    const float Dist = CachedWitchDist;

    if (Dist <= ChaseStartDist)
    {
        ChaseReleaseTimer = 0.f;
        if (CurrentPhase != EMusicPhase::Chase) SetPhase(EMusicPhase::Chase);

        // Chase level peaks at ChaseMaxDist
        TargetChaseLevel   = 1.f - FMath::Clamp(
            (Dist - ChaseMaxDist) / (ChaseStartDist - ChaseMaxDist), 0.f, 1.f);
        TargetTensionLevel = 1.f;
    }
    else if (Dist <= TensionStartDist)
    {
        // In chase → wait for release delay before stepping down
        if (CurrentPhase == EMusicPhase::Chase)
        {
            ChaseReleaseTimer += DeltaTime;
            if (ChaseReleaseTimer < ChaseReleaseDelay)
            {
                TargetChaseLevel = FMath::Max(0.f, TargetChaseLevel - DeltaTime * 0.5f);
                return;
            }
        }
        SetPhase(EMusicPhase::Tension);
        TargetTensionLevel = 1.f - FMath::Clamp(
            (Dist - ChaseStartDist) / (TensionStartDist - ChaseStartDist), 0.f, 1.f);
        TargetChaseLevel   = 0.f;
        ChaseReleaseTimer  = 0.f;
    }
    else
    {
        ChaseReleaseTimer = 0.f;
        SetPhase(EMusicPhase::Exploration);
        TargetTensionLevel = 0.f;
        TargetChaseLevel   = 0.f;
    }
}

void UAdaptiveMusicComponent::TickParameterInterp(float DeltaTime)
{
    bool bChanged = false;

    const float NewTension = FMath::FInterpTo(TensionLevel, TargetTensionLevel,
        DeltaTime, ParameterInterpSpeed);
    const float NewChase   = FMath::FInterpTo(ChaseLevel, TargetChaseLevel,
        DeltaTime, ParameterInterpSpeed);

    if (!FMath::IsNearlyEqual(NewTension, TensionLevel, 0.001f) ||
        !FMath::IsNearlyEqual(NewChase,   ChaseLevel,   0.001f))
    {
        TensionLevel = NewTension;
        ChaseLevel   = NewChase;
        SendParameters();
    }
}

void UAdaptiveMusicComponent::SendParameters()
{
    if (!MusicAC) return;
    MusicAC->SetFloatParameter(Param_TensionLevel, TensionLevel);
    MusicAC->SetFloatParameter(Param_ChaseLevel,   ChaseLevel);
}

// ---------------------------------------------------------------------------
// External control
// ---------------------------------------------------------------------------

void UAdaptiveMusicComponent::TriggerReunion()
{
    SetPhase(EMusicPhase::Reunion);
    TargetTensionLevel = 0.f;
    TargetChaseLevel   = 0.f;
    if (MusicAC) MusicAC->SetTriggerParameter(Param_ReunionTrigger);
}

void UAdaptiveMusicComponent::SetMusicEnabled(bool bEnabled)
{
    if (MusicAC) MusicAC->SetBoolParameter(Param_MusicEnabled, bEnabled);
}

void UAdaptiveMusicComponent::ForcePhase(EMusicPhase Phase)
{
    SetPhase(Phase);
}

void UAdaptiveMusicComponent::SetPhase(EMusicPhase NewPhase)
{
    if (CurrentPhase == NewPhase) return;
    const EMusicPhase Old = CurrentPhase;
    CurrentPhase = NewPhase;
    OnMusicPhaseChanged.Broadcast(Old, NewPhase);
}

float UAdaptiveMusicComponent::GetNearestWitchDistance() const
{
    const AActor* Owner = GetOwner();
    if (!Owner) return 99999.f;

    TArray<AActor*> Actors;
    TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> Ignored = { const_cast<AActor*>(Owner) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Owner->GetActorLocation(), TensionStartDist + 100.f,
        ObjectTypes, AActor::StaticClass(), Ignored, Actors);

    float Nearest = 99999.f;
    for (const AActor* A : Actors)
    {
        if (A->ActorHasTag(FName("Witch")))
        {
            Nearest = FMath::Min(Nearest,
                FVector::Dist(Owner->GetActorLocation(), A->GetActorLocation()));
        }
    }
    return Nearest;
}
