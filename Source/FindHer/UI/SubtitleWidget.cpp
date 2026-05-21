// SubtitleWidget.cpp
#include "UI/SubtitleWidget.h"
#include "Settings/FindHerSettings.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"

void USubtitleWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!bDisplaying)
    {
        ShowNext();
        return;
    }

    DisplayTimer += InDeltaTime;

    // Fade in
    if (DisplayTimer <= FadeDuration)
    {
        CurrentOpacity = DisplayTimer / FadeDuration;
    }
    // Hold
    else if (DisplayTimer <= DisplayTotal - FadeDuration)
    {
        CurrentOpacity = 1.f;
    }
    // Fade out
    else
    {
        CurrentOpacity = FMath::Clamp(
            (DisplayTotal - DisplayTimer) / FadeDuration, 0.f, 1.f);
    }

    if (SubtitleText) SubtitleText->SetOpacity(CurrentOpacity);
    if (SubtitleBackground)
    {
        FLinearColor BgColor = SubtitleBackground->GetBrushColor();
        BgColor.A = CurrentOpacity * 0.65f;
        SubtitleBackground->SetBrushColor(BgColor);
    }

    if (DisplayTimer >= DisplayTotal)
    {
        bDisplaying = false;
        DisplayTimer = 0.f;
        OnSubtitleFadeOut();
    }
}

// ---------------------------------------------------------------------------

void USubtitleWidget::ShowSubtitle(const FText& Text, float Duration, FLinearColor Color)
{
    // Check accessibility setting
    const UFindHerSettings* S = UFindHerSettings::Get(this);
    if (S && !S->bSubtitlesEnabled) return;

    FSubtitleEntry Entry;
    Entry.Text     = Text;
    Entry.Duration = Duration + FadeDuration * 2.f; // include fade time
    Entry.Color    = Color;
    Queue.Enqueue(Entry);
}

void USubtitleWidget::ClearAll()
{
    Queue.Empty();
    bDisplaying  = false;
    DisplayTimer = 0.f;
    if (SubtitleText) SubtitleText->SetOpacity(0.f);
}

void USubtitleWidget::ShowNext()
{
    FSubtitleEntry Entry;
    if (!Queue.Dequeue(Entry)) return;

    bDisplaying  = true;
    DisplayTimer = 0.f;
    DisplayTotal = Entry.Duration;
    CurrentOpacity = 0.f;

    if (SubtitleText)
    {
        SubtitleText->SetText(Entry.Text);
        SubtitleText->SetColorAndOpacity(FSlateColor(Entry.Color));
        UpdateFontSize();
    }

    OnSubtitleFadeIn(Entry.Duration);
}

void USubtitleWidget::UpdateFontSize()
{
    if (!SubtitleText) return;
    const UFindHerSettings* S = UFindHerSettings::Get(this);
    if (!S) return;

    FSlateFontInfo Font = SubtitleText->GetFont();
    Font.Size = FMath::RoundToInt(S->SubtitleFontSize);
    SubtitleText->SetFont(Font);
}
