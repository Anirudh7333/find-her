// PauseMenuWidget.cpp
#include "UI/PauseMenuWidget.h"
#include "UI/FindHerHUD.h"
#include "Components/Button.h"
#include "GameFramework/PlayerController.h"

void UPauseMenuWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    if (Btn_Resume)     Btn_Resume->OnClicked.AddDynamic(this, &UPauseMenuWidget::Btn_Resume_Clicked);
    if (Btn_Settings)   Btn_Settings->OnClicked.AddDynamic(this, &UPauseMenuWidget::Btn_Settings_Clicked);
    if (Btn_QuitToMenu) Btn_QuitToMenu->OnClicked.AddDynamic(this, &UPauseMenuWidget::Btn_QuitToMenu_Clicked);
}

void UPauseMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    // Set focus to Resume button for controller support
    if (Btn_Resume) Btn_Resume->SetKeyboardFocus();
}

FReply UPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    // Escape or Pause also resumes
    if (InKeyEvent.GetKey() == EKeys::Escape || InKeyEvent.GetKey() == EKeys::Gamepad_Special_Right)
    {
        Btn_Resume_Clicked();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UPauseMenuWidget::Btn_Resume_Clicked()
{
    if (AFindHerHUD* HUD = Cast<AFindHerHUD>(GetOwningPlayer()->GetHUD()))
    {
        HUD->HidePauseMenu();
    }
    OnResumeClicked();
}

void UPauseMenuWidget::Btn_Settings_Clicked()
{
    if (AFindHerHUD* HUD = Cast<AFindHerHUD>(GetOwningPlayer()->GetHUD()))
    {
        HUD->ShowSettings(true);
    }
    OnSettingsClicked();
}

void UPauseMenuWidget::Btn_QuitToMenu_Clicked()
{
    OnQuitToMenuClicked();
    // Blueprint handles the actual level transition (open MainMenu level)
}
