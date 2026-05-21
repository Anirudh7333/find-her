#include "AI/BTTask_SharePlayerLocation.h"
#include "AI/WitchAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_SharePlayerLocation::UBTTask_SharePlayerLocation()
{
    NodeName    = TEXT("Share Player Location");
    bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_SharePlayerLocation::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AWitchAIController* AIC = Cast<AWitchAIController>(OwnerComp.GetAIOwner());
    if (!AIC) return EBTNodeResult::Failed;

    AIC->SharePlayerLocationWithCoordinator();
    AIC->UpdateFlankTarget();

    return EBTNodeResult::Succeeded;
}
