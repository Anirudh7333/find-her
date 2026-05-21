#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BTTask_WitchClimb.generated.h"

/**
 * BT Task: triggers the witch wall-climb sequence.
 * Only fires when the witch's role is Rooftop and she has a valid ClimbTarget.
 *
 * Reads: ClimbTargetLocation (Vector BB key)
 * Writes: bClimbRequired (clears it on completion)
 *
 * Returns Succeeded after the climb animation completes (3s).
 * Returns Failed if no valid surface is found.
 */
UCLASS()
class FINDHER_API UBTTask_WitchClimb : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_WitchClimb();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
        float DeltaSeconds) override;
    virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory) override;
    virtual FString GetStaticDescription() const override
    { return TEXT("Witch scales a wall/rooftop (3s animation)"); }

    UPROPERTY(EditAnywhere, Category="Climb")
    FBlackboardKeySelector ClimbTargetKey;

private:
    struct FClimbMemory
    {
        float ElapsedTime;
        bool  bClimbStarted;
    };

    uint16 GetInstanceMemorySize() const override
    { return sizeof(FClimbMemory); }

    // LineTrace forward to find climbable surface
    bool FindClimbSurface(APawn* Witch, FVector& OutSurfaceNormal,
        FVector& OutWarpTarget) const;

    static constexpr float ClimbDuration = 3.f;  // matches M_Witch_ClimbWall montage
};
