// AccusationWidget.cpp
#include "UI/AccusationWidget.h"
#include "UI/FindHerHUD.h"
#include "Women/RealGirlCharacter.h"
#include "Clues/ClueSubsystem.h"
#include "Clues/FindHerClueTypes.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UAccusationWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    if (Btn_Confirm) Btn_Confirm->OnClicked.AddDynamic(this, &UAccusationWidget::Confirm_Clicked);
    if (Btn_Cancel)  Btn_Cancel->OnClicked.AddDynamic(this, &UAccusationWidget::Cancel_Clicked);
}

void UAccusationWidget::SetAccusedCharacter(AWomanCharacter* Character)
{
    AccusedCharacter = Character;

    if (Txt_CharacterLabel)
    {
        Txt_CharacterLabel->SetText(FText::FromString(
            Character ? Character->GetName() : TEXT("Unknown")));
    }

    if (Txt_Header)
    {
        Txt_Header->SetText(FText::FromString(TEXT("ACCUSE?")));
    }

    if (Txt_Warning)
    {
        Txt_Warning->SetText(FText::FromString(
            TEXT("This is your only accusation. Choose carefully.")));
    }

    PopulateTraitList();
}

void UAccusationWidget::PopulateTraitList()
{
    if (!AccusedCharacter) return;

    UClueSubsystem* CS = UClueSubsystem::Get(this);
    if (!CS) return;

    // Each clue reveals a trait. Check if the accused character matches it.
    // For simplicity, only RealGirlCharacter has all traits; witches have none.
    const bool bIsRealGirl = AccusedCharacter->IsA<ARealGirlCharacter>();

    // 5 trait rows — one per clue
    struct FTraitRow { FText Name; ERevealedTrait Trait; };
    static const TArray<FTraitRow> TraitRows =
    {
        { FText::FromString(TEXT("Silver crescent pendant")), ERevealedTrait::SilverPendant },
        { FText::FromString(TEXT("No voice echo")),           ERevealedTrait::VoiceNoEcho    },
        { FText::FromString(TEXT("Jasmine scent")),           ERevealedTrait::JasminePerfume },
        { FText::FromString(TEXT("Mole on left cheek")),      ERevealedTrait::MoleLeftCheek  },
        { FText::FromString(TEXT("Warmer skin tone")),        ERevealedTrait::WarmerSkinTone },
    };

    for (const FTraitRow& Row : TraitRows)
    {
        const bool bCollected = CS->HasTrait(Row.Trait);
        // Trait "matches" the accused only if the accused is the real girl
        const bool bMatches   = bCollected && bIsRealGirl;
        OnAddTraitRow(Row.Name, bCollected, bMatches);
    }

    OnAccused(AccusedCharacter, bIsRealGirl);
}

bool UAccusationWidget::IsCorrectAccusation() const
{
    return AccusedCharacter && AccusedCharacter->IsA<ARealGirlCharacter>();
}

void UAccusationWidget::Confirm_Clicked()
{
    const bool bCorrect = IsCorrectAccusation();
    OnAccusationResult.Broadcast(bCorrect);

    if (AFindHerHUD* HUD = Cast<AFindHerHUD>(GetOwningPlayer()->GetHUD()))
    {
        HUD->HideAccusation();
        if (!bCorrect)
        {
            // Wrong accusation — trigger game over
            HUD->ShowGameOver(GetWorld()->GetTimeSeconds());
        }
        // Correct: Blueprint plays win cinematic via OnAccusationResult delegate
    }
}

void UAccusationWidget::Cancel_Clicked()
{
    AccusedCharacter = nullptr;
    if (AFindHerHUD* HUD = Cast<AFindHerHUD>(GetOwningPlayer()->GetHUD()))
    {
        HUD->HideAccusation();
    }
    OnAccusationCancelled();
}
