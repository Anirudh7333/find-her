// FindHerAudioManager.cpp
#include "Audio/FindHerAudioManager.h"
#include "Settings/FindHerSettings.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundClass.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"

void UFindHerAudioManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    // Listen for settings changes
    if (UFindHerSettings* S = UFindHerSettings::Get(this))
    {
        S->OnSettingsChanged.AddDynamic(this, &UFindHerAudioManager::OnSettingsChanged);
    }
}

void UFindHerAudioManager::Deinitialize()
{
    UFindHerSettings* S = UFindHerSettings::Get(this);
    if (IsValid(S))
    {
        S->OnSettingsChanged.RemoveDynamic(this, &UFindHerAudioManager::OnSettingsChanged);
    }
    Super::Deinitialize();
}

UFindHerAudioManager* UFindHerAudioManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    const UWorld* World = WorldContext->GetWorld();
    if (!World) return nullptr;
    const UGameInstance* GI = World->GetGameInstance();
    if (!GI) return nullptr;
    return GI->GetSubsystem<UFindHerAudioManager>();
}

// ---------------------------------------------------------------------------
// Volume control
// ---------------------------------------------------------------------------

void UFindHerAudioManager::ApplyVolumeSettings()
{
    const UFindHerSettings* S = UFindHerSettings::Get(this);
    if (!S) return;

    SetMasterVolume(S->MasterVolume);
    SetMusicVolume(S->MusicVolume);
    SetSFXVolume(S->SFXVolume);
}

void UFindHerAudioManager::SetMasterVolume(float Volume)
{
    SetClassVolume(SC_Master, Volume);
}

void UFindHerAudioManager::SetMusicVolume(float Volume)
{
    SetClassVolume(SC_Music, bMusicMuted ? 0.f : Volume);
}

void UFindHerAudioManager::SetSFXVolume(float Volume)
{
    SetClassVolume(SC_SFX, Volume);
}

void UFindHerAudioManager::SetDialogueVolume(float Volume)
{
    SetClassVolume(SC_Dialogue, Volume);
}

void UFindHerAudioManager::SetClassVolume(USoundClass* Class, float Volume, float FadeTime)
{
    if (!MasterMix || !Class) return;
    UGameplayStatics::SetSoundMixClassOverride(this, MasterMix, Class,
        Volume, 1.f, FadeTime, true);
}

// ---------------------------------------------------------------------------
// Mix states
// ---------------------------------------------------------------------------

void UFindHerAudioManager::PushMuteAll()
{
    if (bMuteAllPushed) return;
    bMuteAllPushed = true;
    SetClassVolume(SC_Master, 0.f, 0.3f);
}

void UFindHerAudioManager::PopMuteAll()
{
    if (!bMuteAllPushed) return;
    bMuteAllPushed = false;
    ApplyVolumeSettings();
}

void UFindHerAudioManager::SetMusicMuted(bool bMuted)
{
    bMusicMuted = bMuted;
    const UFindHerSettings* S = UFindHerSettings::Get(this);
    SetClassVolume(SC_Music, bMuted ? 0.f : (S ? S->MusicVolume : 0.8f), 1.f);
}

void UFindHerAudioManager::OnPlayerCaught()
{
    // Fade everything except SFX (the caught sting plays as SFX)
    SetClassVolume(SC_Music,    0.f, 0.2f);
    SetClassVolume(SC_Ambient,  0.f, 0.3f);
    SetClassVolume(SC_Dialogue, 0.f, 0.1f);
}

void UFindHerAudioManager::OnSettingsChanged()
{
    ApplyVolumeSettings();
}
