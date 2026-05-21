#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_VoiceEcho.generated.h"

class UAudioComponent;

/**
 * WITCH 4 — Voice has a 0.05s delay echo on every spoken line.
 *
 * Implementation:
 *   A secondary UAudioComponent plays the same voice cue with a fixed delay.
 *   Volume of the echo is set to 0.3 of original.
 *   Pitch of the echo is slightly lower (-2 semitones) for an unnatural quality.
 *
 *   The "tell" window here works differently: on ANY voice cue played on
 *   the primary audio component, OnTellBegin fires automatically (not on a
 *   timer). The interval/duration fields govern a fallback ambient hum
 *   that also has the echo when the character is not actively speaking.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Voice Echo")
class FINDHER_API UTell_VoiceEcho : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_VoiceEcho();

    /** Called by the AI/dialogue system whenever this witch plays a voice line. */
    UFUNCTION(BlueprintCallable, Category="WitchTell|VoiceEcho")
    void PlayWithEcho(USoundBase* Sound, float VolumeMultiplier = 1.f);

    UPROPERTY(EditAnywhere, Category="VoiceEcho")
    float EchoDelaySeconds = 0.05f;

    UPROPERTY(EditAnywhere, Category="VoiceEcho")
    float EchoVolumeMult = 0.30f;

    UPROPERTY(EditAnywhere, Category="VoiceEcho")
    float EchoPitchSemitones = -2.f;

protected:
    virtual void BeginPlay() override;
    virtual void OnTellBegin() override;
    virtual void OnTellEnd() override;

private:
    UPROPERTY()
    UAudioComponent* PrimaryAudio = nullptr;

    UPROPERTY()
    UAudioComponent* EchoAudio = nullptr;

    FTimerHandle EchoTimerHandle;
    TWeakObjectPtr<USoundBase> PendingEchoSound;
    float PendingEchoVolume = 1.f;

    void FireEcho();
};
