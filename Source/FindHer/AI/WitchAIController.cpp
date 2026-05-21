#include "AI/WitchAIController.h"
#include "AI/WitchCoordinator.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AWitchAIController::AWitchAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AWitchAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    // Cache base speeds from movement component
    if (ACharacter* Ch = Cast<ACharacter>(InPawn))
    {
        BaseWalkSpeed   = Ch->GetCharacterMovement()->MaxWalkSpeed;
        BaseSprintSpeed = BaseWalkSpeed * 2.f;  // sprint = 2× walk
    }

    // Register with coordinator
    if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
        Coord->RegisterWitch(InPawn);

    TransitionToState(EWitchAIState::Patrol);
}

void AWitchAIController::OnUnPossess()
{
    APawn* PrevPawn = GetPawn();
    Super::OnUnPossess();

    if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
        Coord->UnregisterWitch(PrevPawn);

    ApplyNightSpeedBoost(false);
}

void AWitchAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);  // runs TickDetection

    // Apply night boost when night starts/ends
    const bool bNight = IsNightTime();
    if (bNight != bNightBoostActive)
        ApplyNightSpeedBoost(bNight);

    TickStateLogic(DeltaTime);
}

// ---- State machine ---------------------------------------------------------

void AWitchAIController::TransitionToState(EWitchAIState NewState)
{
    CurrentWitchState = NewState;
    SetWitchState(NewState);
    SearchTimer = 0.f;
}

void AWitchAIController::SetWitchState(EWitchAIState NewState)
{
    CurrentWitchState = NewState;
    if (UBlackboardComponent* BB = GetBlackboardComponent())
        BB->SetValueAsEnum(BBKeys::WitchAIState, static_cast<uint8>(NewState));
}

void AWitchAIController::TickStateLogic(float DeltaTime)
{
    switch (CurrentWitchState)
    {
        case EWitchAIState::Patrol: TickPatrol(); break;
        case EWitchAIState::Search: TickSearch(DeltaTime); break;
        case EWitchAIState::Chase:
        case EWitchAIState::Flank:
        case EWitchAIState::Climb: TickChase(); break;
        case EWitchAIState::Catch:  TickCatch(); break;
        default: break;
    }
}

void AWitchAIController::TickPatrol()
{
    // Transition to Search if player is detected within SearchTriggerRange
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player || !GetPawn()) return;

    const float Dist = FVector::Dist(GetPawn()->GetActorLocation(),
        Player->GetActorLocation());

    if (Dist <= DetectionConfig::SearchTriggerRange || bPlayerCurrentlyHeard)
        TransitionToState(EWitchAIState::Search);
}

void AWitchAIController::TickSearch(float DeltaTime)
{
    SearchTimer += DeltaTime;

    if (bPlayerCurrentlySeen)
    {
        // Full line-of-sight — start chasing
        TransitionToState(EWitchAIState::Chase);
        SharePlayerLocationWithCoordinator();
        UpdateFlankTarget();
        return;
    }

    if (SearchTimer >= SearchTimeout && !bPlayerCurrentlyHeard)
    {
        // Gave up
        TransitionToState(EWitchAIState::Patrol);
        if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
        {
            // Only clear if no other witch still has sight
            if (!Coord->HasValidPlayerLocation())
                Coord->ClearPlayerLocation();
        }
    }
}

void AWitchAIController::TickChase()
{
    if (!bPlayerCurrentlySeen && TimeSinceLoS >= DetectionConfig::LoSTReturnDelay)
    {
        TransitionToState(EWitchAIState::Search);
        return;
    }

    if (bPlayerCurrentlySeen) SharePlayerLocationWithCoordinator();

    // Check catch range
    if (IsPlayerInCatchRange())
        TransitionToState(EWitchAIState::Catch);

    // Update role-based target location
    UpdateFlankTarget();
}

void AWitchAIController::TickCatch()
{
    // BT task BTTask_WitchCatch handles the actual reveal — we just park here
}

// ---- Coordinator integration -----------------------------------------------

void AWitchAIController::SharePlayerLocationWithCoordinator()
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player || !GetPawn()) return;

    if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
    {
        Coord->UpdatePlayerLocation(Player->GetActorLocation(), GetPawn());
        // Also write to our own blackboard (coordinator broadcasts to all witches)
        if (UBlackboardComponent* BB = GetBlackboardComponent())
            BB->SetValueAsVector(BBKeys::LastKnownPlayerLoc, Player->GetActorLocation());
    }
}

void AWitchAIController::UpdateFlankTarget()
{
    UWitchCoordinator* Coord = UWitchCoordinator::Get(this);
    UBlackboardComponent* BB = GetBlackboardComponent();
    if (!Coord || !BB || !GetPawn()) return;

    const EWitchRole WitchRole = Coord->GetRoleForWitch(GetPawn());
    BB->SetValueAsEnum(BBKeys::WitchRole, static_cast<uint8>(WitchRole));

    switch (WitchRole)
    {
        case EWitchRole::FlankerLeft:
            BB->SetValueAsVector(BBKeys::FlankTargetLocation,
                Coord->GetFlankPosition(/*bLeft=*/true));
            break;
        case EWitchRole::FlankerRight:
            BB->SetValueAsVector(BBKeys::FlankTargetLocation,
                Coord->GetFlankPosition(/*bLeft=*/false));
            break;
        default:
            // Chaser + Rooftop use LastKnownPlayerLoc directly
            BB->SetValueAsVector(BBKeys::FlankTargetLocation,
                Coord->GetLastKnownPlayerLocation());
            break;
    }
}

// ---- Night speed boost -------------------------------------------------------

void AWitchAIController::ApplyNightSpeedBoost(bool bApply)
{
    bNightBoostActive = bApply;
    if (ACharacter* Ch = Cast<ACharacter>(GetPawn()))
    {
        UCharacterMovementComponent* CMC = Ch->GetCharacterMovement();
        const float Mult = bApply ? DetectionConfig::NightSpeedMultiplier : 1.f;
        CMC->MaxWalkSpeed   = BaseWalkSpeed   * Mult;
        CMC->MaxWalkSpeedCrouched = 150.f     * Mult;
    }
}

// ---- Catch check -----------------------------------------------------------

bool AWitchAIController::IsPlayerInCatchRange() const
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player || !GetPawn()) return false;
    return FVector::Dist(GetPawn()->GetActorLocation(),
        Player->GetActorLocation()) <= DetectionConfig::CatchRange;
}

// ---- Perception override ---------------------------------------------------

void AWitchAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    Super::OnTargetPerceptionUpdated(Actor, Stimulus);

    // If coordinator already knows the location, sync to our blackboard
    if (UWitchCoordinator* Coord = UWitchCoordinator::Get(this))
    {
        if (Coord->HasValidPlayerLocation())
        {
            if (UBlackboardComponent* BB = GetBlackboardComponent())
                BB->SetValueAsVector(BBKeys::LastKnownPlayerLoc,
                    Coord->GetLastKnownPlayerLocation());
        }
    }
}

void AWitchAIController::TickDetection(float DeltaTime)
{
    Super::TickDetection(DeltaTime);

    // Promote to Search if detection level crosses 0.1 (witch noticed something)
    if (CurrentDetectionLevel > 0.1f &&
        CurrentWitchState == EWitchAIState::Patrol)
    {
        TransitionToState(EWitchAIState::Search);
    }
    // Full detection → Chase
    if (CurrentDetectionLevel >= 1.f &&
        CurrentWitchState == EWitchAIState::Search)
    {
        TransitionToState(EWitchAIState::Chase);
    }
}
