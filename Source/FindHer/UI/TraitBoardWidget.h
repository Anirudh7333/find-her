#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Clues/FindHerClueTypes.h"
#include "TraitBoardWidget.generated.h"

class UVerticalBox;
class UImage;
class UTextBlock;
class UCheckBox;
class UClueSubsystem;

/**
 * "Identified Traits" tab — shows all 5 traits as a detective board.
 *
 * Layout (Blueprint: WBP_TraitBoard):
 *  Title: "What I Know"
 *  ┌───────────────────────────────────────┐
 *  │ [icon] Silver Pendant     [✓ FOUND]   │
 *  │ [icon] Voice: No Echo     [✓ FOUND]   │
 *  │ [icon] Jasmine Perfume    [? LOCKED]  │
 *  │ [icon] Mole, Left Cheek   [? LOCKED]  │
 *  │ [icon] Warmer Skin Tone   [? LOCKED]  │
 *  └───────────────────────────────────────┘
 *  Progress: 2 / 5 traits identified
 *
 * Traits that are unlocked show their reveal text.
 * Locked traits show "???" and a greyed icon.
 *
 * Refreshes on OnTraitRevealed event from ClueSubsystem.
 */
UCLASS(Abstract)
class FINDHER_API UTraitBoardWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    /** Refresh all trait rows from current ClueSubsystem state */
    UFUNCTION(BlueprintCallable, Category="TraitBoard")
    void RefreshBoard();

    // ---- Blueprint events ----

    UFUNCTION(BlueprintImplementableEvent, Category="TraitBoard")
    void OnTraitUnlocked(ERevealedTrait Trait);

    // ---- Static trait metadata (define all 5 traits here for the board) ----

    struct FTraitDisplayData
    {
        ERevealedTrait  Trait;
        FString         Title;
        FString         UnlockedDescription;
        FString         LockedHint;  // cryptic hint before unlocking
    };

    static TArray<FTraitDisplayData> GetAllTraitDisplayData();

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UVerticalBox* TraitsList;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* ProgressLabel;   // "2 / 5 traits identified"

    /** Class to spawn for each trait row */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="TraitBoard")
    TSubclassOf<UUserWidget> TraitRowWidgetClass;

protected:
    UFUNCTION()
    void OnTraitRevealedCallback(ERevealedTrait Trait);

private:
    void SubscribeToSubsystem();
};
