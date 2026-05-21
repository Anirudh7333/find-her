#include "AI/BTService_UpdateDetection.h"
#include "AI/WomanAIController.h"
#include "AI/WitchAIController.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_UpdateDetection::UBTService_UpdateDetection()
{
    NodeName = TEXT("Update Detection State");
    Interval = 0.1f;
    RandomDeviation = 0.f;
    bNotifyTick = true;
    bNotifyCeaseRelevant = false;
}

void UBTService_UpdateDetection::TickNode(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory, float DeltaSeconds)
{
    AWomanAIController* AIC = Cast<AWomanAIController>(OwnerComp.GetAIOwner());
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!AIC || !BB) return;

    BB->SetValueAsFloat(BBKeys::DetectionLevel, AIC->CurrentDetectionLevel);

    // Mirror the witch state enum if this is a witch controller
    AWitchAIController* WIC = Cast<AWitchAIController>(AIC);
    if (WIC)
    {
        BB->SetValueAsEnum(BBKeys::WitchAIState,
            static_cast<uint8>(WIC->GetWitchState()));
        // Catch-range check — directly transition to Catch state in the
        // controller tick is authoritative, but we confirm here too
        if (WIC->IsPlayerInCatchRange())
            WIC->SetWitchState(EWitchAIState::Catch);
    }
}
