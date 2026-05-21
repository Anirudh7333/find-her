// CinematicManager.cpp
#include "Cinematics/CinematicManager.h"
#include "Cinematics/CinematicPostProcess.h"
#include "UI/FindHerHUD.h"
#include "Women/WomanCharacter.h"
#include "LevelSequenceActor.h"
#include "MovieScene.h"
#include "MovieSceneBinding.h"
#include "MovieScenePossessable.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

UCinematicManager* UCinematicManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    const UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContext);
    return GI ? GI->GetSubsystem<UCinematicManager>() : nullptr;
}

// ---------------------------------------------------------------------------

void UCinematicManager::PlayOpeningCinematic()
{
    if (!OpeningSequence) { UE_LOG(LogTemp, Warning, TEXT("CinematicManager: OpeningSequence not assigned")); return; }
    InternalPlay(OpeningSequence, ECinematicType::Opening);
}

void UCinematicManager::PlayFlashback(int32 Index)
{
    if (!FlashbackSequences.IsValidIndex(Index) || !FlashbackSequences[Index])
    {
        UE_LOG(LogTemp, Warning, TEXT("CinematicManager: FlashbackSequences[%d] not assigned"), Index);
        return;
    }
    InternalPlay(FlashbackSequences[Index], ECinematicType::Flashback);
}

void UCinematicManager::PlayWrongGirlReveal(AWomanCharacter* Witch)
{
    if (!WrongGirlSequence) { UE_LOG(LogTemp, Warning, TEXT("CinematicManager: WrongGirlSequence not assigned")); return; }
    InternalPlay(WrongGirlSequence, ECinematicType::WrongGirl, Witch, FName("WitchActor"));
}

void UCinematicManager::PlayReunion(AWomanCharacter* RealGirl)
{
    if (!ReunionSequence) { UE_LOG(LogTemp, Warning, TEXT("CinematicManager: ReunionSequence not assigned")); return; }
    InternalPlay(ReunionSequence, ECinematicType::Reunion, RealGirl, FName("RealGirlActor"));
}

void UCinematicManager::SkipCurrentCinematic()
{
    if (!ActivePlayer) return;

    // Fade to black immediately then hard-end
    if (AFindHerHUD* HUD = GetHUD())
        HUD->FadeToBlack(EndFadeDuration);

    GetWorld()->GetTimerManager().SetTimer(EndFadeTimer,
        this, &UCinematicManager::EndCinematic, EndFadeDuration, false);
}

// ---------------------------------------------------------------------------

void UCinematicManager::InternalPlay(ULevelSequence* Sequence, ECinematicType Type,
                                      AWomanCharacter* DynamicActor, FName BindingTag)
{
    if (IsPlayingCinematic()) return;  // Don't interrupt active cinematic

    CurrentType = Type;
    BeginCinematic(Type);

    FMovieSceneSequencePlaybackSettings Settings;
    Settings.bAutoPlay   = false;
    Settings.bPauseAtEnd = true;

    ActiveSequenceActor = nullptr;
    ActivePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
        GetWorld(), Sequence, Settings, ActiveSequenceActor);

    if (!ActivePlayer)
    {
        EndCinematic();
        return;
    }

    if (DynamicActor && BindingTag != NAME_None)
        BindDynamicActor(DynamicActor, BindingTag);

    ActivePlayer->OnFinished.AddDynamic(this, &UCinematicManager::OnSequenceFinished);

    // Fade in from black then start playing
    if (AFindHerHUD* HUD = GetHUD())
        HUD->FadeFromBlack(StartFadeDuration);

    ActivePlayer->Play();

    OnCinematicStarted.Broadcast(Type);
}

void UCinematicManager::BeginCinematic(ECinematicType Type)
{
    // Letterbox
    if (AFindHerHUD* HUD = GetHUD())
    {
        HUD->ShowLetterbox(true, 0.4f);
        HUD->FadeToBlack(0.01f);  // start dark, fade in after sequence actor ready
    }

    // Disable game input
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->SetInputMode(FInputModeUIOnly());
        PC->SetShowMouseCursor(false);
    }

    // Apply post-process grade
    if (UCinematicPostProcess* PP = GetPostProcess())
    {
        switch (Type)
        {
        case ECinematicType::Opening:   PP->SetGrade(ECinematicGrade::Nostalgic, 1.0f); break;
        case ECinematicType::Flashback: PP->SetGrade(ECinematicGrade::Dream,     0.5f); break;
        case ECinematicType::WrongGirl: PP->SetGrade(ECinematicGrade::Horror,    0.3f); break;
        case ECinematicType::Reunion:   PP->SetGrade(ECinematicGrade::Reunion,   1.2f); break;
        }
    }
}

void UCinematicManager::EndCinematic()
{
    if (ActivePlayer)
    {
        ActivePlayer->Stop();
        ActivePlayer->OnFinished.RemoveDynamic(this, &UCinematicManager::OnSequenceFinished);
        ActivePlayer = nullptr;
    }

    if (ActiveSequenceActor)
    {
        ActiveSequenceActor->Destroy();
        ActiveSequenceActor = nullptr;
    }

    // Hide letterbox
    if (AFindHerHUD* HUD = GetHUD())
        HUD->ShowLetterbox(false, 0.6f);

    // Restore game input
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }

    // Reset post-process
    if (UCinematicPostProcess* PP = GetPostProcess())
        PP->SetGrade(ECinematicGrade::None, 1.0f);

    OnCinematicEnded.Broadcast(CurrentType);
}

void UCinematicManager::OnSequenceFinished()
{
    // Fade out, then end
    if (AFindHerHUD* HUD = GetHUD())
        HUD->FadeToBlack(EndFadeDuration);

    GetWorld()->GetTimerManager().SetTimer(EndFadeTimer,
        this, &UCinematicManager::EndCinematic, EndFadeDuration + 0.1f, false);
}

// ---------------------------------------------------------------------------

void UCinematicManager::BindDynamicActor(AWomanCharacter* Actor, FName Tag)
{
    if (!ActivePlayer || !Actor) return;

    // Iterate over the sequence's bindings to find one with the matching tag.
    // Binding tags are set in the Sequencer editor on each possessed object binding
    // (select binding → Details → "Tags" → add the tag name).
    UMovieScene* MS = Cast<ULevelSequence>(ActivePlayer->GetSequence())->GetMovieScene();
    if (!MS) return;

    for (int32 i = 0; i < MS->GetPossessableCount(); ++i)
    {
        FMovieScenePossessable& P = MS->GetPossessable(i);
        if (P.GetName() == Tag.ToString())
        {
            // Runtime actor binding override: done via Blueprint AddBindingByTag on
            // the ALevelSequenceActor — SetBinding was removed in UE5.
            UE_LOG(LogTemp, Log, TEXT("CinematicManager: Found possessable '%s' — override via BP AddBindingByTag"), *Tag.ToString());
            return;
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("CinematicManager: BindingTag '%s' not found in sequence"), *Tag.ToString());
}

// ---------------------------------------------------------------------------

AFindHerHUD* UCinematicManager::GetHUD() const
{
    if (const APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
        return Cast<AFindHerHUD>(PC->GetHUD());
    return nullptr;
}

UCinematicPostProcess* UCinematicManager::GetPostProcess() const
{
    if (!GetWorld()) return nullptr;
    if (const APlayerController* PC = GetWorld()->GetFirstPlayerController())
        if (PC->GetPawn())
            return PC->GetPawn()->FindComponentByClass<UCinematicPostProcess>();
    return nullptr;
}
