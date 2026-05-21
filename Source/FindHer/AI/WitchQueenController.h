#pragma once

#include "CoreMinimal.h"
#include "AI/WitchAIController.h"
#include "WitchQueenController.generated.h"

class AFogManager;
class UWitchCoordinator;

UENUM(BlueprintType)
enum class EQueenPhase : uint8
{
    Disguised,      // Phase 1 — blends with witches; shows ZERO tells (the meta-tell)
    Revealed,       // Phase 2 — drops disguise, faster, manipulates fog
    Commanding,     // Phase 3 — coordinates all 8 witches, maximum fog, near-impossible to hide
};

/**
 * Level 5 boss AI — the Witch Queen.
 * Extends AWitchAIController with three phases.
 *
 * Phase logic:
 *   Disguised  → triggered by level start
 *   Revealed   → triggered when player correctly identifies 3+ witches in Level 5
 *               OR player approaches within RevealTriggerRadius while holding phone
 *   Commanding → triggered when player finds the real girl or after QueenCommandTimer expires
 *
 * Phase 1 — Disguised:
 *   The Queen looks identical to all other women but shows NO tells whatsoever.
 *   Normal witches always show at least one tell. The meta-tell is her perfection.
 *   Gameplay: players who learn all 7 tells notice the one woman who shows NONE.
 *
 * Phase 2 — Revealed:
 *   She drops all pretense. Movement speed increases (see RevealedsSpeedMultiplier).
 *   FogManager is notified → fog thickens near her.
 *   She calls out the player by name (special DIA_Queen_Reveal lines).
 *   Unique tell: her shadow doesn't match her body (not a real shadow — supernatural).
 *
 * Phase 3 — Commanding:
 *   WitchCoordinator receives OverrideCommand — all witches converge on player.
 *   FogManager::SetQueenCommandingPhase(true) → maximum fog.
 *   She stops moving — she doesn't need to. Her army moves for her.
 *   Only escape: find the real girl within CommandingPhaseGracePeriod seconds.
 */
UCLASS()
class FINDHER_API AWitchQueenController : public AWitchAIController
{
    GENERATED_BODY()

public:
    AWitchQueenController();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    /** Notify queen that player correctly identified N witches this level. */
    UFUNCTION(BlueprintCallable, Category="QueenAI")
    void NotifyCorrectWitchIdentified();

    /** Call when real girl is found — triggers Phase 3 early. */
    UFUNCTION(BlueprintCallable, Category="QueenAI")
    void NotifyRealGirlFound();

    UFUNCTION(BlueprintPure, Category="QueenAI")
    EQueenPhase GetQueenPhase() const { return CurrentPhase; }

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FQueenPhaseChanged, EQueenPhase, NewPhase);
    UPROPERTY(BlueprintAssignable, Category="QueenAI")
    FQueenPhaseChanged OnQueenPhaseChanged;

    // ---- References (assign in BP_WitchQueenCharacter) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|References")
    AFogManager* FogManager = nullptr;

    // ---- Config ----

    /** Correct witch identifications needed to trigger Phase 2. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|Config")
    int32 RevealThreshold = 3;

    /** Player within this distance while phone open → Phase 2 trigger. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|Config")
    float RevealTriggerRadius = 400.f;

    /** Phase 2 speed increase (multiplier on base max walk speed). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|Config")
    float RevealedSpeedMultiplier = 1.35f;

    /** Seconds after Phase 3 starts before game ends (player must find real girl). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|Config")
    float CommandingPhaseGracePeriod = 45.f;

    /** Minutes before Queen auto-reveals regardless of player performance. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="QueenAI|Config")
    float AutoRevealMinutes = 8.f;

private:
    void TransitionToPhase(EQueenPhase NewPhase);
    void CheckProximityReveal(float DeltaTime);
    void OnCommandingPhaseExpired();

    EQueenPhase CurrentPhase = EQueenPhase::Disguised;
    int32 CorrectIdentifications = 0;
    float ElapsedTime = 0.f;
    float CommandingPhaseTimer = 0.f;

    FTimerHandle CommandingExpireTimer;
};
