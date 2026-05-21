#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DetectionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDetectionLevelChanged, float, Level);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFullyDetected);

/**
 * Component placed on the player character.
 * Aggregates detection contributions from all active witch controllers
 * and exposes a single 0-1 ExposureLevel for the HUD.
 *
 * Each AWitchAIController calls AddDetectionContribution() on their tick.
 * The level decays when no witch can see the player.
 *
 * The detection meter UI (WBP_DetectionMeter) binds to OnDetectionLevelChanged.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Player Detection Component")
class FINDHER_API UDetectionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UDetectionComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Called by witch AI controllers each tick ----

    /** Witch adds its raw detection contribution (0-1) this frame */
    UFUNCTION(BlueprintCallable, Category="Detection")
    void AddDetectionContribution(float Contribution, AActor* FromWitch);

    // ---- Queries ----

    UFUNCTION(BlueprintPure, Category="Detection")
    float GetExposureLevel() const { return ExposureLevel; }

    UFUNCTION(BlueprintPure, Category="Detection")
    bool IsFullyDetected() const { return ExposureLevel >= 1.f; }

    // ---- Events ----

    UPROPERTY(BlueprintAssignable, Category="Detection")
    FOnDetectionLevelChanged OnDetectionLevelChanged;

    /** Fires once when ExposureLevel first reaches 1.0 */
    UPROPERTY(BlueprintAssignable, Category="Detection")
    FOnFullyDetected OnFullyDetected;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection|Config",
        meta=(ClampMin="0.0", ClampMax="2.0"))
    float DecayRate = 0.3f;  // per second when no witch has line of sight

protected:
    virtual void BeginPlay() override;

private:
    float ExposureLevel = 0.f;
    bool  bFullyDetectedFired = false;

    // Contributions accumulated this frame from all witches
    float FrameContributionSum = 0.f;
    bool  bHadContributionThisFrame = false;

    void FlushFrameContributions(float DeltaTime);
};
