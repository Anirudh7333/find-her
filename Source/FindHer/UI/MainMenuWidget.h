#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UWidgetAnimation;

/**
 * Main menu screen.
 *
 * Visual design (Board F dark thriller):
 *   Background: fullscreen UImage playing looping material M_MainMenuCinematic
 *   (created from a Level Sequence render, or a looping video via MediaPlayer)
 *
 *   Left panel (transparent glass card, 40% width):
 *     ┌─────────────────────────────────┐
 *     │  FIND HER                       │  Cormorant Garamond 72pt, cream
 *     │  A woman is lost.               │  Inter Light 16pt, amber #E8943A
 *     │  Find her before they do.       │
 *     │                                 │
 *     │  [ NEW GAME    ]                │  Buttons: Bebas Neue 18pt
 *     │  [ CONTINUE    ]                │  Default: cream text, no background
 *     │  [ SETTINGS    ]                │  Hover: amber text + 2px left border
 *     │  [ QUIT        ]                │  Transition: slide-in 0.15s
 *     │                                 │
 *     │  v0.1.0              © 2026     │  Inter Light 10pt, dim grey
 *     └─────────────────────────────────┘
 *
 * Blueprint subclass: WBP_MainMenu
 */
UCLASS(Abstract)
class FINDHER_API UMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct() override;

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_NewGame;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Continue;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Settings;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Quit;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Title;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Tagline;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_Version;

    // ---- Animation (play in Blueprint) ----

    UPROPERTY(BlueprintReadOnly, Transient, meta=(BindWidgetAnim))
    UWidgetAnimation* Anim_FadeIn = nullptr;

    UPROPERTY(BlueprintReadOnly, Transient, meta=(BindWidgetAnim))
    UWidgetAnimation* Anim_FadeOut = nullptr;

    // ---- Blueprint events ----

    UFUNCTION(BlueprintImplementableEvent, Category="MainMenu")
    void OnNewGameClicked();    // fades out, opens game level

    UFUNCTION(BlueprintImplementableEvent, Category="MainMenu")
    void OnContinueClicked();

    UFUNCTION(BlueprintImplementableEvent, Category="MainMenu")
    void OnSettingsClicked();

    UFUNCTION(BlueprintImplementableEvent, Category="MainMenu")
    void OnQuitClicked();

    // ---- Colors (Board F palette) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MainMenu|Style")
    FLinearColor ColorDefault = FLinearColor(0.929f, 0.910f, 0.878f, 1.f); // #EDE8E0

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MainMenu|Style")
    FLinearColor ColorHover   = FLinearColor(0.910f, 0.580f, 0.227f, 1.f); // #E8943A

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="MainMenu|Style")
    FLinearColor ColorDisabled= FLinearColor(0.35f, 0.33f, 0.35f, 0.8f);

protected:
    UFUNCTION() void OnNewGame_Clicked();
    UFUNCTION() void OnContinue_Clicked();
    UFUNCTION() void OnSettings_Clicked();
    UFUNCTION() void OnQuit_Clicked();

    // Hover visual feedback
    UFUNCTION() void OnNewGame_Hovered();
    UFUNCTION() void OnContinue_Hovered();
    UFUNCTION() void OnSettings_Hovered();
    UFUNCTION() void OnQuit_Hovered();
    UFUNCTION() void OnNewGame_Unhovered();
    UFUNCTION() void OnContinue_Unhovered();
    UFUNCTION() void OnSettings_Unhovered();
    UFUNCTION() void OnQuit_Unhovered();

private:
    void BindButtonEvents();
    void SetButtonTextColor(UButton* Btn, const FLinearColor& Color) const;
    bool SaveExists() const;
};
