#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightningRevealSystem.generated.h"

class UDirectionalLightComponent;
class UMaterialParameterCollection;
class USoundBase;

/**
 * Level 3 — Rainy Rooftops: Lightning reveal mechanic.
 * Place ONE instance in the Level 3 persistent level.
 * References BP_WitchCharacters via tag "Witch".
 *
 * On each lightning strike:
 *   1. StormLight flashes to FlashLux for FlashDuration seconds.
 *   2. MPC_Weather "LightningRevealIntensity" → 1.0 (witch silhouette emissive activates).
 *   3. After FlashDuration: MPC "GhostIntensity" → 1.0 (lingering ghost outline).
 *   4. GhostIntensity fades over GhostFadeDuration.
 *   5. Broadcasts OnLightningStrike — WetnessMovementModifier listens for haptic feedback.
 *
 * Witch material setup:
 *   M_WitchCharacter must have:
 *     - "LightningRevealIntensity" (scalar, 0–1) → emissive silhouette at 1.0
 *     - "GhostIntensity" (scalar, 0–1) → ghost outline at 1.0
 *   Both driven by MPC_Weather scalars of the same name.
 *
 * Lightning strikes are also visible as shadow-casting directional flashes —
 * use a sky atmosphere / directional light that this actor controls.
 */
UCLASS(BlueprintType, Blueprintable)
class FINDHER_API ALightningRevealSystem : public AActor
{
    GENERATED_BODY()

public:
    ALightningRevealSystem();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    /** Manually trigger a strike (called from event sequence or level script). */
    UFUNCTION(BlueprintCallable, Category="Lightning")
    void TriggerLightningStrike();

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLightningStrike);
    /** Broadcast when a strike occurs. WetnessMovementModifier and camera shake listen here. */
    UPROPERTY(BlueprintAssignable, Category="Lightning")
    FLightningStrike OnLightningStrike;

    // ---- Storm light (assign in Blueprint — link to level's Directional Light) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|References")
    UDirectionalLightComponent* StormLight = nullptr;

    /** Material parameter collection that has LightningRevealIntensity and GhostIntensity. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|References")
    UMaterialParameterCollection* MPC_Weather = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Sounds")
    USoundBase* ThunderSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Sounds")
    USoundBase* LightningCrackSound = nullptr;

    // ---- Timing config ----

    /** Base seconds between automatic strikes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float StrikeInterval = 14.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float StrikeJitter = 8.f;

    /** Duration of the main white flash (very short — real lightning). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float FlashDuration = 0.07f;

    /** Duration witch silhouettes are visible (slightly longer than flash). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float RevealDuration = 0.18f;

    /** Duration of fading ghost outline after strike. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float GhostFadeDuration = 1.8f;

    /** Thunder delay after crack (1s ≈ 300m away). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float ThunderDelay = 1.2f;

    /** Light intensity during flash (lux). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float FlashLux = 150000.f;

    /** Normal storm light intensity (lux). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lightning|Config")
    float StormBaseLux = 2000.f;

private:
    void ScheduleNextStrike();
    void OnFlashEnd();
    void SetMPCScalar(FName Param, float Value);

    // Strike state machine
    enum class EStrikePhase { Idle, Flashing, Revealing, GhostFade };
    EStrikePhase Phase = EStrikePhase::Idle;
    float PhaseTimer = 0.f;
    float GhostAlpha = 0.f;

    FTimerHandle StrikeTimer;
    FTimerHandle ThunderTimer;
};
