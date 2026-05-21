#include "AI/WitchCoordinator.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"

UWitchCoordinator::UWitchCoordinator(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PrimaryComponentTick.bCanEverTick = false;
}

// ---- Static accessor -------------------------------------------------------

UWitchCoordinator* UWitchCoordinator::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    UWorld* World = GEngine->GetWorldFromContextObject(WorldContext,
        EGetWorldErrorMode::LogAndReturnNull);
    if (!World) return nullptr;
    AGameStateBase* GS = World->GetGameState();
    return GS ? GS->FindComponentByClass<UWitchCoordinator>() : nullptr;
}

// ---- Registration ----------------------------------------------------------

void UWitchCoordinator::RegisterWitch(AActor* WitchActor)
{
    if (!WitchActor || RegisteredWitches.Contains(WitchActor)) return;
    RegisteredWitches.Add(WitchActor);
    WitchRoles.Add(WitchActor, EWitchRole::Unassigned);
}

void UWitchCoordinator::UnregisterWitch(AActor* WitchActor)
{
    RegisteredWitches.Remove(WitchActor);
    WitchRoles.Remove(WitchActor);
    if (CurrentChaser == WitchActor)
    {
        CurrentChaser = nullptr;
        ReassignRoles();
    }
}

// ---- Location sharing ------------------------------------------------------

void UWitchCoordinator::UpdatePlayerLocation(FVector PlayerLocation, AActor* ReportingWitch)
{
    LastKnownPlayerLocation = PlayerLocation;
    bHasValidLocation       = true;
    LastUpdateTime          = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;

    OnPlayerLocationShared.Broadcast(PlayerLocation);
    ReassignRoles();
}

void UWitchCoordinator::ClearPlayerLocation()
{
    bHasValidLocation = false;
    for (auto& Pair : WitchRoles)
        Pair.Value = EWitchRole::Unassigned;
    CurrentChaser = nullptr;
}

// ---- Role queries ----------------------------------------------------------

EWitchRole UWitchCoordinator::GetRoleForWitch(AActor* WitchActor) const
{
    if (const EWitchRole* Role = WitchRoles.Find(WitchActor))
        return *Role;
    return EWitchRole::Unassigned;
}

FVector UWitchCoordinator::GetFlankPosition(bool bLeftFlank, float FlankRadius) const
{
    if (!bHasValidLocation) return FVector::ZeroVector;

    const FVector ApproachDir = GetChaserApproachDir();
    // Perpendicular left or right of approach direction
    const FVector Right = FVector::CrossProduct(ApproachDir, FVector::UpVector).GetSafeNormal();
    const FVector Side  = bLeftFlank ? -Right : Right;
    return LastKnownPlayerLocation + Side * FlankRadius;
}

// ---- Role assignment -------------------------------------------------------

void UWitchCoordinator::ReassignRoles()
{
    if (RegisteredWitches.IsEmpty()) return;

    // 1. Pick best chaser (closest active witch to player)
    CurrentChaser = FindBestChaser();

    int32 FlankCount = 0;
    bool  bRooftopAssigned = false;

    for (AActor* W : RegisteredWitches)
    {
        if (!IsValid(W)) continue;

        if (W == CurrentChaser)
        {
            WitchRoles[W] = EWitchRole::Chaser;
            continue;
        }

        if (!bHasValidLocation)
        {
            WitchRoles[W] = EWitchRole::Unassigned;
            continue;
        }

        // Assign remaining roles in order
        if (FlankCount == 0)
        {
            WitchRoles[W] = EWitchRole::FlankerLeft;
            ++FlankCount;
        }
        else if (FlankCount == 1)
        {
            WitchRoles[W] = EWitchRole::FlankerRight;
            ++FlankCount;
        }
        else if (!bRooftopAssigned)
        {
            WitchRoles[W] = EWitchRole::Rooftop;
            bRooftopAssigned = true;
        }
        else
        {
            // Extra witches act as additional flankers
            WitchRoles[W] = EWitchRole::FlankerLeft;
        }
    }
}

AActor* UWitchCoordinator::FindBestChaser() const
{
    if (!bHasValidLocation) return nullptr;

    AActor* Best = nullptr;
    float   BestDist = FLT_MAX;

    for (AActor* W : RegisteredWitches)
    {
        if (!IsValid(W)) continue;
        const float D = FVector::Dist(W->GetActorLocation(), LastKnownPlayerLocation);
        if (D < BestDist) { BestDist = D; Best = W; }
    }
    return Best;
}

FVector UWitchCoordinator::GetChaserApproachDir() const
{
    if (!CurrentChaser || !bHasValidLocation) return FVector::ForwardVector;
    return (LastKnownPlayerLocation - CurrentChaser->GetActorLocation()).GetSafeNormal();
}
