#include "Women/Tells/WitchTellComponent.h"
#include "Women/WomanCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

UWitchTellComponent::UWitchTellComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UWitchTellComponent::BeginPlay()
{
    Super::BeginPlay();
    OwnerWoman = Cast<AWomanCharacter>(GetOwner());
    ScheduleNextTell();
}

void UWitchTellComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (bTellActive)
    {
        TellTimer += DeltaTime;
        const float Progress = FMath::Clamp(TellTimer / TellDuration, 0.f, 1.f);

        if (IsPlayerObserving())
            bObservedThisCycle = true;

        OnTellTick(DeltaTime, Progress);

        if (TellTimer >= TellDuration)
            EndTell();
    }
    else
    {
        NextTellCountdown -= DeltaTime;
        if (NextTellCountdown <= 0.f)
            StartTell();
    }
}

float UWitchTellComponent::GetTellProgress() const
{
    return bTellActive ? FMath::Clamp(TellTimer / TellDuration, 0.f, 1.f) : 0.f;
}

void UWitchTellComponent::ScheduleNextTell()
{
    NextTellCountdown = FMath::RandRange(IntervalMin, IntervalMax);
}

void UWitchTellComponent::StartTell()
{
    bTellActive      = true;
    bObservedThisCycle = false;
    TellTimer        = 0.f;
    OnTellBegin();
}

void UWitchTellComponent::EndTell()
{
    bTellActive = false;
    OnTellEnd();
    ScheduleNextTell();
}

bool UWitchTellComponent::IsPlayerObserving() const
{
    const APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (!PC || !OwnerWoman) return false;

    FVector CamLoc; FRotator CamRot;
    PC->GetPlayerViewPoint(CamLoc, CamRot);

    const float Dist = FVector::Dist(CamLoc, OwnerWoman->GetActorLocation());
    if (Dist > ObserveRadius) return false;

    const FVector ToWitch = (OwnerWoman->GetActorLocation() - CamLoc).GetSafeNormal();
    return FVector::DotProduct(CamRot.Vector(), ToWitch) >= ObserveDotThreshold;
}
