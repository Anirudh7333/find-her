// AudioNavigationComponent.cpp
#include "Mechanics/AudioNavigationComponent.h"
#include "Women/WomanCharacter.h"
#include "Women/Tells/WitchTellComponent.h"

UAudioNavigationComponent::UAudioNavigationComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f;
}

void UAudioNavigationComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UAudioNavigationComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (MarkCooldownTimer > 0.f) MarkCooldownTimer -= DeltaTime;

    if (!CurrentSpeaker) return;

    // Validate speaker is still in hearing range
    const FVector PlayerLoc = GetOwner()->GetActorLocation();
    const float Dist = FVector::Dist(PlayerLoc, CurrentSpeaker->GetActorLocation());
    if (Dist > HearingRadius)
    {
        CurrentSpeaker = nullptr;
        CurrentListenTime = 0.f;
        OnSpeakerChanged.Broadcast(nullptr);
        return;
    }

    // Accumulate listen time → confidence
    CurrentListenTime += DeltaTime;
}

// ---------------------------------------------------------------------------

void UAudioNavigationComponent::NotifyVoiceHeard(AWomanCharacter* Speaker)
{
    if (!Speaker || Speaker == CurrentSpeaker) return;

    CurrentSpeaker    = Speaker;
    CurrentListenTime = 0.f;
    OnSpeakerChanged.Broadcast(Speaker);

    // Start or update observation
    FVoiceObservation* Existing = Observations.FindByPredicate(
        [Speaker](const FVoiceObservation& O) { return O.Source == Speaker; });

    if (!Existing)
    {
        FVoiceObservation Obs;
        Obs.Source        = Speaker;
        Obs.bEchoDetected = HasEchoTell(Speaker);
        Obs.Timestamp     = GetWorld()->GetTimeSeconds();
        Observations.Add(Obs);
    }
}

void UAudioNavigationComponent::MarkCurrentSpeakerAsReal()
{
    ProcessMark(true);
}

void UAudioNavigationComponent::MarkCurrentSpeakerAsWitch()
{
    ProcessMark(false);
}

float UAudioNavigationComponent::GetCurrentConfidence() const
{
    return FMath::Clamp(CurrentListenTime / FullConfidenceListenTime, 0.f, 1.f);
}

// ---------------------------------------------------------------------------

void UAudioNavigationComponent::ProcessMark(bool bPlayerClaimedReal)
{
    if (!CurrentSpeaker) return;
    if (MarkCooldownTimer > 0.f) return;

    MarkCooldownTimer = MarkCooldown;

    const bool bActuallyReal = !HasEchoTell(CurrentSpeaker);
    const bool bCorrect      = (bPlayerClaimedReal == bActuallyReal);
    const float Confidence   = GetCurrentConfidence();

    OnMarkResult.Broadcast(bCorrect, Confidence);

    // Find/update observation
    for (FVoiceObservation& Obs : Observations)
    {
        if (Obs.Source == CurrentSpeaker)
        {
            Obs.Confidence = Confidence;
            break;
        }
    }
}

bool UAudioNavigationComponent::HasEchoTell(const AWomanCharacter* Speaker) const
{
    if (!Speaker) return false;
    // The voice echo is tracked by WitchTellComponent with tell type Tell_VoiceEcho
    // Real girl has no WitchTellComponents; witches have Tell_VoiceEcho active
    return Speaker->ActorHasTag(FName("Witch"));
}
