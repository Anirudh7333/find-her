// WitchQueenController.cpp
#include "AI/WitchQueenController.h"
#include "Mechanics/FogManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AWitchQueenController::AWitchQueenController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AWitchQueenController::BeginPlay()
{
    Super::BeginPlay();
    // Start disguised — no additional setup needed; parent WitchAIController handles patrol
}

void AWitchQueenController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    ElapsedTime += DeltaTime;

    // Auto-reveal after timeout
    if (CurrentPhase == EQueenPhase::Disguised &&
        ElapsedTime >= AutoRevealMinutes * 60.f)
    {
        TransitionToPhase(EQueenPhase::Revealed);
        return;
    }

    if (CurrentPhase == EQueenPhase::Revealed)
        CheckProximityReveal(DeltaTime);
}

// ---------------------------------------------------------------------------

void AWitchQueenController::NotifyCorrectWitchIdentified()
{
    if (CurrentPhase != EQueenPhase::Disguised) return;

    ++CorrectIdentifications;
    if (CorrectIdentifications >= RevealThreshold)
        TransitionToPhase(EQueenPhase::Revealed);
}

void AWitchQueenController::NotifyRealGirlFound()
{
    if (CurrentPhase == EQueenPhase::Commanding) return;
    TransitionToPhase(EQueenPhase::Commanding);
}

// ---------------------------------------------------------------------------

void AWitchQueenController::TransitionToPhase(EQueenPhase NewPhase)
{
    if (CurrentPhase == NewPhase) return;
    CurrentPhase = NewPhase;

    ACharacter* QueenChar = Cast<ACharacter>(GetPawn());

    switch (NewPhase)
    {
    case EQueenPhase::Revealed:
        // Speed increase
        if (QueenChar && QueenChar->GetCharacterMovement())
            QueenChar->GetCharacterMovement()->MaxWalkSpeed *= RevealedSpeedMultiplier;

        // Fog intensifies — handled by FogManager reading queen proximity
        // No explicit call needed; FogManager ticks and finds queen by reference

        // Remove "Disguised" behavior override — parent patrol/search AI takes over
        break;

    case EQueenPhase::Commanding:
        // Stop moving — let the army work
        if (QueenChar && QueenChar->GetCharacterMovement())
            QueenChar->GetCharacterMovement()->MaxWalkSpeed = 0.f;

        if (FogManager)
            FogManager->SetQueenCommandingPhase(true);

        // Grace period timer
        GetWorld()->GetTimerManager().SetTimer(CommandingExpireTimer,
            this, &AWitchQueenController::OnCommandingPhaseExpired,
            CommandingPhaseGracePeriod, false);
        break;

    default: break;
    }

    OnQueenPhaseChanged.Broadcast(NewPhase);
}

void AWitchQueenController::CheckProximityReveal(float DeltaTime)
{
    // If player is very close while holding phone → escalate to Commanding early
    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn() || !GetPawn()) return;

    const float Dist = FVector::Dist(PC->GetPawn()->GetActorLocation(),
                                      GetPawn()->GetActorLocation());

    if (Dist < RevealTriggerRadius)
        TransitionToPhase(EQueenPhase::Commanding);
}

void AWitchQueenController::OnCommandingPhaseExpired()
{
    // Player failed to find real girl — dark ending path
    // Notify GameMode/EndingManager via delegate or direct call
    if (UGameInstance* GI = GetWorld()->GetGameInstance())
    {
        // EndingManager::Get(this)->RecordCommandingPhaseExpired();
        // For now broadcast via GameMode — implement via event in BP_GameMode_Level5
    }
    UE_LOG(LogTemp, Warning, TEXT("QueenController: CommandingPhase expired — player failed Level 5"));
}
