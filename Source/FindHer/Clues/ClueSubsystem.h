#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Clues/FindHerClueTypes.h"
#include "ClueSubsystem.generated.h"

class UClueDataAsset;
class ARealGirlAIController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnClueCollected,
    UClueDataAsset*, ClueAsset, ERevealedTrait, RevealedTrait);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTraitRevealed,
    ERevealedTrait, Trait);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAllCluesCollected, int32, TotalClues);

/**
 * Game-wide clue and trait state manager.
 * Lives on the GameInstance — persists across map loads.
 *
 * Usage:
 *   UClueSubsystem::Get(this)->CollectClue(ClueAsset);
 *   bool bHas = UClueSubsystem::Get(this)->HasTrait(ERevealedTrait::SilverPendant);
 */
UCLASS()
class FINDHER_API UClueSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    static UClueSubsystem* Get(const UObject* WorldContext);

    // ---- Collection ----

    /**
     * Call when player picks up a clue collectible.
     * Fires OnClueCollected, OnTraitRevealed, notifies RealGirlAI,
     * and saves state.
     */
    UFUNCTION(BlueprintCallable, Category="Clues")
    void CollectClue(UClueDataAsset* ClueAsset);

    UFUNCTION(BlueprintPure, Category="Clues")
    bool HasClue(FName ClueID) const;

    UFUNCTION(BlueprintPure, Category="Clues")
    bool HasTrait(ERevealedTrait Trait) const;

    UFUNCTION(BlueprintPure, Category="Clues")
    int32 GetCollectedClueCount() const { return CollectedClues.Num(); }

    UFUNCTION(BlueprintPure, Category="Clues")
    TArray<FCollectedClueRecord> GetAllCollectedClues() const { return CollectedClues; }

    UFUNCTION(BlueprintPure, Category="Clues")
    TArray<ERevealedTrait> GetRevealedTraits() const;

    /** Number of traits needed before the real girl can be recognized */
    UFUNCTION(BlueprintPure, Category="Clues")
    bool HasEnoughCluesForRecognition() const
    { return GetCollectedClueCount() >= RecognitionThreshold; }

    // ---- Events ----

    UPROPERTY(BlueprintAssignable, Category="Clues|Events")
    FOnClueCollected OnClueCollected;

    UPROPERTY(BlueprintAssignable, Category="Clues|Events")
    FOnTraitRevealed OnTraitRevealed;

    UPROPERTY(BlueprintAssignable, Category="Clues|Events")
    FOnAllCluesCollected OnAllCluesCollected;

    // ---- Config ----

    /** Minimum clues collected before real girl can be recognized */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clues|Config")
    int32 RecognitionThreshold = 3;

    /** Total clues expected in this level (used for "all clues" event) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clues|Config")
    int32 TotalCluesToFind = 5;

    // ---- Save/Load ----

    UFUNCTION(BlueprintCallable, Category="Clues|Save")
    void SaveClueState();

    UFUNCTION(BlueprintCallable, Category="Clues|Save")
    void LoadClueState();

    UFUNCTION(BlueprintCallable, Category="Clues|Save")
    void ResetAllClues();

private:
    TArray<FCollectedClueRecord> CollectedClues;
    TSet<FName>         CollectedClueIDSet;
    TSet<ERevealedTrait> RevealedTraitSet;

    // Notify the real girl AI that the player now has enough clues
    void NotifyRealGirlAI(bool bEnoughClues) const;
};
