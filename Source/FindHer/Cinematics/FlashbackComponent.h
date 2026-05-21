#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Clues/FindHerClueTypes.h"
#include "FlashbackComponent.generated.h"

class UClueDataAsset;

/**
 * Attach to the player character.
 * Listens to UClueSubsystem::OnClueCollected and triggers the matching
 * flashback sequence via UCinematicManager.
 *
 * Flashback index mapping (matches FLASHBACKS.md):
 *   0 — Silver Pendant   (Object clue, first collected)
 *   1 — Kitchen Song     (Audio clue)
 *   2 — Jasmine Perfume  (Object clue, second)
 *   3 — Afternoon Light  (Photo clue)
 *   4 — The Argument     (Memory clue)
 *
 * The mapping is purely by collection order of each clue type.
 * Override MapClueToFlashback() in Blueprint to customize.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Flashback Component")
class FINDHER_API UFlashbackComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFlashbackComponent();

    virtual void BeginPlay() override;
    virtual void EndPlay(EEndPlayReason::Type Reason) override;

    /**
     * Override in Blueprint to remap clue index to flashback index.
     * Default: clue index 0-4 → flashback index 0-4 (1:1).
     */
    UFUNCTION(BlueprintNativeEvent, Category="Flashback")
    int32 MapClueToFlashback(UClueDataAsset* ClueAsset, ERevealedTrait RevealedTrait) const;
    virtual int32 MapClueToFlashback_Implementation(UClueDataAsset* ClueAsset, ERevealedTrait RevealedTrait) const;

    /** Seconds after clue collection before flashback plays (gives clue notification time to show). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flashback")
    float TriggerDelay = 2.5f;

    /** Minimum seconds between two flashbacks. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flashback")
    float Cooldown = 60.f;

    /** If false, disable all flashback triggers (e.g., during chase). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flashback")
    bool bFlashbacksEnabled = true;

private:
    UFUNCTION() void OnClueCollected(UClueDataAsset* ClueAsset, ERevealedTrait RevealedTrait);

    void TriggerFlashback();

    float LastFlashbackTime = -1000.f;

    int32 PendingIndex = -1;

    FTimerHandle DelayHandle;
};
