#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_SharePlayerLocation.generated.h"

/**
 * BT Task: witch reports the player's current location to WitchCoordinator
 * and updates her own FlankTargetLocation blackboard key based on her role.
 *
 * Place this at the start of every Chase/Flank subtree branch so the
 * coordinator always has fresh location data.
 *
 * Returns Succeeded immediately (instant task).
 */
UCLASS()
class FINDHER_API UBTTask_SharePlayerLocation : public UBTTaskNode
{
    GENERATED_BODY()
public:
    UBTTask_SharePlayerLocation();
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory) override;
    virtual FString GetStaticDescription() const override
    { return TEXT("Share player location with WitchCoordinator; update flank target"); }
};
