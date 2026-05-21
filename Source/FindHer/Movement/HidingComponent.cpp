// HidingComponent.cpp
#include "Movement/HidingComponent.h"
#include "Movement/ParkourComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

UHidingComponent::UHidingComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f; // 20 Hz is enough
}

void UHidingComponent::BeginPlay()
{
    Super::BeginPlay();
    Parkour = GetOwner()->FindComponentByClass<UParkourComponent>();
}

void UHidingComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (bIsHiding)
    {
        TickHiding(DeltaTime);
    }
}

// ---------------------------------------------------------------------------

bool UHidingComponent::TryHide()
{
    if (bIsHiding)
    {
        ExitHide();
        return false;
    }

    EHideSpotType Type;
    AActor* Spot = FindNearestHideSpot(Type);
    if (!Spot) return false;

    EnterHideSpot(Spot, Type);
    return true;
}

void UHidingComponent::ExitHide()
{
    if (!bIsHiding) return;

    const EHideSpotType PrevType = ActiveSpotType;

    bIsHiding       = false;
    ActiveSpotType  = EHideSpotType::None;
    ActiveHideActor = nullptr;
    SearchTimer     = 0.f;
    bNearMissActive = false;

    if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
    {
        Char->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

        // Uncrouch if we were crouching for Car hide
        if (PrevType == EHideSpotType::Car)
        {
            Char->UnCrouch();
        }
    }

    if (Parkour) Parkour->ClearState(EParkourState::InCover);

    OnHideStateChanged.Broadcast(false);
    OnExitHideSpot(PrevType);
}

float UHidingComponent::GetDetectionMultiplier() const
{
    switch (ActiveSpotType)
    {
    case EHideSpotType::Dumpster: return 0.f;
    case EHideSpotType::Car:      return 0.3f;
    case EHideSpotType::Crowd:    return 0.6f;
    default:                      return 1.f;
    }
}

// ---------------------------------------------------------------------------

AActor* UHidingComponent::FindNearestHideSpot(EHideSpotType& OutType) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return nullptr;

    TArray<AActor*> Overlapping;
    TArray<TEnumAsByte<EObjectTypeQuery>> SpotObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> SpotIgnored = { const_cast<ACharacter*>(Char) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Char->GetActorLocation(), SearchRadius,
        SpotObjectTypes, AActor::StaticClass(), SpotIgnored, Overlapping);

    AActor* Best    = nullptr;
    float   BestDist = SearchRadius + 1.f;
    EHideSpotType BestType = EHideSpotType::None;

    static const TArray<TPair<FName,EHideSpotType>> TagMap = {
        { FName("HidingDumpster"), EHideSpotType::Dumpster },
        { FName("HidingCar"),      EHideSpotType::Car      },
        { FName("HidingCrowd"),    EHideSpotType::Crowd    },
    };

    for (AActor* A : Overlapping)
    {
        for (const auto& Pair : TagMap)
        {
            if (A->ActorHasTag(Pair.Key))
            {
                const float D = FVector::Dist(Char->GetActorLocation(), A->GetActorLocation());
                if (D < BestDist)
                {
                    BestDist = D;
                    Best     = A;
                    BestType = Pair.Value;
                }
                break;
            }
        }
    }

    OutType = BestType;
    return Best;
}

void UHidingComponent::EnterHideSpot(AActor* Spot, EHideSpotType Type)
{
    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return;

    bIsHiding       = true;
    ActiveSpotType  = Type;
    ActiveHideActor = Spot;
    SearchTimer     = 0.f;

    switch (Type)
    {
    case EHideSpotType::Dumpster:
        // Teleport inside dumpster (snap to spot location + small offset up)
        Char->SetActorLocation(Spot->GetActorLocation() + FVector(0, 0, 30.f), false);
        Char->GetCharacterMovement()->DisableMovement();
        break;

    case EHideSpotType::Car:
        // Crouch behind car
        Char->Crouch();
        // Position flush to cover side of car
        {
            const FVector ToPlayer = (Char->GetActorLocation() - Spot->GetActorLocation()).GetSafeNormal();
            Char->SetActorLocation(Spot->GetActorLocation() + ToPlayer * 80.f, false);
        }
        Char->GetCharacterMovement()->MaxWalkSpeed = 0.f;
        break;

    case EHideSpotType::Crowd:
        // Blend into crowd — movement still possible but restricted
        Char->GetCharacterMovement()->MaxWalkSpeed = 120.f;
        break;
    }

    if (Parkour) Parkour->RequestState(EParkourState::InCover);

    OnHideStateChanged.Broadcast(true);
    OnEnterHideSpot(Type, Spot);
}

void UHidingComponent::TickHiding(float DeltaTime)
{
    SearchTimer += DeltaTime;

    // Near-miss check
    NearMissCheckTimer += DeltaTime;
    if (NearMissCheckTimer >= NearMissCheckInterval)
    {
        NearMissCheckTimer = 0.f;
        CheckNearMiss();
    }

    // After search duration, witches give up (fire event for AI to react)
    if (SearchTimer >= WitchSearchDuration)
    {
        SearchTimer = 0.f;
        OnWitchSearchEnded.Broadcast();
    }
}

void UHidingComponent::CheckNearMiss()
{
    float NearestDist;
    const bool bNearby = IsWitchNearby(NearestDist);

    if (bNearby && !bNearMissActive)
    {
        bNearMissActive = true;
        OnNearMissTriggered(NearestDist);
    }
    else if (!bNearby)
    {
        bNearMissActive = false;
    }
}

bool UHidingComponent::IsWitchNearby(float& OutNearestDistance) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    TArray<AActor*> Witches;
    TArray<TEnumAsByte<EObjectTypeQuery>> WitchObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> WitchIgnored = { const_cast<ACharacter*>(Char) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Char->GetActorLocation(), NearMissDistance,
        WitchObjectTypes, AActor::StaticClass(), WitchIgnored, Witches);

    OutNearestDistance = NearMissDistance + 1.f;
    bool bFound = false;

    for (AActor* A : Witches)
    {
        if (A->ActorHasTag(FName("Witch")))
        {
            const float D = FVector::Dist(Char->GetActorLocation(), A->GetActorLocation());
            if (D < OutNearestDistance)
            {
                OutNearestDistance = D;
                bFound = true;
            }
        }
    }

    return bFound;
}
