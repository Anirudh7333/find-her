#include "UI/PhoneWidget.h"
#include "Clues/ClueSubsystem.h"
#include "Clues/ClueDataAsset.h"
#include "Intuition/IntuitionModeComponent.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Framework/Application/SlateApplication.h"

void UPhoneWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    SetVisibility(ESlateVisibility::Hidden);

    // Wire tab buttons
    if (BtnClues)    BtnClues->OnClicked.AddDynamic(this, &UPhoneWidget::OnBtnCluesClicked);
    if (BtnMap)      BtnMap->OnClicked.AddDynamic(this, &UPhoneWidget::OnBtnMapClicked);
    if (BtnMemories) BtnMemories->OnClicked.AddDynamic(this, &UPhoneWidget::OnBtnMemoriesClicked);
    if (BtnTraits)   BtnTraits->OnClicked.AddDynamic(this, &UPhoneWidget::OnBtnTraitsClicked);
}

void UPhoneWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SubscribeToSubsystem();
    SwitchToTab(DefaultTab);
}

FReply UPhoneWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == OpenCloseKey)
    {
        TogglePhone();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

// ---- Open / close ----------------------------------------------------------

void UPhoneWidget::OpenPhone()
{
    if (bPhoneOpen) return;
    bPhoneOpen = true;

    SetVisibility(ESlateVisibility::Visible);
    RefreshCluesTab();

    // Switch input mode so both UI and game receive events
    APlayerController* PC = GetOwningPlayer();
    if (PC)
    {
        FInputModeGameAndUI Mode;
        Mode.SetWidgetToFocus(TakeWidget());
        Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(Mode);
        PC->bShowMouseCursor = true;
    }

    OnPhoneOpened();
}

void UPhoneWidget::ClosePhone()
{
    if (!bPhoneOpen) return;
    bPhoneOpen = false;

    SetVisibility(ESlateVisibility::Hidden);

    APlayerController* PC = GetOwningPlayer();
    if (PC)
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }

    OnPhoneClosed();
}

void UPhoneWidget::TogglePhone()
{
    bPhoneOpen ? ClosePhone() : OpenPhone();
}

// ---- Tab navigation --------------------------------------------------------

void UPhoneWidget::SwitchToTab(EPhoneTab Tab)
{
    ActiveTab = Tab;
    if (ContentSwitcher)
        ContentSwitcher->SetActiveWidgetIndex(static_cast<int32>(Tab));
    UpdateTabHighlight(Tab);
    OnTabChanged(Tab);
}

void UPhoneWidget::UpdateTabHighlight(EPhoneTab Tab)
{
    // Tint active tab button — Blueprint can override for animation
    const FLinearColor Active(1.f, 1.f, 1.f, 1.f);
    const FLinearColor Inactive(0.5f, 0.5f, 0.5f, 1.f);
    auto Tint = [&](UButton* Btn, EPhoneTab BtnTab) {
        if (Btn) Btn->SetColorAndOpacity(Tab == BtnTab ? Active : Inactive);
    };
    Tint(BtnClues,    EPhoneTab::Clues);
    Tint(BtnMap,      EPhoneTab::Map);
    Tint(BtnMemories, EPhoneTab::Memories);
    Tint(BtnTraits,   EPhoneTab::Traits);
}

// ---- Clue subscription -----------------------------------------------------

void UPhoneWidget::SubscribeToSubsystem()
{
    if (UClueSubsystem* CS = UClueSubsystem::Get(this))
    {
        CS->OnClueCollected.AddDynamic(this, &UPhoneWidget::OnClueCollected);
    }
}

void UPhoneWidget::OnClueCollected(UClueDataAsset* ClueAsset, ERevealedTrait Trait)
{
    ShowNewClueNotification(ClueAsset);
    OnNewClueReceived(ClueAsset);
    RefreshCluesTab();
}

void UPhoneWidget::ShowNewClueNotification(UClueDataAsset* NewClue)
{
    if (NewClueNotificationBadge)
    {
        NewClueNotificationBadge->SetVisibility(ESlateVisibility::Visible);
        // Blueprint animation hides it after 5s — call BP event for that
    }
}

// ---- Intuition cooldown display -------------------------------------------

void UPhoneWidget::BindToIntuitionComponent(UIntuitionModeComponent* Component)
{
    BoundIntuition = Component;
    if (BoundIntuition)
        BoundIntuition->OnCooldownTick.AddDynamic(this, &UPhoneWidget::OnCooldownTick);
}

void UPhoneWidget::OnCooldownTick(float RemainingSeconds)
{
    OnIntuitionCooldownUpdated(RemainingSeconds, BoundIntuition
        ? BoundIntuition->CooldownDuration : 30.f);
}

// ---- Tab button handlers ---------------------------------------------------

void UPhoneWidget::OnBtnCluesClicked()    { SwitchToTab(EPhoneTab::Clues); }
void UPhoneWidget::OnBtnMapClicked()      { SwitchToTab(EPhoneTab::Map); }
void UPhoneWidget::OnBtnMemoriesClicked() { SwitchToTab(EPhoneTab::Memories); }
void UPhoneWidget::OnBtnTraitsClicked()   { SwitchToTab(EPhoneTab::Traits); }

void UPhoneWidget::RefreshCluesTab()
{
    // Tab content widgets rebuild themselves in NativeConstruct/NativeTick
    // or Blueprint can call ClueSubsystem::GetAllCollectedClues() directly.
    // No C++ action needed here — the tab widget listens to the subsystem.
}
