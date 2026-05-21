// ChaseAudioComponent.cpp
#include "Audio/ChaseAudioComponent.h"
#include "StaminaComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/Actor.h"

UChaseAudioComponent::UChaseAudioComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f;
}

void UChaseAudioComponent::BeginPlay()
{
    Super::BeginPlay();

    Stamina = GetOwner()->FindComponentByClass<UStaminaComponent>();

    if (HeartbeatSound)
    {
        HeartbeatAC = UGameplayStatics::SpawnSoundAttached(HeartbeatSound,
            GetOwner()->GetRootComponent());
        HeartbeatAC->SetVolumeMultiplier(0.f);
    }

    if (BreathingSound)
    {
        BreathingAC = UGameplayStatics::SpawnSoundAttached(BreathingSound,
            GetOwner()->GetRootComponent());
        BreathingAC->SetVolumeMultiplier(0.f);
    }
}

void UChaseAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    // Update nearest witch distance at a reduced rate
    WitchScanTimer += DeltaTime;
    if (WitchScanTimer >= WitchScanInterval)
    {
        WitchScanTimer = 0.f;
        CachedWitchDist = GetNearestWitchDistance();
    }

    TickHeartbeat(DeltaTime);
    TickBreathing(DeltaTime);
}

void UChaseAudioComponent::TickHeartbeat(float DeltaTime)
{
    if (!HeartbeatAC) return;

    const float Dist = CachedWitchDist;

    float TargetVolume = 0.f;
    float TargetPitch  = 1.f;

    if (Dist <= HeartbeatStartDist)
    {
        const float Alpha = 1.f - FMath::Clamp(
            (Dist - HeartbeatMaxDist) / (HeartbeatStartDist - HeartbeatMaxDist),
            0.f, 1.f);

        // Exponential curve for more dramatic close-range increase
        const float Exp = Alpha * Alpha;
        TargetVolume = Exp;
        TargetPitch  = FMath::Lerp(1.f, HeartbeatMaxPitch, Exp);
    }

    CurrentHeartbeatVolume = FMath::FInterpTo(CurrentHeartbeatVolume, TargetVolume,
        DeltaTime, AudioFadeSpeed);
    CurrentHeartbeatPitch  = FMath::FInterpTo(CurrentHeartbeatPitch, TargetPitch,
        DeltaTime, AudioFadeSpeed);

    HeartbeatAC->SetVolumeMultiplier(CurrentHeartbeatVolume);
    HeartbeatAC->SetPitchMultiplier(CurrentHeartbeatPitch);
}

void UChaseAudioComponent::TickBreathing(float DeltaTime)
{
    if (!BreathingAC || !Stamina) return;

    const float StaminaPct = Stamina->GetStaminaPercent();
    float TargetVolume = 0.f;

    if (StaminaPct < BreathingStaminaThreshold)
    {
        const float Alpha = 1.f - (StaminaPct / BreathingStaminaThreshold);
        TargetVolume = Alpha;
    }

    CurrentBreathingVolume = FMath::FInterpTo(CurrentBreathingVolume, TargetVolume,
        DeltaTime, AudioFadeSpeed);

    BreathingAC->SetVolumeMultiplier(CurrentBreathingVolume);
}

float UChaseAudioComponent::GetNearestWitchDistance() const
{
    const AActor* Owner = GetOwner();
    if (!Owner) return 99999.f;

    TArray<AActor*> Actors;
    TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> Ignored = { const_cast<AActor*>(Owner) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Owner->GetActorLocation(), HeartbeatStartDist,
        ObjectTypes, AActor::StaticClass(), Ignored, Actors);

    float Nearest = 99999.f;
    for (const AActor* A : Actors)
    {
        if (A->ActorHasTag(FName("Witch")))
        {
            const float D = FVector::Dist(Owner->GetActorLocation(), A->GetActorLocation());
            Nearest = FMath::Min(Nearest, D);
        }
    }
    return Nearest;
}

void UChaseAudioComponent::PlayCaughtSting()
{
    if (CaughtSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CaughtSound,
            GetOwner()->GetActorLocation());
    }

    // Silence other loops immediately
    if (HeartbeatAC) HeartbeatAC->SetVolumeMultiplier(0.f);
    if (BreathingAC) BreathingAC->SetVolumeMultiplier(0.f);
}
