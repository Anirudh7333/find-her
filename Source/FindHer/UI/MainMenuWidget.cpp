// MainMenuWidget.cpp
#include "UI/MainMenuWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UMainMenuWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    BindButtonEvents();
}

void UMainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // Gray out Continue if no save exists
    if (Btn_Continue)
    {
        const bool bHasSave = SaveExists();
        Btn_Continue->SetIsEnabled(bHasSave);

        if (!bHasSave && Txt_Version)
        {
            SetButtonTextColor(Btn_Continue, ColorDisabled);
        }
    }

    if (Txt_Version)
    {
        Txt_Version->SetText(FText::FromString(TEXT("v0.1.0")));
    }

    if (Txt_Title)
    {
        Txt_Title->SetText(FText::FromString(TEXT("FIND HER")));
    }

    if (Txt_Tagline)
    {
        Txt_Tagline->SetText(FText::FromString(TEXT("A woman is lost. Find her before they do.")));
    }

    // Play entrance animation
    if (Anim_FadeIn) PlayAnimation(Anim_FadeIn);
}

// ---------------------------------------------------------------------------

void UMainMenuWidget::BindButtonEvents()
{
    auto Bind = [](UButton* Btn, auto* Obj, auto Clicked, auto Hovered, auto Unhovered)
    {
        if (!Btn) return;
        Btn->OnClicked.AddDynamic(Obj, Clicked);
        Btn->OnHovered.AddDynamic(Obj, Hovered);
        Btn->OnUnhovered.AddDynamic(Obj, Unhovered);
    };

    Bind(Btn_NewGame,  this, &UMainMenuWidget::OnNewGame_Clicked,
         &UMainMenuWidget::OnNewGame_Hovered, &UMainMenuWidget::OnNewGame_Unhovered);
    Bind(Btn_Continue, this, &UMainMenuWidget::OnContinue_Clicked,
         &UMainMenuWidget::OnContinue_Hovered, &UMainMenuWidget::OnContinue_Unhovered);
    Bind(Btn_Settings, this, &UMainMenuWidget::OnSettings_Clicked,
         &UMainMenuWidget::OnSettings_Hovered, &UMainMenuWidget::OnSettings_Unhovered);
    Bind(Btn_Quit,     this, &UMainMenuWidget::OnQuit_Clicked,
         &UMainMenuWidget::OnQuit_Hovered, &UMainMenuWidget::OnQuit_Unhovered);
}

void UMainMenuWidget::SetButtonTextColor(UButton* Btn, const FLinearColor& Color) const
{
    if (!Btn) return;
    // Buttons contain a TextBlock child — use style override
    FButtonStyle Style = Btn->GetStyle();
    Style.Normal.TintColor   = FSlateColor(Color);
    Style.Hovered.TintColor  = FSlateColor(Color);
    Style.Pressed.TintColor  = FSlateColor(Color);
    Btn->SetStyle(Style);
}

bool UMainMenuWidget::SaveExists() const
{
    return UGameplayStatics::DoesSaveGameExist(TEXT("FindHer_Clues"), 0);
}

// ---------------------------------------------------------------------------
// Clicks
// ---------------------------------------------------------------------------

void UMainMenuWidget::OnNewGame_Clicked()
{
    OnNewGameClicked();
}

void UMainMenuWidget::OnContinue_Clicked()
{
    OnContinueClicked();
}

void UMainMenuWidget::OnSettings_Clicked()
{
    OnSettingsClicked();
}

void UMainMenuWidget::OnQuit_Clicked()
{
    OnQuitClicked();
    if (Anim_FadeOut) PlayAnimation(Anim_FadeOut);

    FTimerHandle QuitTimer;
    GetWorld()->GetTimerManager().SetTimer(QuitTimer, [this]()
    {
        UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(),
            EQuitPreference::Quit, false);
    }, 0.35f, false);
}

// ---------------------------------------------------------------------------
// Hover — amber highlight
// ---------------------------------------------------------------------------

void UMainMenuWidget::OnNewGame_Hovered()    { SetButtonTextColor(Btn_NewGame,  ColorHover);   }
void UMainMenuWidget::OnContinue_Hovered()   { SetButtonTextColor(Btn_Continue, ColorHover);   }
void UMainMenuWidget::OnSettings_Hovered()   { SetButtonTextColor(Btn_Settings, ColorHover);   }
void UMainMenuWidget::OnQuit_Hovered()       { SetButtonTextColor(Btn_Quit,     ColorHover);   }

void UMainMenuWidget::OnNewGame_Unhovered()  { SetButtonTextColor(Btn_NewGame,  ColorDefault); }
void UMainMenuWidget::OnContinue_Unhovered() { SetButtonTextColor(Btn_Continue, ColorDefault); }
void UMainMenuWidget::OnSettings_Unhovered() { SetButtonTextColor(Btn_Settings, ColorDefault); }
void UMainMenuWidget::OnQuit_Unhovered()     { SetButtonTextColor(Btn_Quit,     ColorDefault); }
