#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "AI/FindHerAITypes.h"
#include "WomanAIController.generated.h"

class UBehaviorTree;
class UBlackboardComponent;
class UAIPerceptionComponent;
class UDayNightCycle;

/**
 * Base AI controller shared by both RealGirl and all Witches.
 * Sets up perception (sight + hearing), blackboard initialization,
 * hiding-spot detection modifiers, and night multipliers.
 */
UCLASS(Abstract)
class FINDHER_API AWomanAIController : public AAIController
{
    GENERATED_BODY()

public:
    AWomanAIController();

    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;
    virtual void Tick(float DeltaTime) override;

    // ---- Detection queries ----

    /** Returns detection rate multiplier based on player's current hiding context */
    UFUNCTION(BlueprintPure, Category="AI|Detection")
    float GetHidingSpotModifier() const;

    /** True if the current in-game hour is >= 20 or < 6 */
    UFUNCTION(BlueprintPure, Category="AI|Detection")
    bool IsNightTime() const;

    /** Effective sight range accounting for night bonus */
    UFUNCTION(BlueprintPure, Category="AI|Detection")
    float GetEffectiveSightRange() const;

    // ---- Public state ----

    /** Raw detection level this controller has of the player (0–1) */
    UPROPERTY(BlueprintReadOnly, Category="AI|Detection")
    float CurrentDetectionLevel = 0.f;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI|Config")
    UBehaviorTree* BehaviorTreeAsset;

protected:
    virtual void BeginPlay() override;

    // Perception callbacks — override in subclasses to add state transitions
    UFUNCTION()
    virtual void OnTargetPerceptionUpdated(AActor* Actor,
        FAIStimulus Stimulus);

    // Called each tick to update DetectionLevel and write to blackboard
    virtual void TickDetection(float DeltaTime);

    // Write current night state to blackboard
    void UpdateNightBlackboardKey();

    UPROPERTY(VisibleAnywhere, Category="AI|Perception")
    UAIPerceptionComponent* PerceptionComp;

    UPROPERTY(VisibleAnywhere, Category="AI|Perception")
    UAISenseConfig_Sight* SightConfig;

    UPROPERTY(VisibleAnywhere, Category="AI|Perception")
    UAISenseConfig_Hearing* HearingConfig;

    // Cached DayNightCycle (found at BeginPlay from game mode or level)
    UPROPERTY()
    UActorComponent* DayNightCycleComp;

    // Currently perceived player actor (null if not detected)
    UPROPERTY()
    AActor* PerceivedPlayerActor;

    bool bPlayerCurrentlySeen   = false;
    bool bPlayerCurrentlyHeard  = false;
    float TimeSinceLoS          = 0.f;   // seconds since last sight of player

private:
    void InitPerception();
    EHidingSpotType QueryHidingSpotNearPlayer() const;
};
