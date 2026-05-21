// DialogueComponent.cpp
#include "Audio/DialogueComponent.h"
#include "UI/FindHerHUD.h"
#include "UI/SubtitleWidget.h"
#include "Settings/FindHerSettings.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Sound/SoundAttenuation.h"
#include "TimerManager.h"

UDialogueComponent::UDialogueComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UDialogueComponent::BeginPlay()
{
    Super::BeginPlay();

    // Pre-create the audio component so it can be attached and use spatial attenuation
    VoiceAC = NewObject<UAudioComponent>(GetOwner());
    VoiceAC->SetupAttachment(GetOwner()->GetRootComponent());
    VoiceAC->RegisterComponent();
    VoiceAC->SetAutoActivate(false);

    if (DefaultAttenuation)
    {
        VoiceAC->AttenuationSettings = DefaultAttenuation;
        VoiceAC->bOverrideAttenuation = true;
    }
}

// ---------------------------------------------------------------------------

bool UDialogueComponent::PlayLine(const FDialogueLine& Line)
{
    if (!Line.Sound) return false;
    if (bIsSpeaking)  return false;
    if (CooldownTimer > 0.f) return false;

    bIsSpeaking     = true;
    CooldownTimer   = MinLineCooldown;
    CurrentDuration = GetLineDuration(Line);

    VoiceAC->SetSound(Line.Sound);
    VoiceAC->SetVolumeMultiplier(VolumeMultiplier);
    VoiceAC->Play();

    ShowSubtitle(Line);
    OnLineStarted(Line);

    // Schedule end callback
    GetWorld()->GetTimerManager().SetTimer(LineEndTimer,
        this, &UDialogueComponent::HandleLineEnded,
        CurrentDuration, false);

    // Drain cooldown via world tick (simpler than PrimaryComponentTick)
    FTimerHandle CooldownHandle;
    GetWorld()->GetTimerManager().SetTimer(CooldownHandle, [this]()
    {
        if (CooldownTimer > 0.f) CooldownTimer = 0.f;
    }, MinLineCooldown, false);

    return true;
}

bool UDialogueComponent::PlayRandomFrom(const TArray<FDialogueLine>& Pool)
{
    if (Pool.IsEmpty()) return false;
    if (bIsSpeaking || CooldownTimer > 0.f) return false;

    // Rebuild shuffle if exhausted
    if (ShufflePos >= ShuffledIndices.Num() || ShuffledIndices.Num() != Pool.Num())
    {
        ShuffledIndices.SetNum(Pool.Num());
        for (int32 i = 0; i < Pool.Num(); ++i) ShuffledIndices[i] = i;

        // Fisher-Yates shuffle
        for (int32 i = Pool.Num() - 1; i > 0; --i)
        {
            int32 j = FMath::RandRange(0, i);
            ShuffledIndices.Swap(i, j);
        }
        ShufflePos = 0;
    }

    const int32 Idx = ShuffledIndices[ShufflePos++];
    return PlayLine(Pool[Idx]);
}

void UDialogueComponent::StopCurrentLine()
{
    if (VoiceAC) VoiceAC->Stop();
    GetWorld()->GetTimerManager().ClearTimer(LineEndTimer);
    HandleLineEnded();
}

void UDialogueComponent::HandleLineEnded()
{
    bIsSpeaking = false;
    OnLineEnded();
}

// ---------------------------------------------------------------------------

void UDialogueComponent::ShowSubtitle(const FDialogueLine& Line)
{
    if (Line.SubtitleText.IsEmpty()) return;

    const UFindHerSettings* S = UFindHerSettings::Get(this);
    if (S && !S->bSubtitlesEnabled) return;

    // Find HUD subtitle widget
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (AFindHerHUD* HUD = Cast<AFindHerHUD>(PC->GetHUD()))
        {
            HUD->ShowSubtitle(Line.SubtitleText, CurrentDuration, Line.SubtitleColor);
        }
    }
}

float UDialogueComponent::GetLineDuration(const FDialogueLine& Line) const
{
    if (Line.DurationOverride > 0.f) return Line.DurationOverride;
    if (Line.Sound) return Line.Sound->GetDuration();
    return 3.f;
}
