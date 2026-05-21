#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LevelSequence.h"
#include "LevelSequencePlayer.h"
#include "CinematicManager.generated.h"

class ALevelSequenceActor;
class AWomanCharacter;
class AFindHerHUD;
class UCinematicPostProcess;

UENUM(BlueprintType)
enum class ECinematicType : uint8
{
    Opening,       // 90s opening — happy memory → supernatural → wakes alone
    Flashback,     // 15-20s clue-triggered first-person memory
    WrongGirl,     // ~8s — reach witch → face cracks → black smoke
    Reunion,       // ~12s — she recognizes him, runs, embraces, camera pulls back
};

/**
 * Central controller for all narrative cutscenes.
 * UGameInstanceSubsystem — persist across level loads, access via UCinematicManager::Get().
 *
 * Sequences are assigned in BP_CinematicManager (Blueprint subclass of this class,
 * or directly on GameInstance Blueprint if preferred).
 *
 * Workflow for dynamic cutscenes (WrongGirl, Reunion):
 *   1. Set binding tag "WitchActor" or "RealGirlActor" in Sequencer on the possessed binding.
 *   2. Call PlayWrongGirlReveal(Witch) / PlayReunion(RealGirl) from game code.
 *   3. CinematicManager binds the runtime actor before playing.
 *
 * Post-process grades are delegated to UCinematicPostProcess on the player.
 */
UCLASS()
class FINDHER_API UCinematicManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    static UCinematicManager* Get(const UObject* WorldContext);

    // ---- Playback ----

    /** Play 90-second opening cinematic. Call from GameMode::BeginPlay or title screen. */
    UFUNCTION(BlueprintCallable, Category="Cinematics")
    void PlayOpeningCinematic();

    /** Play clue-triggered flashback (index 0-4). */
    UFUNCTION(BlueprintCallable, Category="Cinematics")
    void PlayFlashback(int32 Index);

    /** Play wrong-girl-reveal cutscene. Binds Witch to the sequence's "WitchActor" tag. */
    UFUNCTION(BlueprintCallable, Category="Cinematics")
    void PlayWrongGirlReveal(AWomanCharacter* Witch);

    /** Play reunion cutscene. Binds RealGirl to "RealGirlActor" tag. */
    UFUNCTION(BlueprintCallable, Category="Cinematics")
    void PlayReunion(AWomanCharacter* RealGirl);

    /** Skip the current cinematic (fade to black → EndCinematic). */
    UFUNCTION(BlueprintCallable, Category="Cinematics")
    void SkipCurrentCinematic();

    UFUNCTION(BlueprintPure, Category="Cinematics")
    bool IsPlayingCinematic() const { return ActivePlayer != nullptr; }

    // ---- Sequence assets (assign in Blueprint) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Sequences")
    ULevelSequence* OpeningSequence = nullptr;          // SEQ_Opening

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Sequences")
    ULevelSequence* WrongGirlSequence = nullptr;        // SEQ_WrongGirlReveal

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Sequences")
    ULevelSequence* ReunionSequence = nullptr;          // SEQ_Reunion

    /** 5 flashback sequences, index-matched to clues 0-4. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Sequences")
    TArray<ULevelSequence*> FlashbackSequences;

    // ---- Delegates ----

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCinematicEvent, ECinematicType, Type);

    UPROPERTY(BlueprintAssignable, Category="Cinematics")
    FCinematicEvent OnCinematicStarted;

    UPROPERTY(BlueprintAssignable, Category="Cinematics")
    FCinematicEvent OnCinematicEnded;

    // ---- Config ----

    /** Seconds to fade to black at the end of each cinematic before returning to gameplay. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Config")
    float EndFadeDuration = 0.6f;

    /** Seconds to fade from black at the start of each cinematic. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Config")
    float StartFadeDuration = 0.8f;

    /** Letterbox bar height as fraction of screen height (0.12 = 2.39:1 at 16:9). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cinematics|Config")
    float LetterboxBarFraction = 0.12f;

private:
    void InternalPlay(ULevelSequence* Sequence, ECinematicType Type,
                      AWomanCharacter* DynamicActor = nullptr, FName BindingTag = NAME_None);

    void BeginCinematic(ECinematicType Type);
    void EndCinematic();

    UFUNCTION() void OnSequenceFinished();

    void BindDynamicActor(AWomanCharacter* Actor, FName Tag);

    AFindHerHUD*           GetHUD() const;
    UCinematicPostProcess* GetPostProcess() const;

    UPROPERTY() ALevelSequenceActor* ActiveSequenceActor = nullptr;
    UPROPERTY() ULevelSequencePlayer* ActivePlayer       = nullptr;

    ECinematicType CurrentType = ECinematicType::Opening;
    FTimerHandle   EndFadeTimer;
};
