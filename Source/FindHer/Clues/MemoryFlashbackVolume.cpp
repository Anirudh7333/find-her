#include "Clues/MemoryFlashbackVolume.h"
#include "Clues/ClueDataAsset.h"
#include "Clues/ClueSubsystem.h"
#include "Components/BoxComponent.h"
#include "LevelSequence.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

AMemoryFlashbackVolume::AMemoryFlashbackVolume()
{
    PrimaryActorTick.bCanEverTick = false;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    RootComponent = TriggerBox;
    TriggerBox->SetBoxExtent(TriggerExtent);
    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerBox->ShapeColor = FColor::Cyan;  // editor visibility
}

void AMemoryFlashbackVolume::BeginPlay()
{
    Super::BeginPlay();

    TriggerBox->SetBoxExtent(TriggerExtent);
    TriggerBox->OnComponentBeginOverlap.AddDynamic(
        this, &AMemoryFlashbackVolume::OnBoxBeginOverlap);

    // If already collected (prior session), disable the volume
    if (MemoryClueAsset && bOneShot)
    {
        if (UClueSubsystem* CS = UClueSubsystem::Get(this))
        {
            if (CS->HasClue(MemoryClueAsset->ClueID))
            {
                bHasTriggered = true;
                SetActorEnableCollision(false);
            }
        }
    }
}

void AMemoryFlashbackVolume::OnBoxBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (bHasTriggered) return;
    APawn* Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (OtherActor != Player) return;

    if (bOneShot) bHasTriggered = true;
    BeginFlashback(Player);
}

// ---- Flashback flow --------------------------------------------------------

void AMemoryFlashbackVolume::BeginFlashback(APawn* PlayerPawn)
{
    CachedPlayerPawn = PlayerPawn;

    if (bFreezePlayerDuringFlash)
    {
        if (ACharacter* Ch = Cast<ACharacter>(PlayerPawn))
            Ch->GetCharacterMovement()->DisableMovement();
    }

    OnFlashbackStarted();
    FadeToWhite(FadeInDuration);

    // After fade-in: play sequence
    GetWorldTimerManager().SetTimer(FadeInHandle, [this]()
    {
        float SequenceDuration = 3.f;  // fallback

        if (MemoryClueAsset && !MemoryClueAsset->MemorySequence.IsNull())
        {
            ULevelSequence* Seq = MemoryClueAsset->MemorySequence.LoadSynchronous();
            if (Seq)
            {
                ALevelSequenceActor* SeqActor = nullptr;
                FMovieSceneSequencePlaybackSettings PlaySettings;
                PlaySettings.bAutoPlay = true;

                ULevelSequencePlayer* Player = ULevelSequencePlayer::CreateLevelSequencePlayer(
                    GetWorld(), Seq, PlaySettings, SeqActor);

                SpawnedSequenceActor = SeqActor;
                SequenceDuration = Player ? Player->GetDuration().AsSeconds() : 3.f;
            }
        }

        // Schedule fade-out after sequence ends
        GetWorldTimerManager().SetTimer(SequenceEndHandle, [this]()
        {
            FadeFromWhite(FadeOutDuration);
            GetWorldTimerManager().SetTimer(FadeOutHandle, [this]()
            {
                EndFlashback(CachedPlayerPawn);
            }, FadeOutDuration, false);
        }, SequenceDuration, false);

    }, FadeInDuration, false);
}

void AMemoryFlashbackVolume::FadeToWhite(float Duration)
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC)
    {
        // White camera fade for memory aesthetic
        PC->PlayerCameraManager->StartCameraFade(0.f, 1.f, Duration,
            FLinearColor::White, /*bHoldWhenFinished=*/true, /*bFadeAudio=*/false);
    }
}

void AMemoryFlashbackVolume::FadeFromWhite(float Duration)
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC)
    {
        PC->PlayerCameraManager->StartCameraFade(1.f, 0.f, Duration,
            FLinearColor::White, false, false);
    }
}

void AMemoryFlashbackVolume::EndFlashback(APawn* PlayerPawn)
{
    // Restore movement
    if (bFreezePlayerDuringFlash)
    {
        if (ACharacter* Ch = Cast<ACharacter>(PlayerPawn))
            Ch->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    }

    // Clean up sequence actor
    if (SpawnedSequenceActor)
    {
        SpawnedSequenceActor->Destroy();
        SpawnedSequenceActor = nullptr;
    }

    // Register clue
    if (MemoryClueAsset)
    {
        if (UClueSubsystem* CS = UClueSubsystem::Get(this))
            CS->CollectClue(MemoryClueAsset);
    }

    OnFlashbackEnded();

    // Disable the trigger for the rest of the session
    if (bOneShot) SetActorEnableCollision(false);
}
