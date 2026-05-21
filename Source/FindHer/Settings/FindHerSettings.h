#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FindHerSettings.generated.h"

UENUM(BlueprintType)
enum class EColorBlindMode : uint8
{
    None         UMETA(DisplayName="None"),
    Deuteranopia UMETA(DisplayName="Deuteranopia (Red-Green)"),
    Protanopia   UMETA(DisplayName="Protanopia (Red-Green alt)"),
    Tritanopia   UMETA(DisplayName="Tritanopia (Blue-Yellow)"),
};

UENUM(BlueprintType)
enum class EChaseDifficulty : uint8
{
    Easy   UMETA(DisplayName="Easy"),
    Normal UMETA(DisplayName="Normal"),
    Hard   UMETA(DisplayName="Hard"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingsChanged);

/**
 * Persistent game settings. One instance loaded at startup, saved on change.
 * Access anywhere via UFindHerSettings::Get(WorldContextObject).
 *
 * Difficulty multipliers applied by AI controllers and HidingComponent:
 *   Easy:   WitchSpeed×0.80, DetectionRate×0.70, SearchDuration×1.50
 *   Normal: 1.00, 1.00, 1.00
 *   Hard:   WitchSpeed×1.20, DetectionRate×1.30, SearchDuration×0.60
 */
UCLASS()
class FINDHER_API UFindHerSettings : public USaveGame
{
    GENERATED_BODY()

public:
    UFindHerSettings();

    static UFindHerSettings* Get(const UObject* WorldContextObject);
    void Save();

    // ---- Accessibility ----

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility")
    bool bSubtitlesEnabled = true;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility",
        meta=(ClampMin="10", ClampMax="28"))
    float SubtitleFontSize = 16.f;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility")
    EColorBlindMode ColorBlindMode = EColorBlindMode::None;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility")
    bool bCameraShakeEnabled = true;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility")
    bool bMotionBlurEnabled = true;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Accessibility")
    bool bHighContrastUI = false;

    // ---- Gameplay ----

    UPROPERTY(BlueprintReadWrite, Category="Settings|Gameplay")
    EChaseDifficulty Difficulty = EChaseDifficulty::Normal;

    // ---- Audio ----

    UPROPERTY(BlueprintReadWrite, Category="Settings|Audio",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float MasterVolume = 1.f;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Audio",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float MusicVolume = 0.8f;

    UPROPERTY(BlueprintReadWrite, Category="Settings|Audio",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float SFXVolume = 1.f;

    // ---- Difficulty multipliers (read-only computed values) ----

    UFUNCTION(BlueprintPure, Category="Settings")
    float GetWitchSpeedMultiplier() const;

    UFUNCTION(BlueprintPure, Category="Settings")
    float GetDetectionRateMultiplier() const;

    UFUNCTION(BlueprintPure, Category="Settings")
    float GetSearchDurationMultiplier() const;

    /** Fires when any setting changes — AI controllers and camera bind to this. */
    UPROPERTY(BlueprintAssignable, Category="Settings")
    FOnSettingsChanged OnSettingsChanged;

    /** Call after changing any property to persist + notify listeners. */
    UFUNCTION(BlueprintCallable, Category="Settings")
    void ApplyAndSave();

    /** Apply colorblind filter to Slate (UMG) layer. */
    void ApplyColorBlindMode(EColorBlindMode Mode);

private:
    static constexpr const TCHAR* SaveSlot   = TEXT("FindHer_Settings");
    static constexpr int32        SaveUserIdx = 0;
};
