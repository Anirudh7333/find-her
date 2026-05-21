#include "Women/Tells/Tell_VoiceEcho.h"
#include "Components/AudioComponent.h"
#include "TimerManager.h"
#include "Women/WomanCharacter.h"

UTell_VoiceEcho::UTell_VoiceEcho()
{
    IntervalMin   = 12.f;  // fallback ambient hum interval
    IntervalMax   = 20.f;
    TellDuration  = 0.5f;
    ObserveRadius = 400.f;
    ObserveDotThreshold = 0.0f; // audio — proximity is enough, not looking
}

void UTell_VoiceEcho::BeginPlay()
{
    Super::BeginPlay();

    if (AActor* Owner = GetOwner())
    {
        PrimaryAudio = NewObject<UAudioComponent>(Owner, TEXT("PrimaryVoice"));
        PrimaryAudio->RegisterComponent();
        PrimaryAudio->AttachToComponent(Owner->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);

        EchoAudio = NewObject<UAudioComponent>(Owner, TEXT("EchoVoice"));
        EchoAudio->RegisterComponent();
        EchoAudio->AttachToComponent(Owner->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);
        EchoAudio->SetVolumeMultiplier(EchoVolumeMult);
        EchoAudio->SetPitchMultiplier(FMath::Pow(2.f, EchoPitchSemitones / 12.f));
    }
}

void UTell_VoiceEcho::PlayWithEcho(USoundBase* Sound, float VolumeMultiplier)
{
    if (!PrimaryAudio || !Sound) return;
    PrimaryAudio->SetVolumeMultiplier(VolumeMultiplier);
    PrimaryAudio->SetSound(Sound);
    PrimaryAudio->Play();

    PendingEchoSound  = Sound;
    PendingEchoVolume = VolumeMultiplier;

    GetWorld()->GetTimerManager().SetTimer(EchoTimerHandle,
        this, &UTell_VoiceEcho::FireEcho, EchoDelaySeconds, false);
}

void UTell_VoiceEcho::FireEcho()
{
    if (!EchoAudio || !PendingEchoSound.IsValid()) return;
    EchoAudio->SetVolumeMultiplier(PendingEchoVolume * EchoVolumeMult);
    EchoAudio->SetSound(PendingEchoSound.Get());
    EchoAudio->Play();
}

void UTell_VoiceEcho::OnTellBegin() {}
void UTell_VoiceEcho::OnTellEnd()   {}
