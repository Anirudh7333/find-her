#include "AI/BTTask_RealGirlCallOut.h"
#include "AI/RealGirlAIController.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"

UBTTask_RealGirlCallOut::UBTTask_RealGirlCallOut()
{
    NodeName    = TEXT("Real Girl Call Out (Whisper)");
    bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_RealGirlCallOut::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    FCallOutMemory* Mem = reinterpret_cast<FCallOutMemory*>(NodeMemory);
    Mem->Elapsed = 0.f;

    ARealGirlAIController* AIC =
        Cast<ARealGirlAIController>(OwnerComp.GetAIOwner());
    APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
    if (!Pawn) return EBTNodeResult::Failed;

    if (WhisperSound)
    {
        // Build custom attenuation so only player within MaxAudibleRange hears it
        USoundAttenuation* AttSettings = NewObject<USoundAttenuation>(Pawn);
        AttSettings->Attenuation.bAttenuate             = true;
        AttSettings->Attenuation.AttenuationShapeExtents = FVector(MaxAudibleRange);
        AttSettings->Attenuation.FalloffDistance        = MaxAudibleRange;
        AttSettings->Attenuation.DistanceAlgorithm      = EAttenuationDistanceModel::Linear;

        UGameplayStatics::SpawnSoundAtLocation(
            OwnerComp.GetWorld(),
            WhisperSound,
            Pawn->GetActorLocation(),
            FRotator::ZeroRotator,
            VolumeScale,
            /*PitchScale=*/1.f,
            /*StartTime=*/0.f,
            AttSettings
        );
    }

    return EBTNodeResult::InProgress;
}

void UBTTask_RealGirlCallOut::TickTask(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory, float DeltaSeconds)
{
    FCallOutMemory* Mem = reinterpret_cast<FCallOutMemory*>(NodeMemory);
    Mem->Elapsed += DeltaSeconds;

    if (Mem->Elapsed >= CallOutDuration)
    {
        // Return to ScaredIdle — controller handles state
        ARealGirlAIController* AIC =
            Cast<ARealGirlAIController>(OwnerComp.GetAIOwner());
        if (AIC) AIC->SetRealGirlState(ERealGirlAIState::ScaredIdle);

        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
}
