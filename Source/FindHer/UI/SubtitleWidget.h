#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SubtitleWidget.generated.h"

class UTextBlock;
class UBorder;

USTRUCT(BlueprintType)
struct FSubtitleEntry
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FText    Text;

    UPROPERTY(BlueprintReadWrite)
    float    Duration = 3.f;

    UPROPERTY(BlueprintReadWrite)
    FLinearColor Color = FLinearColor::White;
};

/**
 * Subtitle display — bottom-center of screen.
 *
 * Shows queued subtitle entries one at a time:
 *   Fade in 0.3s → hold → fade out 0.3s → next entry
 *
 * Color coding:
 *   White = narration / ambient
 *   Amber = real girl speaking
 *   Red   = witch speaking
 *
 * Respects UFindHerSettings::bSubtitlesEnabled.
 * Font size driven by UFindHerSettings::SubtitleFontSize.
 *
 * Blueprint subclass: WBP_Subtitle
 */
UCLASS(Abstract)
class FINDHER_API USubtitleWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    /** Queue a subtitle. Called by FindHerHUD, ClueCollectible, RealGirlCallOut. */
    UFUNCTION(BlueprintCallable, Category="Subtitles")
    void ShowSubtitle(const FText& Text, float Duration,
        FLinearColor Color = FLinearColor::White);

    /** Clear all queued subtitles immediately. */
    UFUNCTION(BlueprintCallable, Category="Subtitles")
    void ClearAll();

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UTextBlock* SubtitleText;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UBorder* SubtitleBackground;

    // ---- Blueprint event for animation ----
    UFUNCTION(BlueprintImplementableEvent, Category="Subtitles")
    void OnSubtitleFadeIn(float Duration);

    UFUNCTION(BlueprintImplementableEvent, Category="Subtitles")
    void OnSubtitleFadeOut();

private:
    void ShowNext();
    void UpdateFontSize();

    TQueue<FSubtitleEntry> Queue;

    bool  bDisplaying   = false;
    float DisplayTimer  = 0.f;
    float DisplayTotal  = 0.f;
    float FadeInTime    = 0.3f;
    float FadeOutTime   = 0.3f;
    float CurrentOpacity = 0.f;

    static constexpr float FadeDuration = 0.3f;
};
