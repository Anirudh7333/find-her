#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_WitchCatch.generated.h"

/**
 * BT Task: triggers the witch reveal cutscene and signals game over.
 * Runs when the witch is within CatchRange (2m) of the player.
 *
 * Success: always (catch is irreversible)
 */
UCLASS()
class FINDHER_API UBTTask_WitchCatch : public UBTTaskNode
{
    GENERATED_BODY()
public:
    UBTTask_WitchCatch();
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory) override;
    virtual FString GetStaticDescription() const override
    { return TEXT("Witch catches player: play reveal, signal game over"); }
};
