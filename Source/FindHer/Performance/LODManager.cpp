// LODManager.cpp
#include "Performance/LODManager.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ULODManager* ULODManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    const UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContext);
    return GI ? GI->GetSubsystem<ULODManager>() : nullptr;
}

void ULODManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    ApplyLODSettingsForQuality(2);  // Default: High
}

void ULODManager::ApplyLODSettingsForQuality(int32 QualityLevel)
{
    CurrentQualityLevel = FMath::Clamp(QualityLevel, 0, 3);

    switch (CurrentQualityLevel)
    {
    case 0: // Low
        SetCVar(TEXT("r.SkeletalMeshLODBias"),            2);
        SetCVar(TEXT("r.StaticMeshLODDistanceScale"),     1.5f);
        SetCVar(TEXT("r.SkeletalMeshCullDistance"),       CharacterCullDistance * 0.6f);
        SetCVar(TEXT("foliage.CullDistanceScale"),        0.4f);
        SetCVar(TEXT("r.Decal.FarShadowCullDistance"),    DecalCullDistance * 0.5f);
        SetCVar(TEXT("fx.ParticlePerfBudget.MaxConcurrentFX"), 64);
        SetCVar(TEXT("r.ParticleLODBias"),                2);
        SetCVar(TEXT("r.HLODDitherPauseTime"),            0.5f);
        break;

    case 1: // Medium
        SetCVar(TEXT("r.SkeletalMeshLODBias"),            1);
        SetCVar(TEXT("r.StaticMeshLODDistanceScale"),     1.2f);
        SetCVar(TEXT("r.SkeletalMeshCullDistance"),       CharacterCullDistance * 0.8f);
        SetCVar(TEXT("foliage.CullDistanceScale"),        0.65f);
        SetCVar(TEXT("r.Decal.FarShadowCullDistance"),    DecalCullDistance * 0.7f);
        SetCVar(TEXT("fx.ParticlePerfBudget.MaxConcurrentFX"), 128);
        SetCVar(TEXT("r.ParticleLODBias"),                1);
        break;

    case 2: // High (shipping target)
        SetCVar(TEXT("r.SkeletalMeshLODBias"),            0);
        SetCVar(TEXT("r.StaticMeshLODDistanceScale"),     1.0f);
        SetCVar(TEXT("r.SkeletalMeshCullDistance"),       CharacterCullDistance);
        SetCVar(TEXT("foliage.CullDistanceScale"),        1.0f);
        SetCVar(TEXT("r.Decal.FarShadowCullDistance"),    DecalCullDistance);
        SetCVar(TEXT("fx.ParticlePerfBudget.MaxConcurrentFX"), 256);
        SetCVar(TEXT("r.ParticleLODBias"),                0);
        break;

    case 3: // Ultra
        SetCVar(TEXT("r.SkeletalMeshLODBias"),            -1);
        SetCVar(TEXT("r.StaticMeshLODDistanceScale"),     0.8f);
        SetCVar(TEXT("r.SkeletalMeshCullDistance"),       CharacterCullDistance * 1.5f);
        SetCVar(TEXT("foliage.CullDistanceScale"),        1.5f);
        SetCVar(TEXT("fx.ParticlePerfBudget.MaxConcurrentFX"), 512);
        SetCVar(TEXT("r.ParticleLODBias"),                -1);
        break;
    }
}

void ULODManager::FlushLODUpdates()
{
    // Force the streaming manager to recalculate LODs for all loaded meshes
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.ForceLOD")))
    {
        CVar->Set(-1, ECVF_SetByGameSetting);  // -1 = auto
    }
}

void ULODManager::SetParticleBudget(int32 MaxParticles)
{
    SetCVar(TEXT("fx.ParticlePerfBudget.MaxConcurrentFX"), MaxParticles);
}

void ULODManager::SetCVar(const TCHAR* Name, float Value)
{
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
        CVar->Set(Value, ECVF_SetByGameSetting);
}

void ULODManager::SetCVar(const TCHAR* Name, int32 Value)
{
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
        CVar->Set(Value, ECVF_SetByGameSetting);
}
