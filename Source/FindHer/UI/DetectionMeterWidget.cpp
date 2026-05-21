#include "UI/DetectionMeterWidget.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UDetectionMeterWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    // Start hidden
    SetVisibility(ESlateVisibility::Hidden);
}

void UDetectionMeterWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (DisplayLevel >= NoticeThreshold)
        TickPulse(InDeltaTime);
}

void UDetectionMeterWidget::BindToDetectionComponent(UDetectionComponent* Component)
{
    if (BoundComponent)
    {
        BoundComponent->OnDetectionLevelChanged.RemoveDynamic(
            this, &UDetectionMeterWidget::OnDetectionChanged);
        BoundComponent->OnFullyDetected.RemoveDynamic(
            this, &UDetectionMeterWidget::OnFullyDetected);
    }

    BoundComponent = Component;
    if (BoundComponent)
    {
        BoundComponent->OnDetectionLevelChanged.AddDynamic(
            this, &UDetectionMeterWidget::OnDetectionChanged);
        BoundComponent->OnFullyDetected.AddDynamic(
            this, &UDetectionMeterWidget::OnFullyDetected);
    }
}

void UDetectionMeterWidget::OnDetectionChanged(float NewLevel)
{
    DisplayLevel = NewLevel;
    UpdateBarDisplay(NewLevel);
    OnDetectionLevelUpdated(NewLevel);  // Blueprint event

    // Show/hide widget based on threshold
    if (NewLevel >= NoticeThreshold)
        SetVisibility(ESlateVisibility::Visible);
    else if (NewLevel < NoticeThreshold * 0.7f)
        SetVisibility(ESlateVisibility::Hidden);
}

void UDetectionMeterWidget::OnFullyDetected()
{
    if (bCaughtFired) return;
    bCaughtFired = true;
    OnCaught();  // Blueprint event — show full red, camera effect, etc.
}

void UDetectionMeterWidget::UpdateBarDisplay(float Level)
{
    if (!DetectionBar) return;

    DetectionBar->SetPercent(Level);
    DetectionBar->SetFillColorAndOpacity(GetMeterColor());

    if (EyeIcon)
        EyeIcon->SetOpacity(FMath::Clamp((Level - NoticeThreshold) / 0.3f, 0.f, 1.f));

    if (StateLabel)
    {
        FText Label;
        if      (Level < NoticeThreshold) Label = FText::FromString(TEXT(""));
        else if (Level < DangerThreshold) Label = FText::FromString(TEXT("NOTICED"));
        else if (Level < 1.f)             Label = FText::FromString(TEXT("DANGER"));
        else                              Label = FText::FromString(TEXT("CAUGHT"));
        StateLabel->SetText(Label);
    }
}

FLinearColor UDetectionMeterWidget::GetMeterColor() const
{
    if      (DisplayLevel >= 1.f)             return ColorCaught;
    else if (DisplayLevel >= DangerThreshold) return ColorDanger;
    else if (DisplayLevel >= NoticeThreshold) return ColorNoticed;
    return ColorHidden;
}

void UDetectionMeterWidget::TickPulse(float DeltaTime)
{
    if (!DetectionBar || DisplayLevel < DangerThreshold) return;

    // Pulse rate proportional to danger
    PulseTimer += DeltaTime * (2.f + DisplayLevel * 3.f);
    const float PulseAlpha = FMath::Sin(PulseTimer * PI) * 0.5f + 0.5f;
    const FLinearColor PulseColor = FMath::Lerp(ColorDanger,
        FLinearColor::White, PulseAlpha * 0.25f);
    DetectionBar->SetFillColorAndOpacity(PulseColor);
}
