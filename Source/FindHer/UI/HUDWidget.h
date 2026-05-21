#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Clues/FindHerClueTypes.h"
#include "HUDWidget.generated.h"

class UProgressBar;
class UImage;
class UTextBlock;
class UOverlay;
class UDetectionMeterWidget;
class UClueDataAsset;
class UIntuitionModeComponent;
class UStaminaComponent;

/**
 * Master in-game HUD overlay.
 *
 * Layout (always-minimal: nothing visible at full health / no detection):
 *
 *   TOP-LEFT:  nothing by default
 *   TOP-RIGHT: Intuition cooldown arc (48×48px) + "Q" label
 *   BOTTOM-LEFT: Stamina bar (visible only when < 70%)
 *   BOTTOM-RIGHT: Detection eye + meter (WBP_DetectionMeter sub-widget)
 *   CENTER-TOP: New clue notification toast (slides in from right)
 *   CENTER-BOTTOM: Subtitle area (reserved space)
 *
 * Blueprint subclass: WBP_HUD
 */
UCLASS(Abstract)
class FINDHER_API UHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct()     override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    /** Wire to player's components after character spawns. */
    UFUNCTION(BlueprintCallable, Category="HUD")
    void BindToPlayer(APawn* PlayerPawn);

    /** Called by AFindHerHUD when a clue is collected. */
    UFUNCTION(BlueprintCallable, Category="HUD")
    void TriggerClueNotification(UClueDataAsset* Clue);

    // ---- Blueprint event hooks ----

    UFUNCTION(BlueprintImplementableEvent, Category="HUD")
    void OnStaminaChanged(float NewPercent, bool bShouldShow);

    UFUNCTION(BlueprintImplementableEvent, Category="HUD")
    void OnIntuitionReady();

    UFUNCTION(BlueprintImplementableEvent, Category="HUD")
    void OnIntuitionActivated(float Duration);

    UFUNCTION(BlueprintImplementableEvent, Category="HUD")
    void OnIntuitionCooldownTick(float PercentRemaining);

    UFUNCTION(BlueprintImplementableEvent, Category="HUD")
    void OnClueNotification(UClueDataAsset* Clue, const FText& TypeLabel, FLinearColor TypeColor);

    // ---- Bound widgets ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UProgressBar* StaminaBar;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UOverlay* StaminaPanel;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UImage* IntuitionArcImage;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UTextBlock* IntuitionKeyLabel;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UDetectionMeterWidget* DetectionMeter;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UOverlay* NotificationPanel;

    // ---- Style ----

    /** Color for type badges in clue notifications. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="HUD|Style")
    FLinearColor ColorAmber   = FLinearColor(0.910f, 0.580f, 0.227f, 1.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="HUD|Style")
    FLinearColor ColorStamina_High = FLinearColor(0.910f, 0.580f, 0.227f, 1.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="HUD|Style")
    FLinearColor ColorStamina_Low  = FLinearColor(0.9f, 0.1f, 0.05f, 1.f);

    // ---- Intuition arc material param ----
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="HUD|Intuition")
    FName IntuitionArcParamName = FName("CooldownPercent");

private:
    void TickStaminaDisplay(float DeltaTime);
    void TickIntuitionDisplay(float DeltaTime);

    static FLinearColor ClueTypeToColor(EClueType Type);
    static FText ClueTypeToLabel(EClueType Type);

    UPROPERTY() UStaminaComponent*      StaminaComp    = nullptr;
    UPROPERTY() UIntuitionModeComponent* IntuitionComp = nullptr;

    float PrevStaminaPct        = 1.f;
    bool  bIntuitionWasReady    = false;

    // Dynamic material for intuition arc
    UPROPERTY() UMaterialInstanceDynamic* IntuitionArcMID = nullptr;
};
