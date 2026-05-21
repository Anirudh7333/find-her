// HUDWidget.cpp
#include "UI/HUDWidget.h"
#include "UI/DetectionMeterWidget.h"
#include "StaminaComponent.h"
#include "Intuition/IntuitionModeComponent.h"
#include "Clues/ClueDataAsset.h"
#include "AI/DetectionComponent.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Overlay.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Pawn.h"

void UHUDWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
}

void UHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // Create dynamic material for intuition arc so we can drive CooldownPercent
    if (IntuitionArcImage && IntuitionArcImage->GetBrush().GetResourceObject())
    {
        UMaterialInterface* Mat = Cast<UMaterialInterface>(
            IntuitionArcImage->GetBrush().GetResourceObject());
        if (Mat)
        {
            IntuitionArcMID = UMaterialInstanceDynamic::Create(Mat, this);
            IntuitionArcImage->SetBrushFromMaterial(IntuitionArcMID);
        }
    }

    // Hide stamina by default
    if (StaminaPanel) StaminaPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void UHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    TickStaminaDisplay(InDeltaTime);
    TickIntuitionDisplay(InDeltaTime);
}

// ---------------------------------------------------------------------------

void UHUDWidget::BindToPlayer(APawn* PlayerPawn)
{
    if (!PlayerPawn) return;

    StaminaComp   = PlayerPawn->FindComponentByClass<UStaminaComponent>();
    IntuitionComp = PlayerPawn->FindComponentByClass<UIntuitionModeComponent>();

    // Wire detection meter
    if (DetectionMeter)
    {
        if (UDetectionComponent* DC = PlayerPawn->FindComponentByClass<UDetectionComponent>())
        {
            DetectionMeter->BindToDetectionComponent(DC);
        }
    }
}

// ---------------------------------------------------------------------------
// Tick helpers
// ---------------------------------------------------------------------------

void UHUDWidget::TickStaminaDisplay(float DeltaTime)
{
    if (!StaminaComp) return;

    const float Pct = StaminaComp->GetStaminaPercent();
    const bool  bShouldShow = StaminaComp->ShouldShowBar();

    if (StaminaPanel)
    {
        StaminaPanel->SetVisibility(bShouldShow
            ? ESlateVisibility::SelfHitTestInvisible
            : ESlateVisibility::Collapsed);
    }

    if (StaminaBar)
    {
        StaminaBar->SetPercent(Pct);
        StaminaBar->SetFillColorAndOpacity(
            FMath::Lerp(ColorStamina_Low, ColorStamina_High, Pct));
    }

    if (!FMath::IsNearlyEqual(Pct, PrevStaminaPct, 0.01f))
    {
        OnStaminaChanged(Pct, bShouldShow);
        PrevStaminaPct = Pct;
    }
}

void UHUDWidget::TickIntuitionDisplay(float DeltaTime)
{
    if (!IntuitionComp) return;

    const bool  bReady        = IntuitionComp->CanActivate();
    const float CooldownPct   = 1.f - IntuitionComp->GetCooldownPercent();
    const bool  bIsActive     = IntuitionComp->IsActive();

    // Drive arc material
    if (IntuitionArcMID)
    {
        IntuitionArcMID->SetScalarParameterValue(IntuitionArcParamName, CooldownPct);
    }

    // Tint arc image amber when ready, grey when cooling
    if (IntuitionArcImage)
    {
        IntuitionArcImage->SetColorAndOpacity(bReady
            ? FLinearColor(0.91f, 0.58f, 0.23f, 1.f)   // amber
            : FLinearColor(0.35f, 0.33f, 0.35f, 0.8f)); // grey
    }

    // Fire blueprint events on transitions
    if (bReady && !bIntuitionWasReady)
    {
        OnIntuitionReady();
    }
    bIntuitionWasReady = bReady;

    if (!bReady && CooldownPct < 1.f)
    {
        OnIntuitionCooldownTick(CooldownPct);
    }
}

// ---------------------------------------------------------------------------
// Clue notification
// ---------------------------------------------------------------------------

void UHUDWidget::TriggerClueNotification(UClueDataAsset* Clue)
{
    if (!Clue) return;
    OnClueNotification(Clue, ClueTypeToLabel(Clue->ClueType), ClueTypeToColor(Clue->ClueType));
}

FLinearColor UHUDWidget::ClueTypeToColor(EClueType Type)
{
    switch (Type)
    {
    case EClueType::Photo:      return FLinearColor(0.19f, 0.50f, 1.00f, 1.f); // #3080FF
    case EClueType::AudioLog:   return FLinearColor(0.25f, 0.85f, 0.44f, 1.f); // #40D970
    case EClueType::Object:     return FLinearColor(1.00f, 0.72f, 0.13f, 1.f); // #FFB820
    case EClueType::MemoryFlash:return FLinearColor(0.80f, 0.27f, 1.00f, 1.f); // #CC44FF
    default:                    return FLinearColor::White;
    }
}

FText UHUDWidget::ClueTypeToLabel(EClueType Type)
{
    switch (Type)
    {
    case EClueType::Photo:       return FText::FromString(TEXT("PHOTO"));
    case EClueType::AudioLog:    return FText::FromString(TEXT("AUDIO"));
    case EClueType::Object:      return FText::FromString(TEXT("OBJECT"));
    case EClueType::MemoryFlash: return FText::FromString(TEXT("MEMORY"));
    default:                     return FText::FromString(TEXT("CLUE"));
    }
}
