#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Clues/FindHerClueTypes.h"
#include "PhoneWidget.generated.h"

class UWidgetSwitcher;
class UButton;
class UTextBlock;
class UImage;
class UUniformGridPanel;
class UClueEntryWidget;
class UTraitBoardWidget;
class UClueDataAsset;
class UIntuitionModeComponent;

UENUM(BlueprintType)
enum class EPhoneTab : uint8
{
    Clues       UMETA(DisplayName="Clues"),
    Map         UMETA(DisplayName="Map"),
    Memories    UMETA(DisplayName="Memories"),
    Traits      UMETA(DisplayName="Traits"),
};

/**
 * Master phone widget. Press TAB to open/close.
 * Parent: WBP_Phone (Blueprint subclass)
 *
 * Widget hierarchy (set up in Blueprint UMG editor):
 *
 *  Root (Canvas)
 *  └── PhoneFrame (Image — phone chassis texture)
 *      ├── TabBar (Horizontal Box)
 *      │   ├── BtnClues   (Button)
 *      │   ├── BtnMap     (Button)
 *      │   ├── BtnMemories (Button)
 *      │   └── BtnTraits  (Button)
 *      ├── ContentSwitcher (WidgetSwitcher) — index matches EPhoneTab
 *      │   ├── [0] WBP_CluesTab
 *      │   ├── [1] WBP_MapTab
 *      │   ├── [2] WBP_MemoriesTab
 *      │   └── [3] WBP_TraitsTab
 *      ├── NewClueNotification (overlay, hidden by default)
 *      └── IntuitionCooldownArc (Image, shows remaining cooldown)
 */
UCLASS(Abstract)
class FINDHER_API UPhoneWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct() override;
    virtual FReply NativeOnKeyDown(const FGeometry& InGeometry,
        const FKeyEvent& InKeyEvent) override;

    // ---- Open / close ----

    UFUNCTION(BlueprintCallable, Category="Phone")
    void OpenPhone();

    UFUNCTION(BlueprintCallable, Category="Phone")
    void ClosePhone();

    UFUNCTION(BlueprintCallable, Category="Phone")
    void TogglePhone();

    UFUNCTION(BlueprintPure, Category="Phone")
    bool IsPhoneOpen() const { return bPhoneOpen; }

    // ---- Tab navigation ----

    UFUNCTION(BlueprintCallable, Category="Phone")
    void SwitchToTab(EPhoneTab Tab);

    UFUNCTION(BlueprintPure, Category="Phone")
    EPhoneTab GetActiveTab() const { return ActiveTab; }

    // ---- New clue notification (pulsing badge) ----

    UFUNCTION(BlueprintCallable, Category="Phone")
    void ShowNewClueNotification(UClueDataAsset* NewClue);

    // ---- Wire to IntuitionModeComponent for cooldown display ----

    UFUNCTION(BlueprintCallable, Category="Phone")
    void BindToIntuitionComponent(UIntuitionModeComponent* Component);

    // ---- Blueprint events for animations ----

    UFUNCTION(BlueprintImplementableEvent, Category="Phone")
    void OnPhoneOpened();    // play slide-in animation

    UFUNCTION(BlueprintImplementableEvent, Category="Phone")
    void OnPhoneClosed();    // play slide-out animation

    UFUNCTION(BlueprintImplementableEvent, Category="Phone")
    void OnTabChanged(EPhoneTab NewTab);

    UFUNCTION(BlueprintImplementableEvent, Category="Phone")
    void OnNewClueReceived(UClueDataAsset* ClueAsset);

    UFUNCTION(BlueprintImplementableEvent, Category="Phone")
    void OnIntuitionCooldownUpdated(float RemainingSeconds, float TotalSeconds);

    // ---- Bound widgets (set in Blueprint UMG editor) ----

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UWidgetSwitcher* ContentSwitcher;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* BtnClues;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* BtnMap;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* BtnMemories;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
    UButton* BtnTraits;

    UPROPERTY(BlueprintReadWrite, meta=(BindWidgetOptional))
    UImage* NewClueNotificationBadge;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Phone|Config")
    FKey OpenCloseKey = EKeys::Tab;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Phone|Config")
    EPhoneTab DefaultTab = EPhoneTab::Clues;

protected:
    UFUNCTION()
    void OnClueCollected(UClueDataAsset* ClueAsset, ERevealedTrait Trait);

    UFUNCTION()
    void OnCooldownTick(float RemainingSeconds);

    UFUNCTION()
    void OnBtnCluesClicked();
    UFUNCTION()
    void OnBtnMapClicked();
    UFUNCTION()
    void OnBtnMemoriesClicked();
    UFUNCTION()
    void OnBtnTraitsClicked();

private:
    bool     bPhoneOpen = false;
    EPhoneTab ActiveTab = EPhoneTab::Clues;

    UPROPERTY()
    UIntuitionModeComponent* BoundIntuition;

    void SubscribeToSubsystem();
    void UpdateTabHighlight(EPhoneTab Tab);
    void RefreshCluesTab();
};
