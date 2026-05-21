#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AI/DetectionComponent.h"
#include "DetectionMeterWidget.generated.h"

class UProgressBar;
class UImage;
class UTextBlock;

/**
 * HUD widget: shows how much the player is being detected.
 * Bind to the player's UDetectionComponent::OnDetectionLevelChanged delegate.
 *
 * Visual states:
 *   0.00–0.30: Hidden     — bar invisible (or faint pulse)
 *   0.30–0.60: Noticed    — bar fades in, amber color, eye icon appears
 *   0.60–0.99: Danger     — bar red, pulsing, "!" symbol animates
 *   1.00:      Caught     — full red bar, held for 0.5s before game over screen
 *
 * Blueprint subclass (WBP_DetectionMeter) adds the visual elements and
 * overrides OnAnimateDetection() for the pulse/shake effects.
 */
UCLASS(Abstract)
class FINDHER_API UDetectionMeterWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    // ---- Called when bound to a DetectionComponent ----
    UFUNCTION(BlueprintCallable, Category="DetectionMeter")
    void BindToDetectionComponent(UDetectionComponent* Component);

    // ---- Override in Blueprint for visual feedback ----
    UFUNCTION(BlueprintImplementableEvent, Category="DetectionMeter")
    void OnDetectionLevelUpdated(float NewLevel);

    UFUNCTION(BlueprintImplementableEvent, Category="DetectionMeter")
    void OnCaught();

    // ---- C++-accessible display state ----
    UFUNCTION(BlueprintPure, Category="DetectionMeter")
    float GetCurrentDisplayLevel() const { return DisplayLevel; }

    UFUNCTION(BlueprintPure, Category="DetectionMeter")
    FLinearColor GetMeterColor() const;

    // ---- Bound UI elements (set in Blueprint widget) ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UProgressBar* DetectionBar;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UImage* EyeIcon;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* StateLabel;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config")
    FLinearColor ColorHidden  = FLinearColor(0.2f,  0.2f,  0.2f,  0.f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config")
    FLinearColor ColorNoticed = FLinearColor(1.f,   0.65f, 0.f,   1.f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config")
    FLinearColor ColorDanger  = FLinearColor(0.9f,  0.1f,  0.05f, 1.f);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config")
    FLinearColor ColorCaught  = FLinearColor(1.f,   0.f,   0.f,   1.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float NoticeThreshold = 0.30f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DetectionMeter|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float DangerThreshold = 0.60f;

protected:
    UFUNCTION()
    void OnDetectionChanged(float NewLevel);

    UFUNCTION()
    void OnFullyDetected();

private:
    UPROPERTY()
    UDetectionComponent* BoundComponent;

    float DisplayLevel       = 0.f;
    float PulseTimer         = 0.f;
    bool  bCaughtFired       = false;

    void UpdateBarDisplay(float Level);
    void TickPulse(float DeltaTime);
};
