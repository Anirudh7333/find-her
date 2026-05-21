#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Audio/DialogueComponent.h"
#include "AI/FindHerAITypes.h"
#include "RealGirlAudioComponent.generated.h"

class USoundAttenuation;

/**
 * Real girl spatial audio and dialogue.
 * Attach to ARealGirlCharacter alongside DialogueComponent.
 *
 * Line pools (assign in BP_RealGirlCharacter):
 *   ProximityLines  — player within 5m (whisper, binaural, 5m attenuation)
 *   DangerLines     — witch within 15m of real girl (urgent warning)
 *   CalloutLines    — player within 40m, girl in CallOut state (audible hint)
 *   HidingLines     — player hiding nearby (quiet encouragement)
 *   RecognitionLines — player has 3+ clues, within recognition range
 *   ReunionLines    — final lines on correct accusation
 *
 * Spatial design:
 *   Callout:   SA_RealGirlCallout  — max 40m, binaural, reverb send 20%
 *   Proximity: SA_RealGirlWhisper  — max 5m,  binaural, no reverb
 *
 * Called from RealGirlAIController on state changes and from
 * proximity polling in Tick.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Real Girl Audio Component")
class FINDHER_API URealGirlAudioComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    URealGirlAudioComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Called by RealGirlAIController on state changes. */
    UFUNCTION(BlueprintCallable, Category="RealGirlAudio")
    void OnAIStateChanged(ERealGirlAIState NewState);

    /** Call when player confirms accusation correctly. */
    UFUNCTION(BlueprintCallable, Category="RealGirlAudio")
    void PlayReunionLine();

    // ---- Line pools (assign in BP_RealGirlCharacter) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> ProximityLines;    // 10 lines — player within 5m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> DangerLines;       // 8 lines — witch close to her

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> CalloutLines;      // 7 lines — player within 40m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> HidingLines;       // 7 lines — player hiding nearby

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> RecognitionLines;  // 5 lines — 3+ clues

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Lines")
    TArray<FDialogueLine> ReunionLines;      // 3 lines — ending

    // ---- Attenuation presets ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Attenuation")
    USoundAttenuation* CalloutAttenuation  = nullptr;  // SA_RealGirlCallout (40m)

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Attenuation")
    USoundAttenuation* WhisperAttenuation  = nullptr;  // SA_RealGirlWhisper (5m)

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Config")
    float ProximityTriggerDist = 500.f;   // 5m — switch to proximity lines

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Config")
    float WitchDangerDist = 1500.f;       // 15m — trigger danger lines

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RealGirlAudio|Config")
    float ProximityCheckInterval = 4.f;   // How often to check for player proximity

private:
    void SelectAndPlayForState(ERealGirlAIState State);
    float GetDistanceToPlayer() const;
    float GetNearestWitchToSelf() const;
    bool  PlayerIsHiding() const;

    UPROPERTY()
    UDialogueComponent* Dialogue = nullptr;

    ERealGirlAIState CurrentAIState = ERealGirlAIState::Hide;
    float ProximityCheckTimer = 0.f;
};
