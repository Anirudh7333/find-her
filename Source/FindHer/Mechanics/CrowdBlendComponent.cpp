// CrowdBlendComponent.cpp
#include "Mechanics/CrowdBlendComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/World.h"

UCrowdBlendComponent::UCrowdBlendComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f;
}

void UCrowdBlendComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UCrowdBlendComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (BreakCooldownTimer > 0.f)
        BreakCooldownTimer -= DeltaTime;

    switch (BlendState)
    {
    case ECrowdBlendState::Blending:
        BlendProgress = FMath::Clamp(BlendProgress + DeltaTime / BlendInDuration, 0.f, 1.f);
        if (BlendProgress >= 1.f)
            SetBlendState(ECrowdBlendState::Blended);
        else if (ShouldBreakBlend())
            ExitBlend();
        break;

    case ECrowdBlendState::Blended:
        if (ShouldBreakBlend())
            ExitBlend();
        break;

    case ECrowdBlendState::Exiting:
        BlendProgress = FMath::Clamp(BlendProgress - DeltaTime / BlendOutDuration, 0.f, 1.f);
        if (BlendProgress <= 0.f)
            SetBlendState(ECrowdBlendState::Inactive);
        break;

    default: break;
    }
}

// ---------------------------------------------------------------------------

void UCrowdBlendComponent::RequestBlend()
{
    if (BlendState != ECrowdBlendState::Inactive) return;
    if (!CanBeginBlend()) return;

    SetBlendState(ECrowdBlendState::Blending);
}

void UCrowdBlendComponent::ExitBlend()
{
    if (BlendState == ECrowdBlendState::Inactive) return;

    BreakCooldownTimer = BreakCooldown;
    SetBlendState(BlendProgress > 0.f ? ECrowdBlendState::Exiting : ECrowdBlendState::Inactive);
}

float UCrowdBlendComponent::GetBlendDetectionMultiplier() const
{
    if (BlendState == ECrowdBlendState::Inactive) return 1.f;
    // Lerp: Inactive=1.0, Blended=BlendedDetectionMultiplier
    return FMath::Lerp(1.f, BlendedDetectionMultiplier, BlendProgress);
}

// ---------------------------------------------------------------------------

bool UCrowdBlendComponent::CanBeginBlend() const
{
    if (BreakCooldownTimer > 0.f) return false;
    if (CountNearbyNPCs() < MinNPCsToBlend) return false;

    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    const float Speed = Char->GetCharacterMovement()->Velocity.Size();
    if (Speed > SprintBreakSpeed) return false;

    return true;
}

bool UCrowdBlendComponent::ShouldBreakBlend() const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return true;

    const float Speed = Char->GetCharacterMovement()->Velocity.Size();
    if (Speed > SprintBreakSpeed) return true;

    if (CountNearbyNPCs() < 1) return true;   // no crowd nearby at all
    if (IsChasingWitchNearby()) return true;

    return false;
}

int32 UCrowdBlendComponent::CountNearbyNPCs() const
{
    const AActor* Owner = GetOwner();
    if (!Owner) return 0;

    TArray<AActor*> Found;
    TArray<TEnumAsByte<EObjectTypeQuery>> NPCObjectTypes = { EObjectTypeQuery::ObjectTypeQuery3 };
    TArray<AActor*> NPCIgnored = { const_cast<AActor*>(Owner) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Owner->GetActorLocation(), NPCCheckRadius,
        NPCObjectTypes, AActor::StaticClass(), NPCIgnored, Found);

    int32 Count = 0;
    for (const AActor* A : Found)
        if (A->ActorHasTag(FName("CrowdNPC"))) ++Count;
    return Count;
}

bool UCrowdBlendComponent::IsChasingWitchNearby() const
{
    const AActor* Owner = GetOwner();
    if (!Owner) return false;

    TArray<AActor*> Found;
    TArray<TEnumAsByte<EObjectTypeQuery>> ChaseObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> ChaseIgnored = { const_cast<AActor*>(Owner) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Owner->GetActorLocation(), BreakOnChaseRadius,
        ChaseObjectTypes, AActor::StaticClass(), ChaseIgnored, Found);

    for (const AActor* A : Found)
        if (A->ActorHasTag(FName("Witch")) && A->ActorHasTag(FName("Chasing")))
            return true;
    return false;
}

void UCrowdBlendComponent::SetBlendState(ECrowdBlendState NewState)
{
    if (BlendState == NewState) return;
    BlendState = NewState;
    OnBlendStateChanged.Broadcast(NewState);
}
