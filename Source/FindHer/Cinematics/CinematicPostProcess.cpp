// CinematicPostProcess.cpp
#include "Cinematics/CinematicPostProcess.h"
#include "Components/PostProcessComponent.h"

UCinematicPostProcess::UCinematicPostProcess()
{
    PrimaryComponentTick.bCanEverTick  = true;
    PrimaryComponentTick.TickInterval  = 0.f;  // every frame while lerping
}

void UCinematicPostProcess::BeginPlay()
{
    Super::BeginPlay();

    PPComponent = NewObject<UPostProcessComponent>(GetOwner(), TEXT("CinematicPP"));
    PPComponent->bUnbound   = true;      // affects entire world (not bounded to volume)
    PPComponent->Priority   = 10.f;     // overrides world volumes
    PPComponent->BlendWeight = 0.f;     // start with no influence
    PPComponent->RegisterComponent();

    BuildPresets();

    CurrentSettings = Presets[ECinematicGrade::None];
    TargetSettings  = CurrentSettings;
}

void UCinematicPostProcess::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    if (!bLerping || !PPComponent) return;

    LerpAlpha = FMath::Clamp(LerpAlpha + DeltaTime * LerpSpeed, 0.f, 1.f);
    ApplyLerp(LerpAlpha);

    if (LerpAlpha >= 1.f)
    {
        bLerping = false;
        CurrentSettings = TargetSettings;
    }
}

// ---------------------------------------------------------------------------

void UCinematicPostProcess::SetGrade(ECinematicGrade Grade, float TransitionSeconds)
{
    if (!Presets.Contains(Grade)) return;

    ActiveGrade    = Grade;
    TargetSettings = Presets[Grade];
    LerpAlpha      = 0.f;
    LerpSpeed      = TransitionSeconds > 0.f ? 1.f / TransitionSeconds : 99.f;
    bLerping       = true;

    // Set blend weight immediately
    if (PPComponent)
        PPComponent->BlendWeight = (Grade == ECinematicGrade::None)
                                       ? GameplayBlendWeight
                                       : CinematicBlendWeight;
}

void UCinematicPostProcess::ApplyLerp(float Alpha)
{
    LerpPostProcess(CurrentSettings, TargetSettings, Alpha);
    if (PPComponent) PPComponent->Settings = CurrentSettings;
}

// ---------------------------------------------------------------------------
// Preset builders
// ---------------------------------------------------------------------------

void UCinematicPostProcess::BuildPresets()
{
    Presets.Add(ECinematicGrade::None,      MakeNonePreset());
    Presets.Add(ECinematicGrade::Nostalgic, MakeNostalgicPreset());
    Presets.Add(ECinematicGrade::Dream,     MakeDreamPreset());
    Presets.Add(ECinematicGrade::Horror,    MakeHorrorPreset());
    Presets.Add(ECinematicGrade::Reunion,   MakeReunionPreset());
}

FPostProcessSettings UCinematicPostProcess::MakeNonePreset() const
{
    FPostProcessSettings S;
    // All defaults — no override flags set means engine uses world settings
    return S;
}

FPostProcessSettings UCinematicPostProcess::MakeNostalgicPreset() const
{
    FPostProcessSettings S;

    // Color grading — warm, lifted, slightly faded
    S.bOverride_ColorSaturation       = true;
    S.ColorSaturation                 = FVector4(0.9f, 0.85f, 0.75f, 0.85f); // pull blue channel down

    S.bOverride_ColorGamma            = true;
    S.ColorGamma                      = FVector4(1.02f, 0.98f, 0.92f, 1.0f); // warm gamma

    S.bOverride_ColorGain             = true;
    S.ColorGain                       = FVector4(1.08f, 1.02f, 0.88f, 1.0f); // warm highlights

    S.bOverride_ColorOffset           = true;
    S.ColorOffset                     = FVector4(0.01f, 0.005f, -0.01f, 0.f); // lifted shadows

    // Exposure — slightly overexposed (memories are bright)
    S.bOverride_AutoExposureBias      = true;
    S.AutoExposureBias                = 0.5f;

    // Film grain — heavy 35mm grain
    S.bOverride_FilmGrainIntensity    = true;
    S.FilmGrainIntensity              = 0.65f;
    S.bOverride_FilmGrainIntensityShadows = true;
    S.FilmGrainIntensityShadows       = 0.5f;

    // Bloom — soft halation
    S.bOverride_BloomIntensity        = true;
    S.BloomIntensity                  = 1.4f;
    S.bOverride_BloomSizeScale        = true;
    S.BloomSizeScale                  = 2.0f;

    // Vignette — moderate, nostalgic
    S.bOverride_VignetteIntensity     = true;
    S.VignetteIntensity               = 0.55f;

    // Chromatic aberration — slight vintage lens fringe
    S.bOverride_SceneFringeIntensity  = true;
    S.SceneFringeIntensity            = 0.6f;

    return S;
}

FPostProcessSettings UCinematicPostProcess::MakeDreamPreset() const
{
    FPostProcessSettings S;

    // Desaturated midtones, warm highlights — dreamy dissociation
    S.bOverride_ColorSaturation       = true;
    S.ColorSaturation                 = FVector4(0.7f, 0.7f, 0.7f, 0.65f);

    S.bOverride_ColorGamma            = true;
    S.ColorGamma                      = FVector4(1.0f, 0.97f, 0.92f, 1.0f);

    // Lifted blacks — memories don't have deep shadow
    S.bOverride_ColorOffset           = true;
    S.ColorOffset                     = FVector4(0.04f, 0.035f, 0.03f, 0.f);

    // Overexposed — bright, almost too bright
    S.bOverride_AutoExposureBias      = true;
    S.AutoExposureBias                = 1.0f;

    // Heavy bloom — soft halation around lights
    S.bOverride_BloomIntensity        = true;
    S.BloomIntensity                  = 3.0f;
    S.bOverride_BloomSizeScale        = true;
    S.BloomSizeScale                  = 4.0f;

    // Grain — lighter than nostalgic, more like a dream fuzz
    S.bOverride_FilmGrainIntensity    = true;
    S.FilmGrainIntensity              = 0.35f;

    // Strong vignette — tunnel focus on center
    S.bOverride_VignetteIntensity     = true;
    S.VignetteIntensity               = 0.75f;

    // Heavy chromatic aberration — dreamy distortion at edges
    S.bOverride_SceneFringeIntensity  = true;
    S.SceneFringeIntensity            = 1.8f;

    // DOF for first-person intimacy (focus on near objects)
    S.bOverride_DepthOfFieldFocalDistance = true;
    S.DepthOfFieldFocalDistance           = 80.f;  // 80cm — hands at arm's length
    S.bOverride_DepthOfFieldFstop         = true;
    S.DepthOfFieldFstop                   = 1.2f;  // shallow DOF

    return S;
}

FPostProcessSettings UCinematicPostProcess::MakeHorrorPreset() const
{
    FPostProcessSettings S;

    // Cold, desaturated — reality draining away
    S.bOverride_ColorSaturation       = true;
    S.ColorSaturation                 = FVector4(0.5f, 0.55f, 0.7f, 0.55f);

    S.bOverride_ColorGamma            = true;
    S.ColorGamma                      = FVector4(0.92f, 0.93f, 1.05f, 1.0f); // blue gamma push

    S.bOverride_ColorGain             = true;
    S.ColorGain                       = FVector4(0.88f, 0.9f, 1.1f, 1.0f);  // cold highlights

    // Crushed blacks
    S.bOverride_ColorOffset           = true;
    S.ColorOffset                     = FVector4(-0.02f, -0.02f, 0.0f, 0.f);

    // Underexposed — world closing in
    S.bOverride_AutoExposureBias      = true;
    S.AutoExposureBias                = -0.8f;

    // Tight vignette — tunneling
    S.bOverride_VignetteIntensity     = true;
    S.VignetteIntensity               = 0.9f;

    // No bloom — hard, clinical light
    S.bOverride_BloomIntensity        = true;
    S.BloomIntensity                  = 0.3f;

    // Heavy chromatic aberration — screen "broken"
    S.bOverride_SceneFringeIntensity  = true;
    S.SceneFringeIntensity            = 2.5f;

    // Grain — paranoid, unstable
    S.bOverride_FilmGrainIntensity    = true;
    S.FilmGrainIntensity              = 0.5f;

    return S;
}

FPostProcessSettings UCinematicPostProcess::MakeReunionPreset() const
{
    FPostProcessSettings S;

    // Golden hour — warm, soft, hopeful
    S.bOverride_ColorSaturation       = true;
    S.ColorSaturation                 = FVector4(1.05f, 1.0f, 0.85f, 1.0f);

    S.bOverride_ColorGamma            = true;
    S.ColorGamma                      = FVector4(1.05f, 1.0f, 0.88f, 1.0f);

    S.bOverride_ColorGain             = true;
    S.ColorGain                       = FVector4(1.15f, 1.08f, 0.85f, 1.0f); // warm, golden highlights

    // Lifted, soft shadows — no darkness here
    S.bOverride_ColorOffset           = true;
    S.ColorOffset                     = FVector4(0.02f, 0.015f, 0.005f, 0.f);

    // Natural exposure
    S.bOverride_AutoExposureBias      = true;
    S.AutoExposureBias                = 0.2f;

    // Bloom — soft glow, warmth spreading from light sources
    S.bOverride_BloomIntensity        = true;
    S.BloomIntensity                  = 2.0f;
    S.bOverride_BloomSizeScale        = true;
    S.BloomSizeScale                  = 3.0f;

    // Light vignette — gentle, not oppressive
    S.bOverride_VignetteIntensity     = true;
    S.VignetteIntensity               = 0.3f;

    // Minimal aberration — clarity, truth
    S.bOverride_SceneFringeIntensity  = true;
    S.SceneFringeIntensity            = 0.1f;

    // Light grain — warmth has texture
    S.bOverride_FilmGrainIntensity    = true;
    S.FilmGrainIntensity              = 0.2f;

    return S;
}

// ---------------------------------------------------------------------------

void UCinematicPostProcess::LerpPostProcess(FPostProcessSettings& Current,
                                            const FPostProcessSettings& Target, float Alpha)
{
    const float A = FMath::Clamp(Alpha, 0.f, 1.f);
    const float B = 1.f - A;

    auto LerpV4 = [A, B](const FVector4& C, const FVector4& T) -> FVector4 {
        return FVector4(C.X * B + T.X * A, C.Y * B + T.Y * A,
                        C.Z * B + T.Z * A, C.W * B + T.W * A);
    };
    auto LerpF = [A, B](float C, float T) -> float { return C * B + T * A; };

    // Lerp all overridden float/vector fields
    if (Target.bOverride_ColorSaturation)
        Current.ColorSaturation = LerpV4(Current.ColorSaturation, Target.ColorSaturation);
    if (Target.bOverride_ColorGamma)
        Current.ColorGamma = LerpV4(Current.ColorGamma, Target.ColorGamma);
    if (Target.bOverride_ColorGain)
        Current.ColorGain = LerpV4(Current.ColorGain, Target.ColorGain);
    if (Target.bOverride_ColorOffset)
        Current.ColorOffset = LerpV4(Current.ColorOffset, Target.ColorOffset);
    if (Target.bOverride_AutoExposureBias)
        Current.AutoExposureBias = LerpF(Current.AutoExposureBias, Target.AutoExposureBias);
    if (Target.bOverride_BloomIntensity)
        Current.BloomIntensity = LerpF(Current.BloomIntensity, Target.BloomIntensity);
    if (Target.bOverride_BloomSizeScale)
        Current.BloomSizeScale = LerpF(Current.BloomSizeScale, Target.BloomSizeScale);
    if (Target.bOverride_VignetteIntensity)
        Current.VignetteIntensity = LerpF(Current.VignetteIntensity, Target.VignetteIntensity);
    if (Target.bOverride_SceneFringeIntensity)
        Current.SceneFringeIntensity = LerpF(Current.SceneFringeIntensity, Target.SceneFringeIntensity);
    if (Target.bOverride_FilmGrainIntensity)
        Current.FilmGrainIntensity = LerpF(Current.FilmGrainIntensity, Target.FilmGrainIntensity);
    if (Target.bOverride_DepthOfFieldFocalDistance)
        Current.DepthOfFieldFocalDistance = LerpF(Current.DepthOfFieldFocalDistance, Target.DepthOfFieldFocalDistance);
    if (Target.bOverride_DepthOfFieldFstop)
        Current.DepthOfFieldFstop = LerpF(Current.DepthOfFieldFstop, Target.DepthOfFieldFstop);

    // Override flags follow target
    Current.bOverride_ColorSaturation            = Target.bOverride_ColorSaturation;
    Current.bOverride_ColorGamma                 = Target.bOverride_ColorGamma;
    Current.bOverride_ColorGain                  = Target.bOverride_ColorGain;
    Current.bOverride_ColorOffset                = Target.bOverride_ColorOffset;
    Current.bOverride_AutoExposureBias           = Target.bOverride_AutoExposureBias;
    Current.bOverride_BloomIntensity             = Target.bOverride_BloomIntensity;
    Current.bOverride_BloomSizeScale             = Target.bOverride_BloomSizeScale;
    Current.bOverride_VignetteIntensity          = Target.bOverride_VignetteIntensity;
    Current.bOverride_SceneFringeIntensity       = Target.bOverride_SceneFringeIntensity;
    Current.bOverride_FilmGrainIntensity         = Target.bOverride_FilmGrainIntensity;
    Current.bOverride_DepthOfFieldFocalDistance  = Target.bOverride_DepthOfFieldFocalDistance;
    Current.bOverride_DepthOfFieldFstop          = Target.bOverride_DepthOfFieldFstop;
}
