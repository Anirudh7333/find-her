// FindHerSettings.cpp
#include "Settings/FindHerSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"

UFindHerSettings::UFindHerSettings()
{
}

UFindHerSettings* UFindHerSettings::Get(const UObject* WorldContextObject)
{
    static TWeakObjectPtr<UFindHerSettings> Cached;

    if (Cached.IsValid()) return Cached.Get();

    if (UGameplayStatics::DoesSaveGameExist(SaveSlot, SaveUserIdx))
    {
        Cached = Cast<UFindHerSettings>(
            UGameplayStatics::LoadGameFromSlot(SaveSlot, SaveUserIdx));
    }

    if (!Cached.IsValid())
    {
        Cached = Cast<UFindHerSettings>(
            UGameplayStatics::CreateSaveGameObject(UFindHerSettings::StaticClass()));
    }

    return Cached.Get();
}

void UFindHerSettings::Save()
{
    UGameplayStatics::SaveGameToSlot(this, SaveSlot, SaveUserIdx);
}

void UFindHerSettings::ApplyAndSave()
{
    ApplyColorBlindMode(ColorBlindMode);
    Save();
    OnSettingsChanged.Broadcast();
}

// ---------------------------------------------------------------------------
// Difficulty multipliers
// ---------------------------------------------------------------------------

float UFindHerSettings::GetWitchSpeedMultiplier() const
{
    switch (Difficulty)
    {
    case EChaseDifficulty::Easy:  return 0.80f;
    case EChaseDifficulty::Hard:  return 1.20f;
    default:                      return 1.00f;
    }
}

float UFindHerSettings::GetDetectionRateMultiplier() const
{
    switch (Difficulty)
    {
    case EChaseDifficulty::Easy:  return 0.70f;
    case EChaseDifficulty::Hard:  return 1.30f;
    default:                      return 1.00f;
    }
}

float UFindHerSettings::GetSearchDurationMultiplier() const
{
    switch (Difficulty)
    {
    case EChaseDifficulty::Easy:  return 1.50f;
    case EChaseDifficulty::Hard:  return 0.60f;
    default:                      return 1.00f;
    }
}

// ---------------------------------------------------------------------------
// Colorblind filter — applies to Slate/UMG layer
// ---------------------------------------------------------------------------

void UFindHerSettings::ApplyColorBlindMode(EColorBlindMode Mode)
{
    if (!FSlateApplication::IsInitialized()) return;

    EColorVisionDeficiency SlateMode = EColorVisionDeficiency::NormalVision;
    int32                  Severity  = 10;  // 0-10 scale; 10 = full deficiency

    switch (Mode)
    {
    case EColorBlindMode::Deuteranopia: SlateMode = EColorVisionDeficiency::Deuteranope; break;
    case EColorBlindMode::Protanopia:   SlateMode = EColorVisionDeficiency::Protanope;   break;
    case EColorBlindMode::Tritanopia:   SlateMode = EColorVisionDeficiency::Tritanope;   break;
    default:                            Severity  = 0;                                    break;
    }

    if (FSlateApplication::Get().GetRenderer())
        FSlateApplication::Get().GetRenderer()->SetColorVisionDeficiencyType(SlateMode, Severity, true, false);
}
