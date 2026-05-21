// RealGirlAudioComponent.cpp
#include "Audio/RealGirlAudioComponent.h"
#include "Audio/DialogueComponent.h"
#include "Movement/HidingComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

URealGirlAudioComponent::URealGirlAudioComponent()
{
    PrimaryComponentTick.bCanEverTick  = true;
    PrimaryComponentTick.TickInterval  = 0.2f;
}

void URealGirlAudioComponent::BeginPlay()
{
    Super::BeginPlay();
    Dialogue = GetOwner()->FindComponentByClass<UDialogueComponent>();
}

void URealGirlAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    if (!Dialogue) return;

    ProximityCheckTimer += DeltaTime;
    if (ProximityCheckTimer < ProximityCheckInterval) return;
    ProximityCheckTimer = 0.f;

    // Immediate proximity override — switch to whisper attenuation
    const float DistToPlayer = GetDistanceToPlayer();
    if (DistToPlayer < ProximityTriggerDist)
    {
        if (WhisperAttenuation)
        {
            Dialogue->DefaultAttenuation  = WhisperAttenuation;
            Dialogue->VolumeMultiplier    = 0.5f;
        }
        // Proximity whispers fire more frequently than the base CallOut AI state
        SelectAndPlayForState(ERealGirlAIState::ScaredIdle);
        return;
    }

    // Danger override — witch too close to real girl
    const float WitchDist = GetNearestWitchToSelf();
    if (WitchDist < WitchDangerDist)
    {
        if (Dialogue && !DangerLines.IsEmpty())
        {
            if (WhisperAttenuation) Dialogue->DefaultAttenuation = WhisperAttenuation;
            Dialogue->VolumeMultiplier = 0.45f;
            Dialogue->PlayRandomFrom(DangerLines);
        }
        return;
    }

    // Normal state-based selection
    SelectAndPlayForState(CurrentAIState);
}

// ---------------------------------------------------------------------------

void URealGirlAudioComponent::OnAIStateChanged(ERealGirlAIState NewState)
{
    CurrentAIState = NewState;

    if (!Dialogue) return;

    // Switch attenuation based on state
    switch (NewState)
    {
    case ERealGirlAIState::CallOut:
        if (CalloutAttenuation)  Dialogue->DefaultAttenuation = CalloutAttenuation;
        Dialogue->VolumeMultiplier = 0.85f;
        Dialogue->PlayRandomFrom(CalloutLines);
        break;

    case ERealGirlAIState::Recognize:
        if (WhisperAttenuation)  Dialogue->DefaultAttenuation = WhisperAttenuation;
        Dialogue->VolumeMultiplier = 0.7f;
        Dialogue->PlayRandomFrom(RecognitionLines);
        break;

    case ERealGirlAIState::Hide:
    case ERealGirlAIState::Flee:
        Dialogue->StopCurrentLine();
        break;

    default: break;
    }
}

void URealGirlAudioComponent::PlayReunionLine()
{
    if (!Dialogue || ReunionLines.IsEmpty()) return;
    if (WhisperAttenuation) Dialogue->DefaultAttenuation = WhisperAttenuation;
    Dialogue->VolumeMultiplier = 1.f;
    Dialogue->PlayRandomFrom(ReunionLines);
}

// ---------------------------------------------------------------------------

void URealGirlAudioComponent::SelectAndPlayForState(ERealGirlAIState State)
{
    if (!Dialogue) return;

    const bool bPlayerHiding = PlayerIsHiding();

    if (bPlayerHiding && !HidingLines.IsEmpty())
    {
        Dialogue->PlayRandomFrom(HidingLines);
        return;
    }

    switch (State)
    {
    case ERealGirlAIState::ScaredIdle:
        if (!ProximityLines.IsEmpty()) Dialogue->PlayRandomFrom(ProximityLines);
        break;
    case ERealGirlAIState::CallOut:
        if (!CalloutLines.IsEmpty()) Dialogue->PlayRandomFrom(CalloutLines);
        break;
    case ERealGirlAIState::Recognize:
        if (!RecognitionLines.IsEmpty()) Dialogue->PlayRandomFrom(RecognitionLines);
        break;
    default: break;
    }
}

float URealGirlAudioComponent::GetDistanceToPlayer() const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return 99999.f;

    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return 99999.f;

    return FVector::Dist(Char->GetActorLocation(), PC->GetPawn()->GetActorLocation());
}

float URealGirlAudioComponent::GetNearestWitchToSelf() const
{
    const AActor* Owner = GetOwner();
    if (!Owner) return 99999.f;

    TArray<AActor*> Actors;
    TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = { EObjectTypeQuery::ObjectTypeQuery1 };
    TArray<AActor*> Ignored = { const_cast<AActor*>(Owner) };
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
        Owner->GetActorLocation(), WitchDangerDist + 100.f,
        ObjectTypes, AActor::StaticClass(), Ignored, Actors);

    float Nearest = 99999.f;
    for (const AActor* A : Actors)
    {
        if (A->ActorHasTag(FName("Witch")))
        {
            Nearest = FMath::Min(Nearest,
                FVector::Dist(Owner->GetActorLocation(), A->GetActorLocation()));
        }
    }
    return Nearest;
}

bool URealGirlAudioComponent::PlayerIsHiding() const
{
    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return false;
    const UHidingComponent* HC = PC->GetPawn()->FindComponentByClass<UHidingComponent>();
    return HC && HC->IsHiding();
}
