#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FindHerAudioManager.generated.h"

class USoundMix;
class USoundClass;

/**
 * Global audio manager — UGameInstanceSubsystem so it persists across map loads.
 *
 * Responsibilities:
 *   - Apply volume from UFindHerSettings on startup and settings change
 *   - Push/pop SoundMix modifiers for pausing, cutscenes
 *   - Expose static Get() for use anywhere
 *
 * Sound class hierarchy (create assets in Content/Audio/SoundClasses/):
 *   SC_Master
 *     SC_Music
 *     SC_SFX
 *       SC_Footsteps
 *       SC_ChaseAudio
 *     SC_Dialogue
 *       SC_RealGirlDialogue
 *       SC_WitchDialogue
 *     SC_Ambient
 *       SC_AmbientCity
 *       SC_AmbientWeather
 *
 * Sound Mix: SM_GameMix (master mix applied at game start)
 */
UCLASS()
class FINDHER_API UFindHerAudioManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    static UFindHerAudioManager* Get(const UObject* WorldContext);

    // ---- Volume control ----

    UFUNCTION(BlueprintCallable, Category="Audio")
    void ApplyVolumeSettings();

    UFUNCTION(BlueprintCallable, Category="Audio")
    void SetMasterVolume(float Volume);

    UFUNCTION(BlueprintCallable, Category="Audio")
    void SetMusicVolume(float Volume);

    UFUNCTION(BlueprintCallable, Category="Audio")
    void SetSFXVolume(float Volume);

    UFUNCTION(BlueprintCallable, Category="Audio")
    void SetDialogueVolume(float Volume);

    // ---- Mix state management ----

    /** Mute everything (during loading screens, cinematics). */
    UFUNCTION(BlueprintCallable, Category="Audio")
    void PushMuteAll();

    /** Restore after mute. */
    UFUNCTION(BlueprintCallable, Category="Audio")
    void PopMuteAll();

    /** Silence music only (e.g., during dialogue-heavy sequences). */
    UFUNCTION(BlueprintCallable, Category="Audio")
    void SetMusicMuted(bool bMuted);

    /** Called when caught — silences everything except sting. */
    UFUNCTION(BlueprintCallable, Category="Audio")
    void OnPlayerCaught();

    // ---- Sound class / mix references (set in BP_FindHerAudioManager) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundMix* MasterMix = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundClass* SC_Master = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundClass* SC_Music = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundClass* SC_SFX = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundClass* SC_Dialogue = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio|Assets")
    USoundClass* SC_Ambient = nullptr;

private:
    UFUNCTION()
    void OnSettingsChanged();

    void SetClassVolume(USoundClass* Class, float Volume, float FadeTime = 0.5f);

    bool bMuteAllPushed = false;
    bool bMusicMuted    = false;
};
