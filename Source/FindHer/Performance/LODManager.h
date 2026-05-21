#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LODManager.generated.h"

/**
 * Manages per-platform LOD bias, cull distances, and streaming settings.
 * UGameInstanceSubsystem — call on game start after settings are loaded.
 *
 * LOD strategy per asset type:
 *   Static Meshes:      Nanite (enabled on import) — no manual LODs needed
 *   Skeletal Meshes:    4 manual LODs (MetaHuman has these by default)
 *                       LOD0: 0-5m, LOD1: 5-15m, LOD2: 15-30m, LOD3: 30m+
 *   Niagara Systems:    LOD via Scalability group (managed here)
 *   Sound Attenuation:  Already configured per component
 *
 * Cull distances (applied via console variable):
 *   NPC characters:     r.SkeletalMeshCullDistance = 8000 (80m)
 *   Props (medium):     Cull Distance Volume in editor (40m)
 *   Props (small):      Cull Distance Volume in editor (20m)
 *   Foliage:            foliage.CullDistanceScale
 *
 * Per-platform overrides (applied from DefaultDeviceProfiles.ini):
 *   PC High:      no cull bias, full LODs
 *   PC Low:       +1 LOD bias, 60% cull distances
 *   Steam Deck:   +2 LOD bias, 40% cull distances, halved particle count
 *   PS5:          platform-specific profile (handled by platform SDK)
 *   Xbox:         platform-specific profile
 */
UCLASS()
class FINDHER_API ULODManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    static ULODManager* Get(const UObject* WorldContext);

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    /** Apply LOD settings for a given quality level (0=Low, 1=Med, 2=High, 3=Ultra). */
    UFUNCTION(BlueprintCallable, Category="LOD")
    void ApplyLODSettingsForQuality(int32 QualityLevel);

    /** Force rebuild LOD state for all loaded skeletal meshes (call after LOD bias change). */
    UFUNCTION(BlueprintCallable, Category="LOD")
    void FlushLODUpdates();

    /** Sets maximum number of Niagara particles across all systems. */
    UFUNCTION(BlueprintCallable, Category="LOD")
    void SetParticleBudget(int32 MaxParticles);

    // ---- Cull distance configuration (set in BP_LODManager or via this API) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LOD|Culling")
    float CharacterCullDistance  = 8000.f;   // 80m for witch/real girl characters

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LOD|Culling")
    float PropMediumCullDistance = 4000.f;   // 40m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LOD|Culling")
    float PropSmallCullDistance  = 2000.f;   // 20m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LOD|Culling")
    float DecalCullDistance      = 3000.f;   // 30m

private:
    void SetCVar(const TCHAR* Name, float Value);
    void SetCVar(const TCHAR* Name, int32 Value);

    int32 CurrentQualityLevel = 2;
};
