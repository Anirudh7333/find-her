#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/DataTable.h"
#include "FindHerCrowdManager.generated.h"

class ANpcPedestrian;
class UNpcSplineWalker;
class AActor;
class USplineComponent;

// ---- NPC outfit variation row (DataTable) -----------------------------------

USTRUCT(BlueprintType)
struct FNpcOutfitRow : public FTableRowBase
{
    GENERATED_BODY()

    /** Skeletal mesh override (nullptr = use default) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<USkeletalMesh> Mesh;

    /** Material slot overrides. Key = slot index, Value = material asset. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TMap<int32, TSoftObjectPtr<UMaterialInterface>> MaterialOverrides;

    /** Weight for random selection (higher = more likely) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1"))
    int32 SelectionWeight = 1;
};

// ---- Spline path record ----------------------------------------------------

USTRUCT(BlueprintType)
struct FNpcSplinePath
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    AActor* SplineOwner = nullptr;      // actor that holds the USplineComponent

    UPROPERTY(BlueprintReadWrite)
    FName ComponentTag = NAME_None;     // tag to find the right spline on the actor

    UPROPERTY(BlueprintReadWrite)
    bool bLooping = true;
};

// ---- CrowdManager ----------------------------------------------------------

UCLASS(DisplayName="Crowd Manager")
class FINDHER_API UFindHerCrowdManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    // ---- Blueprint interface ----

    /** Register a spline path NPCs may walk on */
    UFUNCTION(BlueprintCallable, Category="Crowd")
    void RegisterSplinePath(AActor* SplineOwner, FName ComponentTag, bool bLooping = true);

    /** Remove all NPCs and clear all paths */
    UFUNCTION(BlueprintCallable, Category="Crowd")
    void ClearAllNpcs();

    /** Force an immediate density update */
    UFUNCTION(BlueprintCallable, Category="Crowd")
    void RefreshNpcPool();

    // ---- Config (set before first play tick) ----

    /** NPC actor class to spawn (must have UNpcSplineWalker) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config")
    TSubclassOf<AActor> NpcActorClass;

    /** DataTable of FNpcOutfitRow for randomizing looks */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config")
    UDataTable* OutfitDataTable;

    /** Target number of active NPCs near the player */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config",
        meta=(ClampMin="0", ClampMax="200"))
    int32 TargetNpcCount = 60;

    /** Radius within which NPCs exist. Beyond this they are pooled. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config",
        meta=(ClampMin="500", ClampMax="10000"))
    float ActiveRadius = 4000.f;

    /** Minimum distance from player to spawn a new NPC */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config",
        meta=(ClampMin="200", ClampMax="3000"))
    float SpawnMinDistance = 800.f;

    /** How often (seconds) to check active/dormant NPC counts */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Crowd|Config",
        meta=(ClampMin="0.5", ClampMax="10.0"))
    float DensityUpdateInterval = 2.f;

    static UFindHerCrowdManager* Get(const UObject* WorldContext);

private:
    TArray<FNpcSplinePath> RegisteredPaths;

    UPROPERTY()
    TArray<AActor*> ActiveNpcs;

    UPROPERTY()
    TArray<AActor*> PooledNpcs;    // hidden, waiting for reuse

    FTimerHandle DensityTimerHandle;

    void OnDensityTick();
    void SpawnNpc(const FNpcSplinePath& Path, const FVector& NearLocation);
    void ReturnToPool(AActor* Npc);
    void ActivateFromPool(const FNpcSplinePath& Path, const FVector& NearLocation);

    FNpcSplinePath PickRandomPath() const;
    USplineComponent* FindSplineOnActor(AActor* Owner, FName Tag) const;
    void ApplyRandomOutfit(AActor* Npc) const;
    FVector PickSpawnLocationOnPath(const FNpcSplinePath& Path, const FVector& PlayerLoc) const;
};
