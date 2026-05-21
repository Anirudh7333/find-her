#include "AI/BTTask_WitchCatch.h"
#include "AI/WitchAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Women/WomanCharacter.h"

UBTTask_WitchCatch::UBTTask_WitchCatch()
{
    NodeName = TEXT("Witch Catch Player");
    bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_WitchCatch::ExecuteTask(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory)
{
    AWitchAIController* AIC = Cast<AWitchAIController>(OwnerComp.GetAIOwner());
    if (!AIC) return EBTNodeResult::Failed;

    AWomanCharacter* Witch = Cast<AWomanCharacter>(AIC->GetPawn());
    if (!Witch) return EBTNodeResult::Failed;

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(
        OwnerComp.GetWorld(), 0);
    if (!Player) return EBTNodeResult::Failed;

    // Double-check catch range
    const float Dist = FVector::Dist(Witch->GetActorLocation(),
        Player->GetActorLocation());
    if (Dist > 250.f)  // 2.5m tolerance
        return EBTNodeResult::Failed;

    // Stop all movement
    AIC->StopMovement();

    // Face the player
    const FVector ToPlayer = (Player->GetActorLocation()
        - Witch->GetActorLocation()).GetSafeNormal2D();
    Witch->SetActorRotation(ToPlayer.ToOrientationRotator());

    // Trigger the reveal sequence (VFX, sound, animation)
    Witch->TriggerReveal();

    // Signal the game mode — this will show the game-over screen after the
    // 3.5s reveal animation. Blueprint subclass of FindHerGameMode handles timing.
    AGameModeBase* GM = UGameplayStatics::GetGameMode(OwnerComp.GetWorld());
    if (GM)
    {
        UFunction* Fn = GM->FindFunction(TEXT("OnPlayerCaught"));
        if (Fn) GM->ProcessEvent(Fn, nullptr);
    }

    return EBTNodeResult::Succeeded;
}
