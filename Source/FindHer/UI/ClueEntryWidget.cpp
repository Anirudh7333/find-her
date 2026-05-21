#include "UI/ClueEntryWidget.h"
#include "Clues/ClueDataAsset.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Styling/SlateColor.h"

void UClueEntryWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    if (ExpandButton)
        ExpandButton->OnClicked.AddDynamic(this, &UClueEntryWidget::OnExpandClicked);
}

void UClueEntryWidget::PopulateFromClue(UClueDataAsset* ClueAsset, bool bIsNew)
{
    BoundClue = ClueAsset;
    if (!ClueAsset) return;

    if (Thumbnail && ClueAsset->JournalImage)
    {
        Thumbnail->SetBrushFromTexture(ClueAsset->JournalImage, /*bMatchSize=*/false);
    }

    if (ClueTitle)
        ClueTitle->SetText(ClueAsset->ClueTitle);

    if (ClueDescription)
        ClueDescription->SetText(ClueAsset->ClueDescription);

    if (ClueTypeBadge)
    {
        ClueTypeBadge->SetText(TypeToLabel(ClueAsset->ClueType));
        ClueTypeBadge->SetColorAndOpacity(TypeToColor(ClueAsset->ClueType));
    }

    if (TraitBadge)
    {
        if (ClueAsset->RevealedTrait != ERevealedTrait::None)
        {
            TraitBadge->SetText(ClueAsset->TraitRevealText);
            TraitBadge->SetVisibility(ESlateVisibility::Visible);
        }
        else
        {
            TraitBadge->SetVisibility(ESlateVisibility::Collapsed);
        }
    }

    if (NewIndicatorDot)
        NewIndicatorDot->SetVisibility(bIsNew
            ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

    OnPopulated(ClueAsset, bIsNew);
}

void UClueEntryWidget::OnExpandClicked()
{
    OnClueExpanded();  // Blueprint handles media playback
}

FLinearColor UClueEntryWidget::TypeToColor(EClueType Type) const
{
    switch (Type)
    {
        case EClueType::Photo:       return PhotoColor;
        case EClueType::AudioLog:    return AudioColor;
        case EClueType::Object:      return ObjectColor;
        case EClueType::MemoryFlash: return MemoryColor;
        default:                     return FLinearColor::White;
    }
}

FText UClueEntryWidget::TypeToLabel(EClueType Type) const
{
    switch (Type)
    {
        case EClueType::Photo:       return FText::FromString(TEXT("PHOTO"));
        case EClueType::AudioLog:    return FText::FromString(TEXT("AUDIO"));
        case EClueType::Object:      return FText::FromString(TEXT("OBJECT"));
        case EClueType::MemoryFlash: return FText::FromString(TEXT("MEMORY"));
        default:                     return FText::GetEmpty();
    }
}
