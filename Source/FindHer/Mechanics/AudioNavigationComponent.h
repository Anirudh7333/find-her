#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AudioNavigationComponent.generated.h"

class AWomanCharacter;
class UDialogueComponent;

/**
 * Level 4 — Abandoned Subway: Audio-based identification in darkness.
 * Attach to BP_FindHerCharacter.
 *
 * Core loop:
 *   1. Player hears a woman's voice (DialogueComponent broadcasts nearby).
 *   2. AudioNavigationComponent logs which woman is the "active speaker".
 *   3. Player can hold MarkAsReal (F key) or MarkAsWitch (G key).
 *   4. Component checks: does the speaker's voice have the 48ms echo tell?
 *      - Clean voice → is real girl → correct mark = +confidence
 *      - Echoed voice → is witch → correct mark = +confidence
 *      - Wrong mark = -confidence
 *   5. After MinListenTime seconds of listening, confidence is reliable.
 *
 * Integration with WitchAudioComponent/RealGirlAudioComponent:
 *   When DialogueComponent::OnLineStarted fires, any nearby AudioNavigationComponent
 *   is notified. The component checks AWomanCharacter::HasVoiceEchoTell() to determine
 *   if the speaker is a witch.
 *
 * This replaces visual identification in Level 4. The same UClueSubsystem records
 * the audio tell as a collected clue when the player correctly marks the real girl.
 */
USTRUCT(BlueprintType)
struct FVoiceObservation
{
    GENERATED_BODY()

    UPROPERTY() AWomanCharacter* Source     = nullptr;
    bool         bEchoDetected              = false;
    float        ListenDuration             = 0.f;  // seconds heard so far
    float        Confidence                 = 0.f;  // 0-1, rises with listen time
    float        Timestamp                  = 0.f;
};

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Audio Navigation Component")
class FINDHER_API UAudioNavigationComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAudioNavigationComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Called by nearby DialogueComponents when a line starts. */
    UFUNCTION(BlueprintCallable, Category="AudioNav")
    void NotifyVoiceHeard(AWomanCharacter* Speaker);

    /** Player marks current speaker as the real girl. */
    UFUNCTION(BlueprintCallable, Category="AudioNav")
    void MarkCurrentSpeakerAsReal();

    /** Player marks current speaker as a witch. */
    UFUNCTION(BlueprintCallable, Category="AudioNav")
    void MarkCurrentSpeakerAsWitch();

    /** Returns the currently active speaker, or nullptr if none. */
    UFUNCTION(BlueprintPure, Category="AudioNav")
    AWomanCharacter* GetCurrentSpeaker() const { return CurrentSpeaker; }

    /** Returns current listen confidence 0–1. UI can show this as a "tuning" indicator. */
    UFUNCTION(BlueprintPure, Category="AudioNav")
    float GetCurrentConfidence() const;

    // ---- Delegates ----

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FMarkResult, bool, bWasCorrect, float, Confidence);
    /** Fired after player marks a speaker. bWasCorrect = did they correctly identify? */
    UPROPERTY(BlueprintAssignable, Category="AudioNav")
    FMarkResult OnMarkResult;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSpeakerChanged, AWomanCharacter*, NewSpeaker);
    UPROPERTY(BlueprintAssignable, Category="AudioNav")
    FSpeakerChanged OnSpeakerChanged;

    // ---- Config ----

    /** Seconds of continuous listening before confidence reaches 1.0. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AudioNav")
    float FullConfidenceListenTime = 4.0f;

    /** Radius within which a speaking woman is registered as "heard". */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AudioNav")
    float HearingRadius = 1200.f;  // 12m — subway acoustics

    /** Cooldown after a mark before another can be made. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AudioNav")
    float MarkCooldown = 8.f;

private:
    bool HasEchoTell(const AWomanCharacter* Speaker) const;
    void ProcessMark(bool bPlayerClaimedReal);

    AWomanCharacter* CurrentSpeaker = nullptr;
    TArray<FVoiceObservation> Observations;
    float CurrentListenTime = 0.f;
    float MarkCooldownTimer = 0.f;
};
