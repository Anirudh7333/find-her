#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Settings/FindHerSettings.h"
#include "SettingsWidget.generated.h"

class UButton;
class UCheckBox;
class USlider;
class UComboBoxString;
class UTextBlock;
class UWidgetSwitcher;

/**
 * Settings panel with four sections (tab switcher):
 *   [0] AUDIO     — Master / Music / SFX volume sliders
 *   [1] GAMEPLAY  — Chase Difficulty dropdown
 *   [2] DISPLAY   — Motion blur toggle, (future: resolution, vsync)
 *   [3] ACCESSIBILITY — Subtitles, subtitle size, colorblind mode, camera shake
 *
 * Changes are applied immediately via UFindHerSettings::ApplyAndSave().
 * "Back" returns to whichever screen opened settings (pause or main menu).
 *
 * Blueprint subclass: WBP_Settings
 */
UCLASS(Abstract)
class FINDHER_API USettingsWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct()     override;

    // ---- Tab navigation ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UWidgetSwitcher* SectionSwitcher;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Tab_Audio;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Tab_Gameplay;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Tab_Display;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Tab_Accessibility;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* Btn_Back;

    // ---- Audio ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    USlider* Slider_Master;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    USlider* Slider_Music;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    USlider* Slider_SFX;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_MasterValue;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_MusicValue;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_SFXValue;

    // ---- Gameplay ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UComboBoxString* Combo_Difficulty;

    // ---- Display ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UCheckBox* Check_MotionBlur;

    // ---- Accessibility ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UCheckBox* Check_Subtitles;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    USlider* Slider_SubtitleSize;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* Txt_SubtitleSizeValue;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UComboBoxString* Combo_ColorBlind;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UCheckBox* Check_CameraShake;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UCheckBox* Check_HighContrast;

protected:
    UFUNCTION() void OnTab_Audio();
    UFUNCTION() void OnTab_Gameplay();
    UFUNCTION() void OnTab_Display();
    UFUNCTION() void OnTab_Accessibility();
    UFUNCTION() void OnBack();

    UFUNCTION() void OnMasterChanged(float Value);
    UFUNCTION() void OnMusicChanged(float Value);
    UFUNCTION() void OnSFXChanged(float Value);

    UFUNCTION() void OnDifficultyChanged(FString Selected, ESelectInfo::Type SelectType);

    UFUNCTION() void OnMotionBlurChanged(bool bIsChecked);
    UFUNCTION() void OnSubtitlesChanged(bool bIsChecked);
    UFUNCTION() void OnSubtitleSizeChanged(float Value);
    UFUNCTION() void OnColorBlindChanged(FString Selected, ESelectInfo::Type SelectType);
    UFUNCTION() void OnCameraShakeChanged(bool bIsChecked);
    UFUNCTION() void OnHighContrastChanged(bool bIsChecked);

private:
    void LoadFromSettings();
    void ApplyVolumes();
    void UpdateSliderLabel(UTextBlock* Label, float Value, int32 Percent = -1) const;
    UFindHerSettings* GetSettings() const;
};
