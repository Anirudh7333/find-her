// RenderingScalabilityManager.cpp
#include "Performance/RenderingScalabilityManager.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/IConsoleManager.h"
#include "Engine/Engine.h"

URenderingScalabilityManager* URenderingScalabilityManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    const UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContext);
    return GI ? GI->GetSubsystem<URenderingScalabilityManager>() : nullptr;
}

void URenderingScalabilityManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    // Start monitoring frame time every MonitorInterval seconds
    GetGameInstance()->GetTimerManager().SetTimer(MonitorTimerHandle,
        this, &URenderingScalabilityManager::SampleFrameTime, MonitorInterval, true);
}

void URenderingScalabilityManager::Deinitialize()
{
    GetGameInstance()->GetTimerManager().ClearTimer(MonitorTimerHandle);
    Super::Deinitialize();
}

// ---------------------------------------------------------------------------
// Preset application
// ---------------------------------------------------------------------------

void URenderingScalabilityManager::ApplyPreset(EFindHerGraphicsPreset Preset)
{
    CurrentPreset = Preset;

    UGameUserSettings* GUS = GEngine ? GEngine->GetGameUserSettings() : nullptr;
    if (!GUS) return;

    // sg.* scalability groups: 0=Low, 1=Med, 2=High, 3=Ultra
    // Controls: TextureQuality, ShadowQuality, GlobalIlluminationQuality,
    //           ReflectionQuality, PostProcessQuality, FoliageQuality, ShadingQuality

    switch (Preset)
    {
    case EFindHerGraphicsPreset::Low:
        GUS->SetOverallScalabilityLevel(0);
        SetCVar(TEXT("r.Shadow.MaxResolution"),      512);
        SetCVar(TEXT("r.Lumen.GlobalIllumination"),  0);
        SetCVar(TEXT("r.Lumen.Reflections"),         0);
        SetCVar(TEXT("r.Nanite.MaxPixelsPerEdge"),   4.f);
        SetCVar(TEXT("r.SkeletalMeshLODBias"),       1);
        SetCVar(TEXT("r.MipMapLODBias"),             1.f);
        SetCVar(TEXT("foliage.MinimumScreenSize"),   0.02f);
        break;

    case EFindHerGraphicsPreset::Medium:
        GUS->SetOverallScalabilityLevel(1);
        SetCVar(TEXT("r.Shadow.MaxResolution"),      1024);
        SetCVar(TEXT("r.Lumen.GlobalIllumination"),  1);
        SetCVar(TEXT("r.Lumen.Reflections"),         0);
        SetCVar(TEXT("r.Nanite.MaxPixelsPerEdge"),   2.f);
        SetCVar(TEXT("r.SkeletalMeshLODBias"),       0);
        SetCVar(TEXT("r.MipMapLODBias"),             0.f);
        SetCVar(TEXT("foliage.MinimumScreenSize"),   0.01f);
        break;

    case EFindHerGraphicsPreset::High:
        GUS->SetOverallScalabilityLevel(2);
        SetCVar(TEXT("r.Shadow.MaxResolution"),      2048);
        SetCVar(TEXT("r.Lumen.GlobalIllumination"),  1);
        SetCVar(TEXT("r.Lumen.Reflections"),         1);
        SetCVar(TEXT("r.Nanite.MaxPixelsPerEdge"),   1.f);
        SetCVar(TEXT("r.SkeletalMeshLODBias"),       0);
        SetCVar(TEXT("r.MipMapLODBias"),             0.f);
        SetCVar(TEXT("foliage.MinimumScreenSize"),   0.002f);
        SetCVar(TEXT("r.MotionBlurQuality"),         3);
        break;

    case EFindHerGraphicsPreset::Ultra:
        GUS->SetOverallScalabilityLevel(3);
        SetCVar(TEXT("r.Shadow.MaxResolution"),      4096);
        SetCVar(TEXT("r.Lumen.GlobalIllumination"),  1);
        SetCVar(TEXT("r.Lumen.Reflections"),         1);
        SetCVar(TEXT("r.Nanite.MaxPixelsPerEdge"),   0.5f);
        SetCVar(TEXT("r.SkeletalMeshLODBias"),       -1);
        SetCVar(TEXT("r.MipMapLODBias"),             -0.5f);
        SetCVar(TEXT("foliage.MinimumScreenSize"),   0.0005f);
        SetCVar(TEXT("r.MotionBlurQuality"),         4);
        SetCVar(TEXT("r.DepthOfFieldQuality"),       4);
        break;

    case EFindHerGraphicsPreset::Custom:
        // Load from UFindHerSettings — caller applies individual CVars
        break;
    }

    GUS->ApplySettings(false);
}

// ---------------------------------------------------------------------------
// Upscaling
// ---------------------------------------------------------------------------

void URenderingScalabilityManager::SetUpscalingMode(EUpscalingMode Mode, float ResolutionScale)
{
    CurrentUpscaling = Mode;

    switch (Mode)
    {
    case EUpscalingMode::None:
        SetCVar(TEXT("r.TemporalAA.Algorithm"),  0);  // TAA
        SetCVar(TEXT("r.ScreenPercentage"),       100.f);
        break;

    case EUpscalingMode::TSR:
        // UE5 built-in Temporal Super Resolution — best quality, all platforms
        SetCVar(TEXT("r.TemporalAA.Algorithm"),  1);  // TSR
        SetCVar(TEXT("r.ScreenPercentage"),       ResolutionScale);  // 77% = balanced quality
        SetCVar(TEXT("r.TSR.History.SampleCount"), 8);
        break;

    case EUpscalingMode::DLSS:
        // Requires NVIDIA DLSS plugin (NvRTX) — set via DLSS plugin API if available
        // Fallback to TSR if plugin not present
        SetCVar(TEXT("r.TemporalAA.Algorithm"),  1);
        SetCVar(TEXT("r.ScreenPercentage"),       ResolutionScale);
        // If DLSS plugin active: call UDLSSLibrary::SetDLSSMode() from Blueprint
        break;

    case EUpscalingMode::FSR:
        // AMD FSR via UE5's spatial upscaler interface
        SetCVar(TEXT("r.TemporalAA.Algorithm"),  0);
        SetCVar(TEXT("r.ScreenPercentage"),       ResolutionScale);
        SetCVar(TEXT("r.Upscale.Quality"),        3);  // FSR quality mode
        break;
    }
}

void URenderingScalabilityManager::EnableDynamicResolution(bool bEnable, float MinScale, float MaxScale)
{
    if (bEnable)
    {
        SetCVar(TEXT("r.DynamicRes.EnableDynamicRes"),     1);
        SetCVar(TEXT("r.DynamicRes.MinScreenPercentage"),  MinScale);
        SetCVar(TEXT("r.DynamicRes.MaxScreenPercentage"),  MaxScale);
        SetCVar(TEXT("r.DynamicRes.TargetedGPUHeadRoom"),  10.f);  // 10% headroom
    }
    else
    {
        SetCVar(TEXT("r.DynamicRes.EnableDynamicRes"), 0);
    }
}

EUpscalingMode URenderingScalabilityManager::DetectBestUpscalingMode() const
{
    // Check GPU vendor via RHI
    const FString AdapterName = GRHIAdapterName;
    if (AdapterName.Contains(TEXT("NVIDIA")) || AdapterName.Contains(TEXT("GeForce")))
        return EUpscalingMode::DLSS;   // prefer DLSS on NVIDIA
    if (AdapterName.Contains(TEXT("AMD")) || AdapterName.Contains(TEXT("Radeon")))
        return EUpscalingMode::FSR;    // prefer FSR on AMD
    return EUpscalingMode::TSR;        // Intel / unknown → TSR (best built-in quality)
}

// ---------------------------------------------------------------------------

void URenderingScalabilityManager::SampleFrameTime()
{
    if (!GEngine) return;

    const float DeltaMs = FApp::GetDeltaTime() * 1000.f;
    FrameTimeSamples.Add(DeltaMs);

    // Keep only MonitorWindow worth of samples
    const int32 MaxSamples = FMath::CeilToInt(MonitorWindow / MonitorInterval);
    while (FrameTimeSamples.Num() > MaxSamples)
        FrameTimeSamples.RemoveAt(0);

    if (!FrameTimeSamples.IsEmpty())
    {
        float Sum = 0.f;
        for (float F : FrameTimeSamples) Sum += F;
        AverageFrameTimeMs = Sum / FrameTimeSamples.Num();
    }
}

void URenderingScalabilityManager::SetCVar(const TCHAR* Name, float Value)
{
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
        CVar->Set(Value, ECVF_SetByGameSetting);
}

void URenderingScalabilityManager::SetCVar(const TCHAR* Name, int32 Value)
{
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
        CVar->Set(Value, ECVF_SetByGameSetting);
}
