#pragma once

#include "CoreMinimal.h"
#include "AI/WomanAIController.h"
#include "AI/FindHerAITypes.h"
#include "WitchAIController.generated.h"

class UWitchCoordinator;

/**
 * Witch AI controller.
 * Extends the base with:
 *   - State machine: Patrol → Search → Chase → Flank/Rooftop → Catch
 *   - Coordinator integration (share player location, receive role)
 *   - Night speed boost (+20%)
 *   - Climb trigger when out of player sight
 */
UCLASS()
class FINDHER_API AWitchAIController : public AWomanAIController
{
    GENERATED_BODY()

public:
    AWitchAIController();

    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;
    virtual void Tick(float DeltaTime) override;

    // ---- Blackboard write helpers (called by BT tasks) ----

    UFUNCTION(BlueprintCallable, Category="WitchAI")
    void SetWitchState(EWitchAIState NewState);

    UFUNCTION(BlueprintPure, Category="WitchAI")
    EWitchAIState GetWitchState() const { return CurrentWitchState; }

    /** Apply night speed multiplier to movement component */
    UFUNCTION(BlueprintCallable, Category="WitchAI")
    void ApplyNightSpeedBoost(bool bApply);

    /** Signal coordinator about player location, get role back */
    UFUNCTION(BlueprintCallable, Category="WitchAI")
    void SharePlayerLocationWithCoordinator();

    /** Update FlankTargetLocation blackboard key from coordinator */
    UFUNCTION(BlueprintCallable, Category="WitchAI")
    void UpdateFlankTarget();

    /** True when player is within CatchRange (2m) */
    UFUNCTION(BlueprintPure, Category="WitchAI")
    bool IsPlayerInCatchRange() const;

protected:
    virtual void OnTargetPerceptionUpdated(AActor* Actor,
        FAIStimulus Stimulus) override;
    virtual void TickDetection(float DeltaTime) override;

private:
    EWitchAIState CurrentWitchState = EWitchAIState::Patrol;

    float BaseWalkSpeed   = 200.f;
    float BaseSprintSpeed = 800.f;
    bool  bNightBoostActive = false;

    void TransitionToState(EWitchAIState NewState);
    void TickStateLogic(float DeltaTime);
    void TickPatrol();
    void TickSearch(float DeltaTime);
    void TickChase();
    void TickCatch();

    float SearchTimer = 0.f;
    static constexpr float SearchTimeout = 15.f;  // give up search after 15s
};
