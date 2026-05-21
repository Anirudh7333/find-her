#include "AI/RealGirlAIController.h"
#include "AI/WitchCoordinator.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "NavigationSystem.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"

ARealGirlAIController::ARealGirlAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ARealGirlAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    SetRealGirlState(ERealGirlAIState::Hide);
    FindAndSetHidingSpot();
}

void ARealGirlAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    TickStateLogic(DeltaTime);
}

// ---- State machine ---------------------------------------------------------

void ARealGirlAIController::SetRealGirlState(ERealGirlAIState NewState)
{
    CurrentState = NewState;
    if (UBlackboardComponent* BB = GetBlackboardComponent())
        BB->SetValueAsEnum(BBKeys::RealGirlAIState, static_cast<uint8>(NewState));
}

void ARealGirlAIController::TickStateLogic(float DeltaTime)
{
    // Global: detect witch proximity regardless of state
    FVector NearestWitch;
    const bool bWitchClose = IsWitchDangerous(NearestWitch);

    if (UBlackboardComponent* BB = GetBlackboardComponent())
    {
        BB->SetValueAsBool(BBKeys::bWitchNearby, bWitchClose);
        if (bWitchClose)
            BB->SetValueAsVector(BBKeys::NearestWitchLocation, NearestWitch);
    }

    // Flee overrides everything if witch is very close
    if (bWitchClose && CurrentState != ERealGirlAIState::Flee &&
        CurrentState != ERealGirlAIState::Recognize)
    {
        FindAndSetFleeTarget();
        SetRealGirlState(ERealGirlAIState::Flee);
    }

    switch (CurrentState)
    {
        case ERealGirlAIState::Hide:       TickHide(); break;
        case ERealGirlAIState::ScaredIdle: TickScaredIdle(DeltaTime); break;
        case ERealGirlAIState::Flee:       TickFlee(); break;
        case ERealGirlAIState::Recognize:  break;  // BT task handles this
        default: break;
    }
}

void ARealGirlAIController::TickHide()
{
    // Transition to ScaredIdle once she reaches the hiding spot
    // (BT move task completion triggers this — we check via distance)
    if (!GetPawn()) return;

    UBlackboardComponent* BB = GetBlackboardComponent();
    if (!BB) return;

    const FVector HideLoc = BB->GetValueAsVector(BBKeys::HidingSpotLocation);
    const float Dist = FVector::Dist(GetPawn()->GetActorLocation(), HideLoc);

    if (Dist < 150.f)
        SetRealGirlState(ERealGirlAIState::ScaredIdle);

    if (CanRecognizePlayer())
        SetRealGirlState(ERealGirlAIState::Recognize);
}

void ARealGirlAIController::TickScaredIdle(float DeltaTime)
{
    CallOutTimer += DeltaTime;
    if (CallOutTimer >= CallOutInterval)
    {
        CallOutTimer = 0.f;
        SetRealGirlState(ERealGirlAIState::CallOut);
        // BT task BTTask_RealGirlCallOut handles the actual sound.
        // After 3s it returns, and the state transitions back here.
        // The controller will see ScaredIdle on next tick unless another
        // transition fires, which is fine — the BT drives CallOut duration.
    }

    if (CanRecognizePlayer())
        SetRealGirlState(ERealGirlAIState::Recognize);
}

void ARealGirlAIController::TickFlee()
{
    if (!GetPawn()) return;
    UBlackboardComponent* BB = GetBlackboardComponent();
    if (!BB) return;

    const FVector FleeLoc = BB->GetValueAsVector(BBKeys::FleeTargetLocation);
    const float Dist = FVector::Dist(GetPawn()->GetActorLocation(), FleeLoc);

    if (Dist < 200.f)
    {
        // Reached flee target — hide here
        BB->SetValueAsVector(BBKeys::HidingSpotLocation, FleeLoc);
        SetRealGirlState(ERealGirlAIState::ScaredIdle);
    }
}

// ---- Navigation helpers ----------------------------------------------------

bool ARealGirlAIController::FindAndSetHidingSpot()
{
    if (!GetWorld() || !GetPawn()) return false;

    TArray<AActor*> HidingSpots;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), HidingSpotActorTag, HidingSpots);
    if (HidingSpots.IsEmpty()) return false;

    // Pick the closest hiding spot that is NOT within WitchDangerRadius of any witch
    FVector BestLoc = FVector::ZeroVector;
    float   BestScore = FLT_MAX;

    for (AActor* Spot : HidingSpots)
    {
        if (!Spot) continue;
        const FVector Loc = Spot->GetActorLocation();
        const float DistToSelf = FVector::Dist(GetPawn()->GetActorLocation(), Loc);

        // Penalize spots close to witches
        float WitchPenalty = 0.f;
        if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
        {
            if (Coord->HasValidPlayerLocation())
            {
                const float WitchDist = FVector::Dist(Loc,
                    Coord->GetLastKnownPlayerLocation());
                if (WitchDist < WitchDangerRadius * 2.f)
                    WitchPenalty = 50000.f;
            }
        }

        const float Score = DistToSelf + WitchPenalty;
        if (Score < BestScore) { BestScore = Score; BestLoc = Loc; }
    }

    if (BestLoc.IsZero()) return false;

    if (UBlackboardComponent* BB = GetBlackboardComponent())
        BB->SetValueAsVector(BBKeys::HidingSpotLocation, BestLoc);
    return true;
}

bool ARealGirlAIController::FindAndSetFleeTarget()
{
    if (!GetWorld() || !GetPawn()) return false;

    FVector NearestWitch;
    IsWitchDangerous(NearestWitch);

    // Find a nav-reachable point away from the witch
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    if (!NavSys) return false;

    const FVector AwayDir = (GetPawn()->GetActorLocation() - NearestWitch).GetSafeNormal();
    const FVector TargetBase = GetPawn()->GetActorLocation() + AwayDir * 1500.f;

    FNavLocation NavLoc;
    const bool bFound = NavSys->GetRandomReachablePointInRadius(
        TargetBase, 400.f, NavLoc);

    if (bFound)
    {
        if (UBlackboardComponent* BB = GetBlackboardComponent())
            BB->SetValueAsVector(BBKeys::FleeTargetLocation, NavLoc.Location);
        return true;
    }
    return false;
}

// ---- Witch proximity -------------------------------------------------------

bool ARealGirlAIController::IsWitchDangerous(FVector& OutNearestWitchLoc) const
{
    if (!GetWorld() || !GetPawn()) return false;

    // Use WitchCoordinator's last known player location as a proxy —
    // if witches are actively chasing, they're somewhere near that spot.
    if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
    {
        if (Coord->HasValidPlayerLocation())
        {
            // Find any registered witch actor
            // (We can't call GetRegisteredWitches directly, but we can find actors with the witch tag)
        }
    }

    // Direct sphere overlap approach — witches have the "Witch" actor tag
    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetPawn());

    GetWorld()->OverlapMultiByChannel(Overlaps,
        GetPawn()->GetActorLocation(), FQuat::Identity,
        ECC_Pawn,
        FCollisionShape::MakeSphere(WitchDangerRadius), Params);

    float BestDist = FLT_MAX;
    bool  bFound   = false;

    for (const FOverlapResult& O : Overlaps)
    {
        if (!O.GetActor()) continue;
        if (O.GetActor()->ActorHasTag(TEXT("Witch")))
        {
            const float D = FVector::Dist(GetPawn()->GetActorLocation(),
                O.GetActor()->GetActorLocation());
            if (D < BestDist) { BestDist = D; OutNearestWitchLoc = O.GetActor()->GetActorLocation(); bFound = true; }
        }
    }
    return bFound;
}

// ---- Player recognition ----------------------------------------------------

bool ARealGirlAIController::CanRecognizePlayer() const
{
    if (!bPlayerHasClues) return false;
    return IsPlayerClose();
}

bool ARealGirlAIController::IsPlayerClose() const
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player || !GetPawn()) return false;
    return FVector::Dist(GetPawn()->GetActorLocation(),
        Player->GetActorLocation()) <= RecognizeRange;
}

void ARealGirlAIController::NotifyPlayerHasClues(bool bHasClues)
{
    bPlayerHasClues = bHasClues;
    if (UBlackboardComponent* BB = GetBlackboardComponent())
        BB->SetValueAsBool(BBKeys::bPlayerHasClues, bHasClues);
}

// ---- Perception override ---------------------------------------------------

void ARealGirlAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    // Real girl doesn't react to player perception — only witch proximity matters
    // (handled via actor tag overlap in TickStateLogic)
}
