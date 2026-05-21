#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FogManager.generated.h"

class AExponentialHeightFog;
class AWomanCharacter;
class AWitchQueenController;

/**
 * Level 5 — Fog District: Dynamic fog density management.
 * Place ONE instance in Level 5. Auto-finds the level's AExponentialHeightFog.
 *
 * Fog density is driven by:
 *   - QueenInfluence: denser within QueenInfluenceRadius of the Witch Queen
 *   - RealGirlClearing: lighter within RealGirlClearRadius of the real girl
 *   - TimeProgression: slowly increases over the level's duration
 *   - IntuitionPulse: player's Intuition Mode briefly clears a sphere around player
 *
 * The real girl clearing is a subtle tell — the fog around her is measurably
 * thinner than elsewhere. A careful player will notice a zone of clarity.
 *
 * Fog density range:
 *   Minimum (IntuitionPulse active): FogDensity = 0.005
 *   Normal exploration:               FogDensity ≈ 0.025
 *   Near Queen:                        FogDensity ≈ 0.065
 *   Final Phase (Queen commands all):  FogDensity = 0.10  (near-zero visibility)
 *
 * Also controls MPC_Fog "FogDensityNorm" 0→1 for material adjustments (wet look, etc.)
 */
UCLASS(BlueprintType, Blueprintable)
class FINDHER_API AFogManager : public AActor
{
    GENERATED_BODY()

public:
    AFogManager();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    /** Call when Witch Queen enters Phase 3 (commands all). Locks fog to max. */
    UFUNCTION(BlueprintCallable, Category="Fog")
    void SetQueenCommandingPhase(bool bCommanding);

    /** Call from IntuitionModeComponent::OnActivate — briefly clears fog around player. */
    UFUNCTION(BlueprintCallable, Category="Fog")
    void TriggerIntuitionPulse(float Duration = 4.f);

    /** Current fog density (readable by UI). */
    UFUNCTION(BlueprintPure, Category="Fog")
    float GetCurrentFogDensity() const { return CurrentDensity; }

    // ---- References ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|References")
    AWomanCharacter* RealGirlActor = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|References")
    AWitchQueenController* QueenController = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|References")
    UMaterialParameterCollection* MPC_Fog = nullptr;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Density")
    float BaseFogDensity         = 0.025f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Density")
    float MaxFogDensity          = 0.10f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Density")
    float IntuitionFogDensity    = 0.005f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Density")
    float CommandingPhaseDensity = 0.10f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Influence")
    float QueenInfluenceRadius   = 2500.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Influence")
    float RealGirlClearRadius    = 900.f;

    /** How fast density changes (lerp speed). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Config")
    float FogLerpSpeed = 0.4f;

    /** How much fog increases per minute of level time. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fog|Config")
    float TimeProgressionRatePerMin = 0.002f;

private:
    float ComputeTargetDensity() const;
    void  ApplyFogDensity(float Density);
    void  SetMPCScalar(FName Param, float Value);

    UPROPERTY() AExponentialHeightFog* HeightFog = nullptr;

    float CurrentDensity   = 0.025f;
    float TargetDensity    = 0.025f;
    float LevelElapsedTime = 0.f;

    bool  bQueenCommanding      = false;
    bool  bIntuitionActive      = false;
    float IntuitionTimer        = 0.f;
    float IntuitionDuration     = 4.f;

    FTimerHandle IntuitionTimer_Handle;
};
