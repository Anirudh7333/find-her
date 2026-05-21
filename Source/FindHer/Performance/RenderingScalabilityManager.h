#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RenderingScalabilityManager.generated.h"

UENUM(BlueprintType)
enum class EFindHerGraphicsPreset : uint8
{
    Low,        // Integrated graphics / Steam Deck
    Medium,     // 1080p mid-range GPU (RTX 2060 / RX 6600)
    High,       // 1440p high-end (RTX 3070 / RX 6800 XT) — shipping target
    Ultra,      // 4K (RTX 4080+)
    Custom,     // Player-configured in Settings menu
};

UENUM(BlueprintType)
enum class EUpscalingMode : uint8
{
    None,       // Native resolution
    TSR,        // UE5 Temporal Super Resolution (built-in, all platforms)
    DLSS,       // NVIDIA DLSS (requires plugin)
    FSR,        // AMD FSR (requires plugin or UE5 built-in)
};

/**
 * Manages rendering scalability, upscaling mode, and dynamic resolution.
 * UGameInstanceSubsystem — persists across levels.
 *
 * Usage:
 *   1. Call ApplyPreset(EFindHerGraphicsPreset) on game start / settings change.
 *   2. Call SetUpscalingMode(EUpscalingMode) based on GPU vendor detection.
 *   3. EnableDynamicResolution() if target FPS is not met.
 *
 * Frame time monitoring:
 *   TickMonitor() samples frame time every MonitorInterval seconds.
 *   If average frame time > TargetFrameTimeMs * 1.15 for MonitorWindow seconds:
 *     → DecreaseQuality() is called (one step down)
 *   If average frame time < TargetFrameTimeMs * 0.85 for MonitorWindow seconds:
 *     → IncreaseQuality() is offered (one step up, with hysteresis)
 *
 * Platform targets:
 *   PC (1440p): High preset + TSR/DLSS, target 60fps
 *   Steam Deck: Low preset + FSR, target 40fps (use SteamDeck device profile)
 *   PS5: High preset + custom FSR, target 60fps (dynamic res enabled)
 *   Xbox Series X: High preset + FSR, target 60fps
 */
UCLASS()
class FINDHER_API URenderingScalabilityManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    static URenderingScalabilityManager* Get(const UObject* WorldContext);

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category="Rendering")
    void ApplyPreset(EFindHerGraphicsPreset Preset);

    UFUNCTION(BlueprintCallable, Category="Rendering")
    void SetUpscalingMode(EUpscalingMode Mode, float ResolutionScale = 77.f);

    UFUNCTION(BlueprintCallable, Category="Rendering")
    void EnableDynamicResolution(bool bEnable, float MinScale = 50.f, float MaxScale = 100.f);

    /** Auto-detect best upscaling mode for current GPU. */
    UFUNCTION(BlueprintCallable, Category="Rendering")
    EUpscalingMode DetectBestUpscalingMode() const;

    UFUNCTION(BlueprintPure, Category="Rendering")
    EFindHerGraphicsPreset GetCurrentPreset() const { return CurrentPreset; }

    UFUNCTION(BlueprintPure, Category="Rendering")
    float GetCurrentAverageFrameTimeMs() const { return AverageFrameTimeMs; }

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rendering")
    float TargetFrameTimeMs = 16.67f;  // 60 FPS

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rendering")
    float MonitorInterval = 1.0f;      // Sample every 1 second

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rendering")
    float MonitorWindow = 5.0f;        // Average over 5 seconds

private:
    void ApplyScalabilityGroup(const FString& Group, int32 Value);
    void SetCVar(const TCHAR* Name, float Value);
    void SetCVar(const TCHAR* Name, int32 Value);
    void SampleFrameTime();

    EFindHerGraphicsPreset CurrentPreset    = EFindHerGraphicsPreset::High;
    EUpscalingMode  CurrentUpscaling = EUpscalingMode::TSR;

    TArray<float> FrameTimeSamples;
    float AverageFrameTimeMs = 16.67f;
    float MonitorTimer = 0.f;

    FTimerHandle MonitorTimerHandle;
};
