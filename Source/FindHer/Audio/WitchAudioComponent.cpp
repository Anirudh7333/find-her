// WitchAudioComponent.cpp
#include "Audio/WitchAudioComponent.h"
#include "Audio/DialogueComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"

UWitchAudioComponent::UWitchAudioComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.1f;
}

void UWitchAudioComponent::BeginPlay()
{
    Super::BeginPlay();

    Dialogue = GetOwner()->FindComponentByClass<UDialogueComponent>();

    // Wire whisper attenuation to dialogue component
    if (Dialogue && WhisperAttenuation)
    {
        Dialogue->DefaultAttenuation = WhisperAttenuation;
        Dialogue->VolumeMultiplier   = 0.65f; // whispered
    }

    // Breath loop (always-on subtle supernatural ambient)
    if (SupernaturalBreathLoop)
    {
        BreathAC = UGameplayStatics::SpawnSoundAttached(SupernaturalBreathLoop,
            GetOwner()->GetRootComponent(), NAME_None,
            FVector::ZeroVector, EAttachLocation::SnapToTarget,
            true, 0.12f, 1.f, 0.f, WhisperAttenuation);
    }
}

void UWitchAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (!bInSearchState) return;

    WhisperTimer += DeltaTime;
    if (WhisperTimer >= NextWhisperTime)
    {
        WhisperTimer = 0.f;
        NextWhisperTime = WhisperInterval + FMath::RandRange(-WhisperIntervalJitter, WhisperIntervalJitter);
        NextWhisperTime = FMath::Max(NextWhisperTime, 4.f);

        if (Dialogue && !SearchWhisperLines.IsEmpty())
        {
            Dialogue->PlayRandomFrom(SearchWhisperLines);
        }
    }
}

// ---------------------------------------------------------------------------

void UWitchAudioComponent::OnEnterSearchState()
{
    bInSearchState  = true;
    WhisperTimer    = WhisperInterval * 0.5f; // play first whisper sooner
    NextWhisperTime = WhisperInterval;

    if (Dialogue && WhisperAttenuation)
        Dialogue->DefaultAttenuation = WhisperAttenuation;
}

void UWitchAudioComponent::OnEnterChaseState()
{
    bInSearchState = false;

    if (Dialogue)
    {
        // Switch to louder chase attenuation
        if (ChaseAttenuation) Dialogue->DefaultAttenuation = ChaseAttenuation;
        Dialogue->VolumeMultiplier = 1.0f;

        if (!ChaseLines.IsEmpty())
        {
            Dialogue->StopCurrentLine();
            Dialogue->PlayRandomFrom(ChaseLines);
        }
    }
}

void UWitchAudioComponent::PlayRevealSting()
{
    bInSearchState = false;
    if (Dialogue) Dialogue->StopCurrentLine();

    if (RevealStingSound)
    {
        // Non-attenuated — heard everywhere when caught
        UGameplayStatics::PlaySound2D(this, RevealStingSound, 1.f, 1.f, 0.f);
    }
}

void UWitchAudioComponent::OnEnterPatrolState()
{
    bInSearchState = false;
    WhisperTimer   = 0.f;

    if (Dialogue) Dialogue->StopCurrentLine();
}

void UWitchAudioComponent::StartBreathLoop()
{
    if (BreathAC && !BreathAC->IsPlaying()) BreathAC->Play();
}

void UWitchAudioComponent::StopBreathLoop()
{
    if (BreathAC) BreathAC->Stop();
}
