#include "AI/EQSContext_WitchFlank.h"
#include "AI/WitchAIController.h"
#include "AI/FindHerAITypes.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"

void UEQSContext_WitchFlank::ProvideContext(FEnvQueryInstance& QueryInstance,
    FEnvQueryContextData& ContextData) const
{
    AAIController* AIC = Cast<AAIController>(QueryInstance.Owner.Get());
    if (!AIC) return;

    UBlackboardComponent* BB = AIC->GetBlackboardComponent();
    if (!BB) return;

    const FVector FlankLoc = BB->GetValueAsVector(BBKeys::FlankTargetLocation);
    if (FlankLoc.IsZero()) return;

    UEnvQueryItemType_Point::SetContextHelper(ContextData, FlankLoc);
}
