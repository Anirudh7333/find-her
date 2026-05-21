#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_RealGirlCallOut.generated.h"

/**
 * BT Task: real girl whispers the boy's name at low volume.
 * Plays SFX_RealGirl_Whisper at ~10% volume (MetaSound asset).
 * Audio is 3D spatialized — player must be within ~8m to hear it.
 *
 * Duration: 3 seconds (waits for sound to finish, then succeeds).
 */
UCLASS()
class FINDHER_API UBTTask_RealGirlCallOut : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_RealGirlCallOut();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
        float DeltaSeconds) override;
    virtual FString GetStaticDescription() const override
    { return TEXT("Real girl whispers boy's name (3D audio, 8m range)"); }

    /** MetaSound or USoundBase to play — assign SFX_RealGirl_Whisper */
    UPROPERTY(EditAnywhere, Category="CallOut")
    USoundBase* WhisperSound;

    /** Volume scale — keep this low (0.08–0.12) for subtlety */
    UPROPERTY(EditAnywhere, Category="CallOut",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float VolumeScale = 0.10f;

    /** Max attenuation distance in cm (800 = 8m) */
    UPROPERTY(EditAnywhere, Category="CallOut",
        meta=(ClampMin="100", ClampMax="2000"))
    float MaxAudibleRange = 800.f;

private:
    struct FCallOutMemory { float Elapsed; };
    uint16 GetInstanceMemorySize() const override { return sizeof(FCallOutMemory); }
    static constexpr float CallOutDuration = 3.f;
};
