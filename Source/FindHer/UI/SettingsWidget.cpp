// SettingsWidget.cpp
#include "UI/SettingsWidget.h"
#include "UI/FindHerHUD.h"
#include "Settings/FindHerSettings.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Components/ComboBoxString.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Sound/SoundMix.h"
#include "Kismet/GameplayStatics.h"

static const TArray<FString> DifficultyOptions = { TEXT("Easy"), TEXT("Normal"), TEXT("Hard") };
static const TArray<FString> ColorBlindOptions = { TEXT("None"), TEXT("Deuteranopia"), TEXT("Protanopia"), TEXT("Tritanopia") };

void USettingsWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    // Tab buttons
    if (Tab_Audio)         Tab_Audio->OnClicked.AddDynamic(this, &USettingsWidget::OnTab_Audio);
    if (Tab_Gameplay)      Tab_Gameplay->OnClicked.AddDynamic(this, &USettingsWidget::OnTab_Gameplay);
    if (Tab_Display)       Tab_Display->OnClicked.AddDynamic(this, &USettingsWidget::OnTab_Display);
    if (Tab_Accessibility) Tab_Accessibility->OnClicked.AddDynamic(this, &USettingsWidget::OnTab_Accessibility);
    if (Btn_Back)          Btn_Back->OnClicked.AddDynamic(this, &USettingsWidget::OnBack);

    // Audio
    if (Slider_Master) Slider_Master->OnValueChanged.AddDynamic(this, &USettingsWidget::OnMasterChanged);
    if (Slider_Music)  Slider_Music->OnValueChanged.AddDynamic(this, &USettingsWidget::OnMusicChanged);
    if (Slider_SFX)    Slider_SFX->OnValueChanged.AddDynamic(this, &USettingsWidget::OnSFXChanged);

    // Gameplay
    if (Combo_Difficulty)
    {
        for (const FString& S : DifficultyOptions) Combo_Difficulty->AddOption(S);
        Combo_Difficulty->OnSelectionChanged.AddDynamic(this, &USettingsWidget::OnDifficultyChanged);
    }

    // Display
    if (Check_MotionBlur) Check_MotionBlur->OnCheckStateChanged.AddDynamic(this, &USettingsWidget::OnMotionBlurChanged);

    // Accessibility
    if (Check_Subtitles)    Check_Subtitles->OnCheckStateChanged.AddDynamic(this, &USettingsWidget::OnSubtitlesChanged);
    if (Slider_SubtitleSize)Slider_SubtitleSize->OnValueChanged.AddDynamic(this, &USettingsWidget::OnSubtitleSizeChanged);
    if (Combo_ColorBlind)
    {
        for (const FString& S : ColorBlindOptions) Combo_ColorBlind->AddOption(S);
        Combo_ColorBlind->OnSelectionChanged.AddDynamic(this, &USettingsWidget::OnColorBlindChanged);
    }
    if (Check_CameraShake)  Check_CameraShake->OnCheckStateChanged.AddDynamic(this, &USettingsWidget::OnCameraShakeChanged);
    if (Check_HighContrast) Check_HighContrast->OnCheckStateChanged.AddDynamic(this, &USettingsWidget::OnHighContrastChanged);
}

void USettingsWidget::NativeConstruct()
{
    Super::NativeConstruct();
    LoadFromSettings();
    if (SectionSwitcher) SectionSwitcher->SetActiveWidgetIndex(0);
}

// ---------------------------------------------------------------------------
// Tabs
// ---------------------------------------------------------------------------

void USettingsWidget::OnTab_Audio()       { if (SectionSwitcher) SectionSwitcher->SetActiveWidgetIndex(0); }
void USettingsWidget::OnTab_Gameplay()    { if (SectionSwitcher) SectionSwitcher->SetActiveWidgetIndex(1); }
void USettingsWidget::OnTab_Display()     { if (SectionSwitcher) SectionSwitcher->SetActiveWidgetIndex(2); }
void USettingsWidget::OnTab_Accessibility(){ if (SectionSwitcher) SectionSwitcher->SetActiveWidgetIndex(3); }

void USettingsWidget::OnBack()
{
    if (AFindHerHUD* HUD = Cast<AFindHerHUD>(GetOwningPlayer()->GetHUD()))
    {
        HUD->HideSettings();
    }
}

// ---------------------------------------------------------------------------
// Load from saved settings → populate controls
// ---------------------------------------------------------------------------

void USettingsWidget::LoadFromSettings()
{
    UFindHerSettings* S = GetSettings();
    if (!S) return;

    if (Slider_Master) Slider_Master->SetValue(S->MasterVolume);
    if (Slider_Music)  Slider_Music->SetValue(S->MusicVolume);
    if (Slider_SFX)    Slider_SFX->SetValue(S->SFXVolume);

    UpdateSliderLabel(Txt_MasterValue, S->MasterVolume);
    UpdateSliderLabel(Txt_MusicValue,  S->MusicVolume);
    UpdateSliderLabel(Txt_SFXValue,    S->SFXVolume);

    if (Combo_Difficulty)
        Combo_Difficulty->SetSelectedOption(DifficultyOptions[static_cast<int32>(S->Difficulty)]);

    if (Check_MotionBlur) Check_MotionBlur->SetIsChecked(S->bMotionBlurEnabled);
    if (Check_Subtitles)  Check_Subtitles->SetIsChecked(S->bSubtitlesEnabled);

    if (Slider_SubtitleSize)
    {
        Slider_SubtitleSize->SetMinValue(10.f);
        Slider_SubtitleSize->SetMaxValue(28.f);
        Slider_SubtitleSize->SetValue(S->SubtitleFontSize);
        UpdateSliderLabel(Txt_SubtitleSizeValue, S->SubtitleFontSize);
    }

    if (Combo_ColorBlind)
        Combo_ColorBlind->SetSelectedOption(ColorBlindOptions[static_cast<int32>(S->ColorBlindMode)]);

    if (Check_CameraShake)  Check_CameraShake->SetIsChecked(S->bCameraShakeEnabled);
    if (Check_HighContrast) Check_HighContrast->SetIsChecked(S->bHighContrastUI);
}

// ---------------------------------------------------------------------------
// Change handlers — apply immediately
// ---------------------------------------------------------------------------

void USettingsWidget::OnMasterChanged(float Value)
{
    if (UFindHerSettings* S = GetSettings()) { S->MasterVolume = Value; S->ApplyAndSave(); }
    UpdateSliderLabel(Txt_MasterValue, Value);
    ApplyVolumes();
}

void USettingsWidget::OnMusicChanged(float Value)
{
    if (UFindHerSettings* S = GetSettings()) { S->MusicVolume = Value; S->ApplyAndSave(); }
    UpdateSliderLabel(Txt_MusicValue, Value);
    ApplyVolumes();
}

void USettingsWidget::OnSFXChanged(float Value)
{
    if (UFindHerSettings* S = GetSettings()) { S->SFXVolume = Value; S->ApplyAndSave(); }
    UpdateSliderLabel(Txt_SFXValue, Value);
    ApplyVolumes();
}

void USettingsWidget::OnDifficultyChanged(FString Selected, ESelectInfo::Type SelectType)
{
    UFindHerSettings* S = GetSettings();
    if (!S) return;
    int32 Idx = DifficultyOptions.Find(Selected);
    if (Idx >= 0) S->Difficulty = static_cast<EChaseDifficulty>(Idx);
    S->ApplyAndSave();
}

void USettingsWidget::OnMotionBlurChanged(bool bIsChecked)
{
    if (UFindHerSettings* S = GetSettings()) { S->bMotionBlurEnabled = bIsChecked; S->ApplyAndSave(); }
}

void USettingsWidget::OnSubtitlesChanged(bool bIsChecked)
{
    if (UFindHerSettings* S = GetSettings()) { S->bSubtitlesEnabled = bIsChecked; S->ApplyAndSave(); }
}

void USettingsWidget::OnSubtitleSizeChanged(float Value)
{
    if (UFindHerSettings* S = GetSettings()) { S->SubtitleFontSize = Value; S->ApplyAndSave(); }
    UpdateSliderLabel(Txt_SubtitleSizeValue, Value);
}

void USettingsWidget::OnColorBlindChanged(FString Selected, ESelectInfo::Type SelectType)
{
    UFindHerSettings* S = GetSettings();
    if (!S) return;
    int32 Idx = ColorBlindOptions.Find(Selected);
    if (Idx >= 0) S->ColorBlindMode = static_cast<EColorBlindMode>(Idx);
    S->ApplyAndSave(); // ApplyAndSave calls ApplyColorBlindMode internally
}

void USettingsWidget::OnCameraShakeChanged(bool bIsChecked)
{
    if (UFindHerSettings* S = GetSettings()) { S->bCameraShakeEnabled = bIsChecked; S->ApplyAndSave(); }
}

void USettingsWidget::OnHighContrastChanged(bool bIsChecked)
{
    if (UFindHerSettings* S = GetSettings()) { S->bHighContrastUI = bIsChecked; S->ApplyAndSave(); }
}

// ---------------------------------------------------------------------------

void USettingsWidget::ApplyVolumes()
{
    // Drive UE5 sound class volumes via GameplayStatics
    // Requires SoundMix + SoundClass assets:
    //   SM_Master → SC_Master | SC_Music | SC_SFX
    // Blueprint subclass can override with UGameplayStatics::SetSoundMixClassOverride()
}

void USettingsWidget::UpdateSliderLabel(UTextBlock* Label, float Value, int32 Percent) const
{
    if (!Label) return;
    const int32 Pct = (Percent >= 0) ? Percent : FMath::RoundToInt(Value * 100.f);
    Label->SetText(FText::AsNumber(Pct));
}

UFindHerSettings* USettingsWidget::GetSettings() const
{
    return UFindHerSettings::Get(this);
}
