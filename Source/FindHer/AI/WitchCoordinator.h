#pragma once

#include "CoreMinimal.h"
#include "Components/GameStateComponent.h"
#include "AI/FindHerAITypes.h"
#include "WitchCoordinator.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLocationShared, FVector, Location);

/**
 * GameStateComponent — one instance lives on GameState.
 * Witches read/write to this to share the last known player location
 * and receive role assignments (Chaser / Flank / Rooftop).
 *
 * Usage:
 *   UWitchCoordinator::Get(this)->UpdatePlayerLocation(PlayerLoc);
 *   EWitchRole Role = UWitchCoordinator::Get(this)->GetRoleForWitch(this);
 */
UCLASS(BlueprintType, meta=(BlueprintSpawnableComponent))
class FINDHER_API UWitchCoordinator : public UGameStateComponent
{
    GENERATED_BODY()

public:
    UWitchCoordinator(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    static UWitchCoordinator* Get(const UObject* WorldContext);

    // ---- Called by WitchAIController ----------------------------------------

    /** Register a witch actor so the coordinator knows about her */
    UFUNCTION(BlueprintCallable, Category="Coordination")
    void RegisterWitch(AActor* WitchActor);

    void UnregisterWitch(AActor* WitchActor);

    /**
     * Report the player's current location from a witch that can see them.
     * Triggers a re-evaluation of witch roles.
     */
    UFUNCTION(BlueprintCallable, Category="Coordination")
    void UpdatePlayerLocation(FVector PlayerLocation, AActor* ReportingWitch);

    /** Clear the player location after LoS timeout */
    UFUNCTION(BlueprintCallable, Category="Coordination")
    void ClearPlayerLocation();

    // ---- Role queries -------------------------------------------------------

    UFUNCTION(BlueprintPure, Category="Coordination")
    EWitchRole GetRoleForWitch(AActor* WitchActor) const;

    UFUNCTION(BlueprintPure, Category="Coordination")
    FVector GetLastKnownPlayerLocation() const { return LastKnownPlayerLocation; }

    UFUNCTION(BlueprintPure, Category="Coordination")
    bool HasValidPlayerLocation() const { return bHasValidLocation; }

    /**
     * Returns a flanking offset from the last known player location.
     * Left flank = -90° from the chaser's approach vector.
     * Right flank = +90°.
     */
    UFUNCTION(BlueprintPure, Category="Coordination")
    FVector GetFlankPosition(bool bLeftFlank, float FlankRadius = 1500.f) const;

    // ---- Events -------------------------------------------------------------

    UPROPERTY(BlueprintAssignable, Category="Coordination")
    FOnPlayerLocationShared OnPlayerLocationShared;

    // ---- State --------------------------------------------------------------

    UPROPERTY(BlueprintReadOnly, Category="Coordination")
    float LastUpdateTime = -1.f;

private:
    FVector LastKnownPlayerLocation = FVector::ZeroVector;
    bool    bHasValidLocation       = false;

    // Ordered by registration index
    UPROPERTY()
    TArray<AActor*> RegisteredWitches;

    TMap<AActor*, EWitchRole> WitchRoles;

    // The witch currently assigned as Chaser (nullptr = none)
    UPROPERTY()
    AActor* CurrentChaser = nullptr;

    void ReassignRoles();

    // Find the witch closest to the player to be chaser
    AActor* FindBestChaser() const;

    // Approach direction from chaser to player
    FVector GetChaserApproachDir() const;
};
