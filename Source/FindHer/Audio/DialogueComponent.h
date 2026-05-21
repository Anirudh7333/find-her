#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DialogueComponent.generated.h"

class UAudioComponent;
class USoundAttenuation;
class AFindHerHUD;

USTRUCT(BlueprintType)
struct FDialogueLine
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    USoundBase* Sound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText SubtitleText;

    /** Duration override. 0 = use sound asset duration. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DurationOverride = 0.f;

    /** Subtitle color: White=narration, Amber=real girl, Red=witch. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor SubtitleColor = FLinearColor::White;

    /** ElevenLabs voice ID used (for re-generation reference). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString VoiceID;
};

/**
 * Generic voiced-dialogue player with subtitle integration.
 * Attach to any character that speaks (RealGirl, Witches).
 *
 * - Respects UFindHerSettings::bSubtitlesEnabled
 * - Enforces MinLineCooldown between plays (prevents overlap)
 * - Shuffles through pools without repeating until exhausted
 * - Sends subtitle text to AFindHerHUD::ShowSubtitle()
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Dialogue Component")
class FINDHER_API UDialogueComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UDialogueComponent();

    virtual void BeginPlay() override;

    /** Play a specific line. Returns false if cooldown prevents it. */
    UFUNCTION(BlueprintCallable, Category="Dialogue")
    bool PlayLine(const FDialogueLine& Line);

    /** Pick and play a random line from the given pool. */
    UFUNCTION(BlueprintCallable, Category="Dialogue")
    bool PlayRandomFrom(const TArray<FDialogueLine>& Pool);

    /** Stop current line immediately. */
    UFUNCTION(BlueprintCallable, Category="Dialogue")
    void StopCurrentLine();

    UFUNCTION(BlueprintPure, Category="Dialogue")
    bool IsSpeaking() const { return bIsSpeaking; }

    // ---- Attenuation ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue|Audio")
    USoundAttenuation* DefaultAttenuation = nullptr;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue|Config",
        meta=(ClampMin="0.0"))
    float MinLineCooldown = 12.f;

    /** Volume multiplier for all lines (e.g., 0.3 for whispers). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue|Config",
        meta=(ClampMin="0.0", ClampMax="2.0"))
    float VolumeMultiplier = 1.f;

    // ---- Blueprint event ----
    UFUNCTION(BlueprintNativeEvent, Category="Dialogue")
    void OnLineStarted(const FDialogueLine& Line);
    virtual void OnLineStarted_Implementation(const FDialogueLine&) {}

    UFUNCTION(BlueprintNativeEvent, Category="Dialogue")
    void OnLineEnded();
    virtual void OnLineEnded_Implementation() {}

private:
    void ShowSubtitle(const FDialogueLine& Line);
    float GetLineDuration(const FDialogueLine& Line) const;
    void HandleLineEnded();

    UPROPERTY()
    UAudioComponent* VoiceAC = nullptr;

    bool  bIsSpeaking     = false;
    float CooldownTimer   = 0.f;
    float LineTimer       = 0.f;
    float CurrentDuration = 0.f;

    // Shuffle tracking per pool pointer (simple: track last played idx)
    TArray<int32> ShuffledIndices;
    int32         ShufflePos = 0;

    FTimerHandle LineEndTimer;
};
