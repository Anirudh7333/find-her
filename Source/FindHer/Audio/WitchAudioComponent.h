#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Audio/DialogueComponent.h"
#include "AI/FindHerAITypes.h"
#include "WitchAudioComponent.generated.h"

class USoundAttenuation;
class UAudioComponent;

/**
 * Witch-specific audio component. Attach to AWomanCharacter (witch variants).
 *
 * Spatial behavior:
 *   Whispers:  max 20m, binaural HRTF, low-pass filter beyond 8m
 *   Chase vox: max 30m, louder, urgent pitch variation
 *   Footsteps: eerie near-silent sound, max 6m, binaural
 *   Reveal sting: non-attenuated one-shot on catch
 *
 * Called by WitchAIController on state transitions:
 *   Patrol → (silent)
 *   Search → PlaySearchWhisper() every WitchWhisperInterval seconds
 *   Chase  → PlayChaseVocal() once, then PlayChaseLoop()
 *   Catch  → PlayRevealSting()
 *
 * All lines feed into DialogueComponent so subtitles remain optional.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Witch Audio Component")
class FINDHER_API UWitchAudioComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWitchAudioComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Called by WitchAIController when entering Search state. */
    UFUNCTION(BlueprintCallable, Category="WitchAudio")
    void OnEnterSearchState();

    /** Called by WitchAIController when entering Chase state. */
    UFUNCTION(BlueprintCallable, Category="WitchAudio")
    void OnEnterChaseState();

    /** Called when catching the player (BTTask_WitchCatch). */
    UFUNCTION(BlueprintCallable, Category="WitchAudio")
    void PlayRevealSting();

    /** Called when returning to Patrol (silence dialogue). */
    UFUNCTION(BlueprintCallable, Category="WitchAudio")
    void OnEnterPatrolState();

    // ---- Dialogue lines (assign in BP_WitchCharacter) ----

    /** 20 search/callout whisper lines (FDialogueLine array). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Lines")
    TArray<FDialogueLine> SearchWhisperLines;

    /** 5 chase vocal lines — played once on chase start. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Lines")
    TArray<FDialogueLine> ChaseLines;

    // ---- One-shot sounds ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="WitchAudio|Sounds")
    USoundBase* RevealStingSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="WitchAudio|Sounds")
    USoundBase* SupernaturalBreathLoop = nullptr;

    // ---- Attenuation (assign SA_WitchWhisper in BP_WitchCharacter) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Attenuation")
    USoundAttenuation* WhisperAttenuation = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Attenuation")
    USoundAttenuation* ChaseAttenuation = nullptr;

    // ---- Config ----

    /** Seconds between whispers in Search state. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Config",
        meta=(ClampMin="5.0"))
    float WhisperInterval = 18.f;

    /** Random variation added to WhisperInterval (±seconds). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchAudio|Config")
    float WhisperIntervalJitter = 6.f;

private:
    void StartBreathLoop();
    void StopBreathLoop();

    UPROPERTY()
    UDialogueComponent* Dialogue = nullptr;

    UPROPERTY()
    UAudioComponent* BreathAC = nullptr;

    EWitchAIState CurrentState = EWitchAIState::Patrol;

    bool  bInSearchState  = false;
    float WhisperTimer    = 0.f;
    float NextWhisperTime = 0.f;
};
