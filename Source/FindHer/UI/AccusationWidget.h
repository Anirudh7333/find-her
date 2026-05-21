#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AccusationWidget.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UVerticalBox;
class AWomanCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAccusationResult, bool, bCorrect);

/**
 * Accusation screen — player nominates who they think the real girl is.
 *
 * Opens via the Accuse input (default: F near a woman character).
 * Displays the accused character's observable traits vs the player's
 * collected clue traits — a side-by-side comparison card.
 *
 *   ┌──────────────────────────────────────────────────┐
 *   │   ACCUSE?                                        │ Bebas Neue 36pt
 *   │                                                  │
 *   │   [CHARACTER PORTRAIT]                           │
 *   │                                                  │
 *   │   CLUE EVIDENCE                                  │
 *   │   [✓] Silver pendant         → visible / hidden  │
 *   │   [✓] No voice echo          → silent  / echoes  │
 *   │   [?] Jasmine scent          → (not collected)   │
 *   │   [?] Left cheek mole                            │
 *   │   [?] Warmer skin tone                           │
 *   │                                                  │
 *   │   [ CONFIRM ACCUSATION ]    [ CANCEL ]           │
 *   │   "Are you sure? This is your only accusation."  │
 *   └──────────────────────────────────────────────────┘
 *
 * Blueprint subclass: WBP_Accusation
 */
UCLASS(Abstract)
class FINDHER_API UAccusationWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;

    /** Called by FindHerHUD when accusation screen opens. */
    UFUNCTION(BlueprintCallable, Category="Accusation")
    void SetAccusedCharacter(AWomanCharacter* Character);

    /** Fired after the player confirms — true = correct guess. */
    UPROPERTY(BlueprintAssignable, Category="Accusation")
    FOnAccusationResult OnAccusationResult;

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Confirm;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Cancel;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Header;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_CharacterLabel;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UImage* Img_CharacterPortrait;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UVerticalBox* TraitCheckList;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Warning;

    // ---- Blueprint events ----
    UFUNCTION(BlueprintImplementableEvent, Category="Accusation")
    void OnAccused(AWomanCharacter* Character, bool bIsRealGirl);

    UFUNCTION(BlueprintImplementableEvent, Category="Accusation")
    void OnAccusationCancelled();

    /** Called with each trait row data so Blueprint can build the checklist. */
    UFUNCTION(BlueprintImplementableEvent, Category="Accusation")
    void OnAddTraitRow(const FText& TraitName, bool bClueCollected, bool bTraitMatches);

protected:
    UFUNCTION() void Confirm_Clicked();
    UFUNCTION() void Cancel_Clicked();

private:
    void PopulateTraitList();
    bool IsCorrectAccusation() const;

    UPROPERTY()
    AWomanCharacter* AccusedCharacter = nullptr;
};
