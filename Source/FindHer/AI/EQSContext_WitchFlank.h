#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryContext.h"
#include "EQSContext_WitchFlank.generated.h"

/**
 * EQS Context: provides the flank target location for a witch.
 * Returns the FlankTargetLocation blackboard key as the query origin.
 *
 * Used by EQS_FlankApproach query to score navigation grid points
 * near the flanking position, avoiding the chaser's direct approach line.
 */
UCLASS()
class FINDHER_API UEQSContext_WitchFlank : public UEnvQueryContext
{
    GENERATED_BODY()

public:
    virtual void ProvideContext(FEnvQueryInstance& QueryInstance,
        FEnvQueryContextData& ContextData) const override;
};
