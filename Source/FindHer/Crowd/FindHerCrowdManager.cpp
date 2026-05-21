#include "Crowd/FindHerCrowdManager.h"
#include "Crowd/NpcSplineWalker.h"
#include "Components/SplineComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

// ---- Subsystem lifecycle ---------------------------------------------------

void UFindHerCrowdManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
}

void UFindHerCrowdManager::Deinitialize()
{
    ClearAllNpcs();
    Super::Deinitialize();
}

// ---- Static accessor -------------------------------------------------------

UFindHerCrowdManager* UFindHerCrowdManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    UWorld* World = GEngine->GetWorldFromContextObject(WorldContext,
        EGetWorldErrorMode::LogAndReturnNull);
    if (!World) return nullptr;
    UGameInstance* GI = World->GetGameInstance();
    return GI ? GI->GetSubsystem<UFindHerCrowdManager>() : nullptr;
}

// ---- Public interface -------------------------------------------------------

void UFindHerCrowdManager::RegisterSplinePath(AActor* SplineOwner, FName ComponentTag, bool bLoop)
{
    if (!SplineOwner) return;
    FNpcSplinePath Path;
    Path.SplineOwner   = SplineOwner;
    Path.ComponentTag  = ComponentTag;
    Path.bLooping      = bLoop;
    RegisteredPaths.Add(Path);

    // Start density timer on first registration
    if (!DensityTimerHandle.IsValid() && SplineOwner->GetWorld())
    {
        SplineOwner->GetWorld()->GetTimerManager().SetTimer(
            DensityTimerHandle, this, &UFindHerCrowdManager::OnDensityTick,
            DensityUpdateInterval, /*bLoop=*/true
        );
    }
}

void UFindHerCrowdManager::ClearAllNpcs()
{
    for (AActor* N : ActiveNpcs)  { if (N) N->Destroy(); }
    for (AActor* N : PooledNpcs)  { if (N) N->Destroy(); }
    ActiveNpcs.Empty();
    PooledNpcs.Empty();
}

void UFindHerCrowdManager::RefreshNpcPool()
{
    OnDensityTick();
}

// ---- Internal density management -------------------------------------------

void UFindHerCrowdManager::OnDensityTick()
{
    UWorld* World = GetGameInstance()->GetWorld();
    if (!World || RegisteredPaths.IsEmpty()) return;

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(World, 0);
    if (!Player) return;

    const FVector PlayerLoc = Player->GetActorLocation();

    // Return NPCs that wandered too far
    for (int32 i = ActiveNpcs.Num() - 1; i >= 0; --i)
    {
        AActor* Npc = ActiveNpcs[i];
        if (!Npc || !IsValid(Npc))
        {
            ActiveNpcs.RemoveAt(i);
            continue;
        }
        if (FVector::Dist(Npc->GetActorLocation(), PlayerLoc) > ActiveRadius)
        {
            ReturnToPool(Npc);
            ActiveNpcs.RemoveAt(i);
        }
    }

    // Spawn or activate NPCs to reach target count
    const int32 Deficit = TargetNpcCount - ActiveNpcs.Num();
    for (int32 i = 0; i < Deficit; ++i)
    {
        const FNpcSplinePath Path = PickRandomPath();
        if (!Path.SplineOwner) break;

        const FVector SpawnLoc = PickSpawnLocationOnPath(Path, PlayerLoc);
        if (SpawnLoc.IsZero()) continue;

        if (PooledNpcs.Num() > 0)
            ActivateFromPool(Path, SpawnLoc);
        else
            SpawnNpc(Path, SpawnLoc);
    }
}

void UFindHerCrowdManager::SpawnNpc(const FNpcSplinePath& Path, const FVector& SpawnLoc)
{
    UWorld* World = GetGameInstance()->GetWorld();
    if (!World || !NpcActorClass) return;

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AActor* Npc = World->SpawnActor<AActor>(NpcActorClass, SpawnLoc, FRotator::ZeroRotator, Params);
    if (!Npc) return;

    // Assign spline walker
    USplineComponent* Spline = FindSplineOnActor(Path.SplineOwner, Path.ComponentTag);
    if (UNpcSplineWalker* Walker = Npc->FindComponentByClass<UNpcSplineWalker>())
    {
        Walker->AssignSpline(Spline, -1.f, Path.bLooping);
    }

    ApplyRandomOutfit(Npc);
    ActiveNpcs.Add(Npc);
}

void UFindHerCrowdManager::ReturnToPool(AActor* Npc)
{
    if (!Npc) return;
    Npc->SetActorHiddenInGame(true);
    Npc->SetActorEnableCollision(false);
    // Move off-screen so physics/tick doesn't run where the player can see
    Npc->SetActorLocation(FVector(0.f, 0.f, -10000.f));
    PooledNpcs.Add(Npc);
}

void UFindHerCrowdManager::ActivateFromPool(const FNpcSplinePath& Path, const FVector& NearLocation)
{
    AActor* Npc = PooledNpcs.Last();
    PooledNpcs.RemoveAt(PooledNpcs.Num() - 1);

    if (!Npc || !IsValid(Npc))
    {
        SpawnNpc(Path, NearLocation);
        return;
    }

    Npc->SetActorLocation(NearLocation);
    Npc->SetActorHiddenInGame(false);
    Npc->SetActorEnableCollision(true);

    USplineComponent* Spline = FindSplineOnActor(Path.SplineOwner, Path.ComponentTag);
    if (UNpcSplineWalker* Walker = Npc->FindComponentByClass<UNpcSplineWalker>())
    {
        Walker->AssignSpline(Spline, -1.f, Path.bLooping);
    }

    ApplyRandomOutfit(Npc);
    ActiveNpcs.Add(Npc);
}

// ---- Helpers ---------------------------------------------------------------

FNpcSplinePath UFindHerCrowdManager::PickRandomPath() const
{
    if (RegisteredPaths.IsEmpty()) return FNpcSplinePath{};
    return RegisteredPaths[FMath::RandRange(0, RegisteredPaths.Num() - 1)];
}

USplineComponent* UFindHerCrowdManager::FindSplineOnActor(AActor* Owner, FName Tag) const
{
    if (!Owner) return nullptr;
    TArray<USplineComponent*> Splines;
    Owner->GetComponents<USplineComponent>(Splines);
    if (Tag == NAME_None && Splines.Num() > 0) return Splines[0];
    for (USplineComponent* S : Splines)
    {
        if (S->ComponentHasTag(Tag)) return S;
    }
    return Splines.Num() > 0 ? Splines[0] : nullptr;
}

void UFindHerCrowdManager::ApplyRandomOutfit(AActor* Npc) const
{
    if (!OutfitDataTable || !Npc) return;

    TArray<FNpcOutfitRow*> Rows;
    OutfitDataTable->GetAllRows<FNpcOutfitRow>(TEXT("CrowdManager"), Rows);
    if (Rows.IsEmpty()) return;

    // Weighted random selection
    int32 TotalWeight = 0;
    for (const FNpcOutfitRow* Row : Rows) TotalWeight += Row->SelectionWeight;

    int32 Roll = FMath::RandRange(1, TotalWeight);
    FNpcOutfitRow* Chosen = nullptr;
    for (FNpcOutfitRow* Row : Rows)
    {
        Roll -= Row->SelectionWeight;
        if (Roll <= 0) { Chosen = Row; break; }
    }
    if (!Chosen) Chosen = Rows[0];

    // Apply material overrides (mesh swap is Blueprint-side to avoid skeletal complexity)
    TArray<UMeshComponent*> Meshes;
    Npc->GetComponents<UMeshComponent>(Meshes);
    for (UMeshComponent* Mesh : Meshes)
    {
        for (const auto& Pair : Chosen->MaterialOverrides)
        {
            UMaterialInterface* Mat = Pair.Value.LoadSynchronous();
            if (Mat) Mesh->SetMaterial(Pair.Key, Mat);
        }
    }
}

FVector UFindHerCrowdManager::PickSpawnLocationOnPath(const FNpcSplinePath& Path,
    const FVector& PlayerLoc) const
{
    USplineComponent* Spline = FindSplineOnActor(Path.SplineOwner, Path.ComponentTag);
    if (!Spline) return FVector::ZeroVector;

    // Find a point on the spline that is within [SpawnMinDistance, ActiveRadius] from player
    const float SplineLen = Spline->GetSplineLength();
    for (int32 Attempt = 0; Attempt < 8; ++Attempt)
    {
        const float Dist = FMath::RandRange(0.f, SplineLen);
        const FVector Loc = Spline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
        const float PlayerDist = FVector::Dist(Loc, PlayerLoc);
        if (PlayerDist >= SpawnMinDistance && PlayerDist <= ActiveRadius)
            return Loc;
    }
    return FVector::ZeroVector;
}
