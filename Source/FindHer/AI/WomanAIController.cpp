#include "AI/WomanAIController.h"
#include "AI/FindHerAITypes.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"

AWomanAIController::AWomanAIController()
{
    PrimaryActorTick.bCanEverTick = true;
    InitPerception();
}

void AWomanAIController::InitPerception()
{
    PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
    SetPerceptionComponent(*PerceptionComp);

    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->SightRadius                = DetectionConfig::SightRange_Day;
    SightConfig->LoseSightRadius            = DetectionConfig::SightRange_Day + 500.f;
    SightConfig->PeripheralVisionAngleDegrees = DetectionConfig::SightFOV_Half;
    SightConfig->SetMaxAge(5.f);
    SightConfig->AutoSuccessRangeFromLastSeenLocation = -1.f;
    SightConfig->DetectionByAffiliation.bDetectEnemies  = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

    HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
    HearingConfig->HearingRange             = DetectionConfig::HearingRange_Sprint;
    HearingConfig->SetMaxAge(3.f);
    HearingConfig->DetectionByAffiliation.bDetectEnemies  = true;
    HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;

    PerceptionComp->ConfigureSense(*SightConfig);
    PerceptionComp->ConfigureSense(*HearingConfig);
    PerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());

    PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(
        this, &AWomanAIController::OnTargetPerceptionUpdated);
}

void AWomanAIController::BeginPlay()
{
    Super::BeginPlay();

    // Find DayNightCycle in the world (attached to BP_EnvironmentManager)
    TArray<AActor*> Managers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), Managers);
    for (AActor* A : Managers)
    {
        UActorComponent* DNC = A->FindComponentByClass(
            FindObject<UClass>(nullptr, TEXT("/Script/FindHer.DayNightCycle")));
        if (DNC) { DayNightCycleComp = DNC; break; }
    }
}

void AWomanAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (BehaviorTreeAsset)
    {
        RunBehaviorTree(BehaviorTreeAsset);
        UpdateNightBlackboardKey();
    }
}

void AWomanAIController::OnUnPossess()
{
    Super::OnUnPossess();
    PerceivedPlayerActor = nullptr;
    bPlayerCurrentlySeen = false;
    bPlayerCurrentlyHeard = false;
}

void AWomanAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    TickDetection(DeltaTime);
    UpdateNightBlackboardKey();
}

// ---- Perception callback ---------------------------------------------------

void AWomanAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (Actor != Player) return;

    const bool bIsSightStimulus = Stimulus.Type ==
        UAISense::GetSenseID<UAISense_Sight>();
    const bool bIsHearingStimulus = Stimulus.Type ==
        UAISense::GetSenseID<UAISense_Hearing>();

    if (bIsSightStimulus)
    {
        bPlayerCurrentlySeen = Stimulus.WasSuccessfullySensed();
        if (bPlayerCurrentlySeen)
        {
            PerceivedPlayerActor = Actor;
            TimeSinceLoS = 0.f;
            if (UBlackboardComponent* BB = GetBlackboardComponent())
            {
                BB->SetValueAsObject(BBKeys::PlayerActor, Actor);
                BB->SetValueAsVector(BBKeys::LastKnownPlayerLoc,
                    Actor->GetActorLocation());
                BB->SetValueAsBool(BBKeys::bCanSeePlayer, true);
            }
        }
        else
        {
            if (UBlackboardComponent* BB = GetBlackboardComponent())
                BB->SetValueAsBool(BBKeys::bCanSeePlayer, false);
        }
    }

    if (bIsHearingStimulus)
    {
        bPlayerCurrentlyHeard = Stimulus.WasSuccessfullySensed();
        if (bPlayerCurrentlyHeard)
        {
            PerceivedPlayerActor = Actor;
            if (UBlackboardComponent* BB = GetBlackboardComponent())
            {
                BB->SetValueAsBool(BBKeys::bPlayerHeard, true);
                BB->SetValueAsVector(BBKeys::LastKnownPlayerLoc,
                    Stimulus.StimulusLocation);
            }
        }
        else
        {
            if (UBlackboardComponent* BB = GetBlackboardComponent())
                BB->SetValueAsBool(BBKeys::bPlayerHeard, false);
        }
    }
}

// ---- Detection tick -------------------------------------------------------

void AWomanAIController::TickDetection(float DeltaTime)
{
    UBlackboardComponent* BB = GetBlackboardComponent();
    if (!BB) return;

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player) return;

    if (bPlayerCurrentlySeen)
    {
        TimeSinceLoS = 0.f;
        const float Dist = FVector::Dist(GetPawn()->GetActorLocation(),
            Player->GetActorLocation());

        float RawRate;
        if      (Dist < 1000.f) RawRate = DetectionConfig::DetectionRateClose;
        else if (Dist < 2500.f) RawRate = DetectionConfig::DetectionRateMid;
        else                    RawRate = DetectionConfig::DetectionRateFar;

        const float Modifier = GetHidingSpotModifier();
        CurrentDetectionLevel = FMath::Min(
            CurrentDetectionLevel + RawRate * Modifier * DeltaTime, 1.f);
    }
    else
    {
        TimeSinceLoS += DeltaTime;
        CurrentDetectionLevel = FMath::Max(
            CurrentDetectionLevel - DetectionConfig::DetectionDecayRate * DeltaTime, 0.f);

        if (TimeSinceLoS >= DetectionConfig::LoSTReturnDelay)
        {
            BB->SetValueAsBool(BBKeys::bPlayerHeard, false);
            bPlayerCurrentlyHeard = false;
        }
    }

    BB->SetValueAsFloat(BBKeys::DetectionLevel, CurrentDetectionLevel);
}

// ---- Modifiers + night -----------------------------------------------------

float AWomanAIController::GetHidingSpotModifier() const
{
    switch (QueryHidingSpotNearPlayer())
    {
        case EHidingSpotType::Crowd:      return DetectionConfig::HidingMult_Crowd;
        case EHidingSpotType::Dumpster:   return DetectionConfig::HidingMult_Dumpster;
        case EHidingSpotType::DarkAlley:  return DetectionConfig::HidingMult_DarkAlley;
        case EHidingSpotType::Shadow:     return DetectionConfig::HidingMult_Shadow;
        default:                          return 1.f;
    }
}

bool AWomanAIController::IsNightTime() const
{
    // Query via blackboard (updated each tick)
    if (const UBlackboardComponent* BB = GetBlackboardComponent())
        return BB->GetValueAsBool(BBKeys::bIsNightTime);
    return false;
}

float AWomanAIController::GetEffectiveSightRange() const
{
    return IsNightTime()
        ? DetectionConfig::SightRange_Night
        : DetectionConfig::SightRange_Day;
}

void AWomanAIController::UpdateNightBlackboardKey()
{
    // We need to read the DayNightCycle. Use a simple hour check via interface.
    // DayNightCycleComp may be null if the manager wasn't placed — default to false.
    bool bNight = false;
    if (DayNightCycleComp)
    {
        // UDayNightCycle::IsNightTime() is a BlueprintPure — call via UFunction
        bool bResult = false;
        UFunction* Fn = DayNightCycleComp->FindFunction(TEXT("IsNightTime"));
        if (Fn)
        {
            DayNightCycleComp->ProcessEvent(Fn, &bResult);
            bNight = bResult;
        }
    }

    if (UBlackboardComponent* BB = GetBlackboardComponent())
        BB->SetValueAsBool(BBKeys::bIsNightTime, bNight);

    // Update sight radius dynamically
    if (SightConfig)
    {
        const float NewRange = bNight
            ? DetectionConfig::SightRange_Night
            : DetectionConfig::SightRange_Day;
        SightConfig->SightRadius     = NewRange;
        SightConfig->LoseSightRadius = NewRange + 500.f;
        if (PerceptionComp)
            PerceptionComp->RequestStimuliListenerUpdate();
    }
}

EHidingSpotType AWomanAIController::QueryHidingSpotNearPlayer() const
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player) return EHidingSpotType::None;

    const FVector PlayerLoc = Player->GetActorLocation();

    // Sphere overlap around player to find tagged hiding spot actors
    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Player);
    Params.AddIgnoredActor(GetPawn());

    GetWorld()->OverlapMultiByChannel(Overlaps, PlayerLoc,
        FQuat::Identity, ECC_WorldDynamic,
        FCollisionShape::MakeSphere(150.f), Params);

    for (const FOverlapResult& O : Overlaps)
    {
        AActor* A = O.GetActor();
        if (!A) continue;
        if (A->ActorHasTag(TEXT("HidingDumpster"))) return EHidingSpotType::Dumpster;
        if (A->ActorHasTag(TEXT("HidingCrowd")))    return EHidingSpotType::Crowd;
        if (A->ActorHasTag(TEXT("HidingAlley")))    return EHidingSpotType::DarkAlley;
        if (A->ActorHasTag(TEXT("HidingShadow")))   return EHidingSpotType::Shadow;
    }
    return EHidingSpotType::None;
}
