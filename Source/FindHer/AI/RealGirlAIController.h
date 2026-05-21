#pragma once

#include "CoreMinimal.h"
#include "AI/WomanAIController.h"
#include "AI/FindHerAITypes.h"
#include "RealGirlAIController.generated.h"

/**
 * Real Girl AI controller.
 * States: Hide → ScaredIdle → CallOut → Flee → Recognize
 *
 * She never chases the player. Her goal is to stay hidden from witches
 * while giving subtle audio hints to help the player find her.
 */
UCLASS()
class FINDHER_API ARealGirlAIController : public AWomanAIController
{
    GENERATED_BODY()

public:
    ARealGirlAIController();

    virtual void OnPossess(APawn* InPawn) override;
    virtual void Tick(float DeltaTime) override;

    // ---- BT task helpers ----

    UFUNCTION(BlueprintCallable, Category="RealGirlAI")
    void SetRealGirlState(ERealGirlAIState NewState);

    UFUNCTION(BlueprintPure, Category="RealGirlAI")
    ERealGirlAIState GetRealGirlState() const { return CurrentState; }

    /** Find the nearest pre-placed hiding spot actor and write to blackboard */
    UFUNCTION(BlueprintCallable, Category="RealGirlAI")
    bool FindAndSetHidingSpot();

    /** Find a flee target away from the nearest witch */
    UFUNCTION(BlueprintCallable, Category="RealGirlAI")
    bool FindAndSetFleeTarget();

    /** True when player is close AND has collected enough clues (bPlayerHasClues) */
    UFUNCTION(BlueprintPure, Category="RealGirlAI")
    bool CanRecognizePlayer() const;

    /** Called externally when the player's ClueSubsystem reaches the threshold */
    UFUNCTION(BlueprintCallable, Category="RealGirlAI")
    void NotifyPlayerHasClues(bool bHasClues);

    // ---- Config ----

    /** Tag on BP_HidingSpot actors scattered through the level */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAI|Config")
    FName HidingSpotActorTag = TEXT("HidingSpot");

    /** Distance at which she senses a nearby witch and flees */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAI|Config",
        meta=(ClampMin="200", ClampMax="3000"))
    float WitchDangerRadius = 1000.f;

    /** Distance at which she can recognize the player */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAI|Config",
        meta=(ClampMin="100", ClampMax="1000"))
    float RecognizeRange = 400.f;

    /** Seconds between CallOut whispers */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAI|Config",
        meta=(ClampMin="10", ClampMax="120"))
    float CallOutInterval = 30.f;

protected:
    virtual void OnTargetPerceptionUpdated(AActor* Actor,
        FAIStimulus Stimulus) override;

private:
    ERealGirlAIState CurrentState = ERealGirlAIState::Hide;
    bool bPlayerHasClues          = false;
    float CallOutTimer            = 0.f;

    void TickStateLogic(float DeltaTime);
    void TickHide();
    void TickScaredIdle(float DeltaTime);
    void TickFlee();

    // Check if any registered witch is within WitchDangerRadius
    bool IsWitchDangerous(FVector& OutNearestWitchLoc) const;

    // Player proximity check for Recognize
    bool IsPlayerClose() const;
};
