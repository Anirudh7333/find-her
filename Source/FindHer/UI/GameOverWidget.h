#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"

class UButton;
class UTextBlock;
class UImage;

/**
 * Caught / Game Over screen.
 *
 * Visual (full-screen dark overlay, fade-in from black):
 *   ┌─────────────────────────────────────────────────┐
 *   │                                                 │
 *   │   SHE CAUGHT YOU                                │ Cormorant Garamond 72pt
 *   │                                                 │
 *   │   You survived for 3:47                         │ Inter Light 18pt, amber
 *   │   2 of 5 clues found                            │ Inter Light 14pt, grey
 *   │                                                 │
 *   │   [ TRY AGAIN ]         [ MAIN MENU ]           │
 *   │                                                 │
 *   └─────────────────────────────────────────────────┘
 *
 * Blueprint subclass: WBP_GameOver
 */
UCLASS(Abstract)
class FINDHER_API UGameOverWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeOnInitialized() override;

    /** Called by AFindHerHUD::ShowGameOver() */
    UFUNCTION(BlueprintCallable, Category="GameOver")
    void SetSurvivalTime(float Seconds);

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_TryAgain;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_MainMenu;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Header;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_SurvivalTime;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_CluesFound;

    // ---- Blueprint animation ----
    UFUNCTION(BlueprintImplementableEvent, Category="GameOver")
    void OnRevealAnimationStart();

    UFUNCTION(BlueprintImplementableEvent, Category="GameOver")
    void OnTryAgainClicked();

    UFUNCTION(BlueprintImplementableEvent, Category="GameOver")
    void OnMainMenuClicked();

protected:
    UFUNCTION() void TryAgain_Clicked();
    UFUNCTION() void MainMenu_Clicked();

private:
    static FText FormatTime(float Seconds);
};
