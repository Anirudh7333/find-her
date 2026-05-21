// FlashbackComponent.cpp
#include "Cinematics/FlashbackComponent.h"
#include "Cinematics/CinematicManager.h"
#include "Clues/ClueSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"

UFlashbackComponent::UFlashbackComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UFlashbackComponent::BeginPlay()
{
    Super::BeginPlay();

    UGameInstance* GI = GetWorld() ? GetWorld()->GetGameInstance() : nullptr;
    if (UClueSubsystem* CS = GI ? GI->GetSubsystem<UClueSubsystem>() : nullptr)
        CS->OnClueCollected.AddDynamic(this, &UFlashbackComponent::OnClueCollected);
}

void UFlashbackComponent::EndPlay(EEndPlayReason::Type Reason)
{
    UGameInstance* GI = GetWorld() ? GetWorld()->GetGameInstance() : nullptr;
    if (UClueSubsystem* CS = GI ? GI->GetSubsystem<UClueSubsystem>() : nullptr)
        CS->OnClueCollected.RemoveDynamic(this, &UFlashbackComponent::OnClueCollected);

    Super::EndPlay(Reason);
}

// ---------------------------------------------------------------------------

void UFlashbackComponent::OnClueCollected(UClueDataAsset* ClueAsset, ERevealedTrait RevealedTrait)
{
    if (!bFlashbacksEnabled) return;

    UCinematicManager* CM = UCinematicManager::Get(this);
    if (!CM || CM->IsPlayingCinematic()) return;

    const float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastFlashbackTime < Cooldown) return;

    const int32 FlashbackIdx = MapClueToFlashback(ClueAsset, RevealedTrait);
    if (FlashbackIdx < 0) return;

    PendingIndex = FlashbackIdx;

    GetWorld()->GetTimerManager().SetTimer(DelayHandle,
        this, &UFlashbackComponent::TriggerFlashback, TriggerDelay, false);
}

void UFlashbackComponent::TriggerFlashback()
{
    if (PendingIndex < 0) return;

    UCinematicManager* CM = UCinematicManager::Get(this);
    if (!CM || CM->IsPlayingCinematic()) return;

    LastFlashbackTime = GetWorld()->GetTimeSeconds();
    CM->PlayFlashback(PendingIndex);
    PendingIndex = -1;
}

int32 UFlashbackComponent::MapClueToFlashback_Implementation(UClueDataAsset* ClueAsset, ERevealedTrait RevealedTrait) const
{
    // Default: map trait enum to flashback index 0-4 (None → -1, SilverPendant → 0, ...).
    const int32 Idx = (int32)RevealedTrait - 1;
    if (Idx >= 0 && Idx <= 4)
        return Idx;
    return -1;
}
