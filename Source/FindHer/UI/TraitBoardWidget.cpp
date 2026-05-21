#include "UI/TraitBoardWidget.h"
#include "Clues/ClueSubsystem.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"

void UTraitBoardWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SubscribeToSubsystem();
    RefreshBoard();
}

TArray<UTraitBoardWidget::FTraitDisplayData> UTraitBoardWidget::GetAllTraitDisplayData()
{
    return {
        { ERevealedTrait::SilverPendant,
          TEXT("Silver Pendant"),
          TEXT("She always wears a small silver pendant. Look at her chest."),
          TEXT("Something she always carries close to her heart...") },

        { ERevealedTrait::VoiceNoEcho,
          TEXT("Voice Without Echo"),
          TEXT("Her voice is clean — no double. The witches speak in echoes."),
          TEXT("Listen very carefully when they speak to you...") },

        { ERevealedTrait::JasminePerfume,
          TEXT("Jasmine Perfume"),
          TEXT("She wears jasmine. Intuition Mode reveals a faint golden mist near her."),
          TEXT("A scent you remember from before all this began...") },

        { ERevealedTrait::MoleLeftCheek,
          TEXT("Mole, Left Cheek"),
          TEXT("A small mole, 3mm, on her left cheek. Get within 2m to see it."),
          TEXT("A mark that cannot be imitated...") },

        { ERevealedTrait::WarmerSkinTone,
          TEXT("Warmer Skin Tone"),
          TEXT("Her skin is golden-warm. The witches are cooler, almost grey."),
          TEXT("Something about the way light falls on her face is different...") },
    };
}

void UTraitBoardWidget::RefreshBoard()
{
    UClueSubsystem* CS = UClueSubsystem::Get(this);
    if (!TraitsList) return;

    TraitsList->ClearChildren();

    const TArray<FTraitDisplayData> AllTraits = GetAllTraitDisplayData();
    int32 UnlockedCount = 0;

    for (const FTraitDisplayData& TD : AllTraits)
    {
        const bool bUnlocked = CS && CS->HasTrait(TD.Trait);
        if (bUnlocked) ++UnlockedCount;

        if (TraitRowWidgetClass)
        {
            UUserWidget* Row = CreateWidget<UUserWidget>(this, TraitRowWidgetClass);
            if (Row)
            {
                // Pass data via Blueprint interface or named function
                // Blueprint row widget reads these properties via interface
                UFunction* Fn = Row->FindFunction(TEXT("SetTraitRow"));
                if (Fn)
                {
                    struct { ERevealedTrait T; bool bLocked; FString Title; FString Desc; }
                    Params { TD.Trait, !bUnlocked,
                             TD.Title,
                             bUnlocked ? TD.UnlockedDescription : TD.LockedHint };
                    Row->ProcessEvent(Fn, &Params);
                }
                TraitsList->AddChild(Row);
            }
        }
    }

    if (ProgressLabel)
    {
        ProgressLabel->SetText(FText::FromString(
            FString::Printf(TEXT("%d / %d traits identified"),
                UnlockedCount, AllTraits.Num())));
    }
}

void UTraitBoardWidget::OnTraitRevealedCallback(ERevealedTrait Trait)
{
    RefreshBoard();
    OnTraitUnlocked(Trait);
}

void UTraitBoardWidget::SubscribeToSubsystem()
{
    if (UClueSubsystem* CS = UClueSubsystem::Get(this))
        CS->OnTraitRevealed.AddDynamic(this, &UTraitBoardWidget::OnTraitRevealedCallback);
}
