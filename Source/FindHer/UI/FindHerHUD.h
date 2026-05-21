#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Clues/FindHerClueTypes.h"
#include "FindHerHUD.generated.h"

class UHUDWidget;
class UMainMenuWidget;
class UPauseMenuWidget;
class USettingsWidget;
class UAccusationWidget;
class UGameOverWidget;
class UPhoneWidget;
class USubtitleWidget;
class AWomanCharacter;
class UClueDataAsset;

/**
 * Master HUD controller for Find Her.
 * Set as HUDClass on BP_FindHerPlayerController (Details → HUD Class).
 *
 * Manages widget lifecycle: creates all widgets at BeginPlay,
 * shows/hides them based on game state. Only one "screen" (menu/pause/game-over)
 * is visible at a time; the in-game HUD persists underneath.
 *
 * Blueprint subclass: BP_FindHerHUD — assign all widget class references there.
 */
UCLASS()
class FINDHER_API AFindHerHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;

    // ---- Screen transitions ----

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowMainMenu();

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowGameHUD();

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowPauseMenu();

    UFUNCTION(BlueprintCallable, Category="HUD")
    void HidePauseMenu();

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowSettings(bool bFromPauseMenu = false);

    UFUNCTION(BlueprintCallable, Category="HUD")
    void HideSettings();

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowGameOver(float SurvivalTimeSeconds);

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowAccusation(AWomanCharacter* AccusedCharacter);

    UFUNCTION(BlueprintCallable, Category="HUD")
    void HideAccusation();

    // ---- Reactive notifications ----

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowClueNotification(UClueDataAsset* Clue);

    UFUNCTION(BlueprintCallable, Category="HUD")
    void ShowSubtitle(const FText& Text, float Duration,
        FLinearColor Color = FLinearColor::White);

    // ---- Cinematic overlay (letterbox + fade) ----

    /** Show/hide 2.39:1 letterbox bars. Animated in Blueprint via OnLetterboxChanged. */
    UFUNCTION(BlueprintCallable, Category="HUD|Cinematic")
    void ShowLetterbox(bool bShow, float AnimDuration = 0.5f);

    /** Fade entire screen to black. Uses PlayerCameraManager::SetManualCameraFade. */
    UFUNCTION(BlueprintCallable, Category="HUD|Cinematic")
    void FadeToBlack(float Duration);

    /** Fade screen back from black. */
    UFUNCTION(BlueprintCallable, Category="HUD|Cinematic")
    void FadeFromBlack(float Duration);

    /** Override in BP_FindHerHUD to animate the letterbox bars widget. */
    UFUNCTION(BlueprintImplementableEvent, Category="HUD|Cinematic")
    void OnLetterboxChanged(bool bVisible, float AnimDuration);

    // ---- Phone ----

    UFUNCTION(BlueprintCallable, Category="HUD")
    void TogglePhone();

    UFUNCTION(BlueprintPure, Category="HUD")
    UPhoneWidget* GetPhoneWidget() const { return PhoneWidgetInstance; }

    UFUNCTION(BlueprintPure, Category="HUD")
    UHUDWidget* GetHUDWidget() const { return HUDWidgetInstance; }

    // ---- Widget class assignments (set in BP_FindHerHUD) ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UHUDWidget> HUDWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UMainMenuWidget> MainMenuWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UPauseMenuWidget> PauseMenuWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<USettingsWidget> SettingsWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UAccusationWidget> AccusationWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UGameOverWidget> GameOverWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<UPhoneWidget> PhoneWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Classes")
    TSubclassOf<USubtitleWidget> SubtitleWidgetClass;

private:
    void CreateAllWidgets();
    void HideAllScreenWidgets();

    template<typename T>
    T* CreateAndAddWidget(TSubclassOf<T> WidgetClass, int32 ZOrder = 0);

    UPROPERTY() UHUDWidget*       HUDWidgetInstance    = nullptr;
    UPROPERTY() UMainMenuWidget*  MainMenuInstance     = nullptr;
    UPROPERTY() UPauseMenuWidget* PauseMenuInstance    = nullptr;
    UPROPERTY() USettingsWidget*  SettingsInstance     = nullptr;
    UPROPERTY() UAccusationWidget* AccusationInstance  = nullptr;
    UPROPERTY() UGameOverWidget*  GameOverInstance     = nullptr;
    UPROPERTY() UPhoneWidget*     PhoneWidgetInstance  = nullptr;
    UPROPERTY() USubtitleWidget*  SubtitleInstance     = nullptr;

    bool bSettingsFromPause = false;
};
