#include "AI/BTTask_WitchClimb.h"
#include "AI/WitchAIController.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MotionWarpingComponent.h"
#include "Engine/World.h"

UBTTask_WitchClimb::UBTTask_WitchClimb()
{
    NodeName    = TEXT("Witch Climb Wall");
    bNotifyTick = true;

    ClimbTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(
        UBTTask_WitchClimb, ClimbTargetKey));
}

EBTNodeResult::Type UBTTask_WitchClimb::ExecuteTask(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory)
{
    FClimbMemory* Mem = reinterpret_cast<FClimbMemory*>(NodeMemory);
    Mem->ElapsedTime  = 0.f;
    Mem->bClimbStarted = false;

    AWitchAIController* AIC = Cast<AWitchAIController>(OwnerComp.GetAIOwner());
    ACharacter* Witch = AIC ? Cast<ACharacter>(AIC->GetPawn()) : nullptr;
    if (!Witch) return EBTNodeResult::Failed;

    FVector SurfaceNormal, WarpTarget;
    if (!FindClimbSurface(Witch, SurfaceNormal, WarpTarget))
        return EBTNodeResult::Failed;

    // Stop nav movement
    AIC->StopMovement();

    // Set Motion Warp target
    if (UMotionWarpingComponent* MW =
        Witch->FindComponentByClass<UMotionWarpingComponent>())
    {
        FMotionWarpingTarget Target;
        Target.Name     = TEXT("ClimbTarget");
        Target.Location = WarpTarget;
        Target.Rotation = (-SurfaceNormal).ToOrientationRotator();
        MW->AddOrUpdateWarpTarget(Target);
    }

    // Switch to Flying movement for vertical traversal
    Witch->GetCharacterMovement()->SetMovementMode(MOVE_Flying);

    // Play climb montage (Blueprint-side via AnimMontage interface)
    UFunction* PlayFn = Witch->FindFunction(TEXT("PlayClimbMontage"));
    if (PlayFn) Witch->ProcessEvent(PlayFn, nullptr);

    Mem->bClimbStarted = true;
    return EBTNodeResult::InProgress;
}

void UBTTask_WitchClimb::TickTask(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory, float DeltaSeconds)
{
    FClimbMemory* Mem = reinterpret_cast<FClimbMemory*>(NodeMemory);
    if (!Mem->bClimbStarted) { FinishLatentTask(OwnerComp, EBTNodeResult::Failed); return; }

    Mem->ElapsedTime += DeltaSeconds;

    if (Mem->ElapsedTime >= ClimbDuration)
    {
        // Restore walking movement
        AWitchAIController* AIC = Cast<AWitchAIController>(OwnerComp.GetAIOwner());
        if (ACharacter* Witch = AIC ? Cast<ACharacter>(AIC->GetPawn()) : nullptr)
        {
            Witch->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        }

        // Clear climb flag
        if (UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent())
            BB->SetValueAsBool(BBKeys::bClimbRequired, false);

        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
}

EBTNodeResult::Type UBTTask_WitchClimb::AbortTask(UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory)
{
    AWitchAIController* AIC = Cast<AWitchAIController>(OwnerComp.GetAIOwner());
    if (ACharacter* Witch = AIC ? Cast<ACharacter>(AIC->GetPawn()) : nullptr)
    {
        Witch->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    }
    return Super::AbortTask(OwnerComp, NodeMemory);
}

bool UBTTask_WitchClimb::FindClimbSurface(APawn* Witch, FVector& OutSurfaceNormal,
    FVector& OutWarpTarget) const
{
    if (!Witch) return false;

    const FVector Start  = Witch->GetActorLocation();
    const FVector Fwd    = Witch->GetActorForwardVector();
    const FVector End    = Start + Fwd * 200.f;   // 2m forward

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Witch);

    if (Witch->GetWorld()->LineTraceSingleByChannel(Hit, Start, End,
        ECC_WorldStatic, Params))
    {
        // Must be a nearly-vertical surface
        if (FMath::Abs(Hit.Normal.Z) < 0.3f)
        {
            OutSurfaceNormal = Hit.Normal;
            OutWarpTarget    = Hit.Location + FVector(0.f, 0.f, 220.f);  // top of obstacle
            return true;
        }
    }
    return false;
}
