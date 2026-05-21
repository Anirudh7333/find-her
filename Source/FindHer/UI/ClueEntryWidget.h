#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Clues/FindHerClueTypes.h"
#include "ClueEntryWidget.generated.h"

class UClueDataAsset;
class UImage;
class UTextBlock;
class UButton;
class URichTextBlock;

/**
 * Single clue entry in the Clues tab grid.
 * Blueprint: WBP_ClueEntry
 *
 * Layout:
 *  [Thumbnail 128×128] | [Title]
 *                        [Type badge: PHOTO / AUDIO / OBJECT / MEMORY]
 *                        [Description excerpt — 2 lines]
 *                        [Trait unlocked badge (if any)]
 *
 * Clicking the entry plays the clue media (audio playback or image fullscreen).
 */
UCLASS(Abstract)
class FINDHER_API UClueEntryWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Call after creating this widget to populate from a clue record */
    UFUNCTION(BlueprintCallable, Category="ClueEntry")
    void PopulateFromClue(UClueDataAsset* ClueAsset, bool bIsNew = false);

    UFUNCTION(BlueprintPure, Category="ClueEntry")
    UClueDataAsset* GetClueAsset() const { return BoundClue; }

    // ---- Blueprint events ----

    UFUNCTION(BlueprintImplementableEvent, Category="ClueEntry")
    void OnPopulated(UClueDataAsset* ClueAsset, bool bIsNew);

    UFUNCTION(BlueprintImplementableEvent, Category="ClueEntry")
    void OnClueExpanded();   // play fullscreen media

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UImage* Thumbnail;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UTextBlock* ClueTitle;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UTextBlock* ClueTypeBadge;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UTextBlock* ClueDescription;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* TraitBadge;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UImage* NewIndicatorDot;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* ExpandButton;

    // ---- Type badge colors ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ClueEntry|Style")
    FLinearColor PhotoColor    = FLinearColor(0.2f, 0.5f, 1.f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ClueEntry|Style")
    FLinearColor AudioColor    = FLinearColor(0.4f, 0.85f, 0.4f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ClueEntry|Style")
    FLinearColor ObjectColor   = FLinearColor(1.f, 0.75f, 0.1f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ClueEntry|Style")
    FLinearColor MemoryColor   = FLinearColor(0.8f, 0.3f, 1.f);

protected:
    virtual void NativeOnInitialized() override;

    UFUNCTION()
    void OnExpandClicked();

private:
    UPROPERTY()
    UClueDataAsset* BoundClue;

    FLinearColor TypeToColor(EClueType Type) const;
    FText TypeToLabel(EClueType Type) const;
};
