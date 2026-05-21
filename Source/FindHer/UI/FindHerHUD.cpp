// FindHerHUD.cpp
#include "UI/FindHerHUD.h"
#include "Kismet/GameplayStatics.h"
#include "UI/HUDWidget.h"
#include "UI/MainMenuWidget.h"
#include "UI/PauseMenuWidget.h"
#include "UI/SettingsWidget.h"
#include "UI/AccusationWidget.h"
#include "UI/GameOverWidget.h"
#include "UI/PhoneWidget.h"
#include "UI/SubtitleWidget.h"
#include "Clues/ClueDataAsset.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void AFindHerHUD::BeginPlay()
{
    Super::BeginPlay();
    CreateAllWidgets();
}

// ---------------------------------------------------------------------------

void AFindHerHUD::CreateAllWidgets()
{
    HUDWidgetInstance   = CreateAndAddWidget(HUDWidgetClass,   10);
    SubtitleInstance    = CreateAndAddWidget(SubtitleWidgetClass, 20);
    PhoneWidgetInstance = CreateAndAddWidget(PhoneWidgetClass, 30);
    MainMenuInstance    = CreateAndAddWidget(MainMenuWidgetClass, 50);
    PauseMenuInstance   = CreateAndAddWidget(PauseMenuWidgetClass, 60);
    SettingsInstance    = CreateAndAddWidget(SettingsWidgetClass, 70);
    AccusationInstance  = CreateAndAddWidget(AccusationWidgetClass, 60);
    GameOverInstance    = CreateAndAddWidget(GameOverWidgetClass, 80);

    // Start with everything hidden; caller decides which screen to show
    HideAllScreenWidgets();
    if (HUDWidgetInstance) HUDWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
    if (SubtitleInstance)  SubtitleInstance->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    if (PhoneWidgetInstance) PhoneWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
}

template<typename T>
T* AFindHerHUD::CreateAndAddWidget(TSubclassOf<T> WidgetClass, int32 ZOrder)
{
    if (!WidgetClass || !PlayerOwner) return nullptr;
    T* Widget = CreateWidget<T>(PlayerOwner, WidgetClass);
    if (Widget) Widget->AddToViewport(ZOrder);
    return Widget;
}

void AFindHerHUD::HideAllScreenWidgets()
{
    auto Hide = [](UUserWidget* W)
    {
        if (W) W->SetVisibility(ESlateVisibility::Collapsed);
    };
    Hide(MainMenuInstance);
    Hide(PauseMenuInstance);
    Hide(SettingsInstance);
    Hide(AccusationInstance);
    Hide(GameOverInstance);
}

// ---------------------------------------------------------------------------
// Screen transitions
// ---------------------------------------------------------------------------

void AFindHerHUD::ShowMainMenu()
{
    HideAllScreenWidgets();
    if (HUDWidgetInstance)   HUDWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
    if (PhoneWidgetInstance) PhoneWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);

    if (MainMenuInstance)
    {
        MainMenuInstance->SetVisibility(ESlateVisibility::Visible);
    }

    if (PlayerOwner)
    {
        FInputModeUIOnly Mode;
        if (MainMenuInstance) Mode.SetWidgetToFocus(MainMenuInstance->TakeWidget());
        PlayerOwner->SetInputMode(Mode);
        PlayerOwner->SetShowMouseCursor(true);
    }
}

void AFindHerHUD::ShowGameHUD()
{
    HideAllScreenWidgets();

    if (HUDWidgetInstance)
        HUDWidgetInstance->SetVisibility(ESlateVisibility::SelfHitTestInvisible);

    if (PlayerOwner)
    {
        PlayerOwner->SetInputMode(FInputModeGameOnly());
        PlayerOwner->SetShowMouseCursor(false);
    }
}

void AFindHerHUD::ShowPauseMenu()
{
    if (PauseMenuInstance)
        PauseMenuInstance->SetVisibility(ESlateVisibility::Visible);

    if (PlayerOwner)
    {
        FInputModeGameAndUI Mode;
        PlayerOwner->SetInputMode(Mode);
        PlayerOwner->SetShowMouseCursor(true);
        UGameplayStatics::SetGamePaused(this, true);
    }
}

void AFindHerHUD::HidePauseMenu()
{
    if (PauseMenuInstance)
        PauseMenuInstance->SetVisibility(ESlateVisibility::Collapsed);
    if (SettingsInstance)
        SettingsInstance->SetVisibility(ESlateVisibility::Collapsed);

    if (PlayerOwner)
    {
        PlayerOwner->SetInputMode(FInputModeGameOnly());
        PlayerOwner->SetShowMouseCursor(false);
        UGameplayStatics::SetGamePaused(this, false);
    }
}

void AFindHerHUD::ShowSettings(bool bFromPauseMenu)
{
    bSettingsFromPause = bFromPauseMenu;
    if (PauseMenuInstance)
        PauseMenuInstance->SetVisibility(ESlateVisibility::Collapsed);
    if (SettingsInstance)
        SettingsInstance->SetVisibility(ESlateVisibility::Visible);
}

void AFindHerHUD::HideSettings()
{
    if (SettingsInstance)
        SettingsInstance->SetVisibility(ESlateVisibility::Collapsed);

    if (bSettingsFromPause)
        ShowPauseMenu();
    else
        ShowMainMenu();
}

void AFindHerHUD::ShowGameOver(float SurvivalTimeSeconds)
{
    HideAllScreenWidgets();

    if (GameOverInstance)
    {
        GameOverInstance->SetVisibility(ESlateVisibility::Visible);
        GameOverInstance->SetSurvivalTime(SurvivalTimeSeconds);
    }

    if (PlayerOwner)
    {
        FInputModeUIOnly Mode;
        PlayerOwner->SetInputMode(Mode);
        PlayerOwner->SetShowMouseCursor(true);
        UGameplayStatics::SetGamePaused(this, true);
    }
}

void AFindHerHUD::ShowAccusation(AWomanCharacter* AccusedCharacter)
{
    if (AccusationInstance)
    {
        AccusationInstance->SetVisibility(ESlateVisibility::Visible);
        AccusationInstance->SetAccusedCharacter(AccusedCharacter);
    }

    if (PlayerOwner)
    {
        FInputModeGameAndUI Mode;
        PlayerOwner->SetInputMode(Mode);
        PlayerOwner->SetShowMouseCursor(true);
    }
}

void AFindHerHUD::HideAccusation()
{
    if (AccusationInstance)
        AccusationInstance->SetVisibility(ESlateVisibility::Collapsed);

    if (PlayerOwner)
    {
        PlayerOwner->SetInputMode(FInputModeGameOnly());
        PlayerOwner->SetShowMouseCursor(false);
    }
}

void AFindHerHUD::ShowLetterbox(bool bShow, float AnimDuration)
{
    OnLetterboxChanged(bShow, AnimDuration);
}

void AFindHerHUD::FadeToBlack(float Duration)
{
    if (PlayerOwner && PlayerOwner->PlayerCameraManager)
        PlayerOwner->PlayerCameraManager->StartCameraFade(0.f, 1.f, Duration, FLinearColor::Black, false, true);
}

void AFindHerHUD::FadeFromBlack(float Duration)
{
    if (PlayerOwner && PlayerOwner->PlayerCameraManager)
        PlayerOwner->PlayerCameraManager->StartCameraFade(1.f, 0.f, Duration, FLinearColor::Black, false, false);
}

void AFindHerHUD::TogglePhone()
{
    if (PhoneWidgetInstance) PhoneWidgetInstance->TogglePhone();
}

// ---------------------------------------------------------------------------
// Reactive notifications
// ---------------------------------------------------------------------------

void AFindHerHUD::ShowClueNotification(UClueDataAsset* Clue)
{
    if (HUDWidgetInstance) HUDWidgetInstance->TriggerClueNotification(Clue);
}

void AFindHerHUD::ShowSubtitle(const FText& Text, float Duration, FLinearColor Color)
{
    if (SubtitleInstance) SubtitleInstance->ShowSubtitle(Text, Duration, Color);
}
