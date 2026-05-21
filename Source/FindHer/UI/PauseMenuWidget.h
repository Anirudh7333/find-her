#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenuWidget.generated.h"

class UButton;
class UTextBlock;
class URetainerBox;

/**
 * Pause menu — semi-transparent overlay on top of the frozen game.
 *
 * Visual:
 *   Full-screen RetainerBox with a blur material (M_UIBlur) at 12px radius
 *   overlaid by a centered card:
 *
 *   ┌──────────────────────────────┐
 *   │   PAUSED                     │  Bebas Neue 36pt, cream
 *   │                              │
 *   │   [ RESUME          ]        │
 *   │   [ SETTINGS        ]        │
 *   │   [ QUIT TO MENU    ]        │
 *   └──────────────────────────────┘
 *
 * Blueprint subclass: WBP_PauseMenu
 */
UCLASS(Abstract)
class FINDHER_API UPauseMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct() override;
    virtual FReply NativeOnKeyDown(const FGeometry& InGeometry,
        const FKeyEvent& InKeyEvent) override;

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Resume;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Settings;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_QuitToMenu;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    URetainerBox* BlurBox;

    // ---- Blueprint events ----

    UFUNCTION(BlueprintImplementableEvent, Category="PauseMenu")
    void OnResumeClicked();

    UFUNCTION(BlueprintImplementableEvent, Category="PauseMenu")
    void OnSettingsClicked();

    UFUNCTION(BlueprintImplementableEvent, Category="PauseMenu")
    void OnQuitToMenuClicked();

protected:
    UFUNCTION() void Btn_Resume_Clicked();
    UFUNCTION() void Btn_Settings_Clicked();
    UFUNCTION() void Btn_QuitToMenu_Clicked();
};
