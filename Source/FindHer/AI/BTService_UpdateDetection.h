#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_UpdateDetection.generated.h"

/**
 * BT Service — runs every Interval seconds on any active BT node.
 * Reads DetectionLevel from the AI controller and writes it to the
 * blackboard. Also updates bCanSeePlayer and bIsNightTime so the
 * decorators in the tree always have fresh values.
 *
 * Attach this service to the root Selector so it always runs.
 * Interval: 0.1s (10 ticks/sec for responsiveness).
 */
UCLASS()
class FINDHER_API UBTService_UpdateDetection : public UBTService
{
    GENERATED_BODY()

public:
    UBTService_UpdateDetection();

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory, float DeltaSeconds) override;
};
