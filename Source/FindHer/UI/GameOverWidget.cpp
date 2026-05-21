// GameOverWidget.cpp
#include "UI/GameOverWidget.h"
#include "Clues/ClueSubsystem.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UGameOverWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    if (Btn_TryAgain) Btn_TryAgain->OnClicked.AddDynamic(this, &UGameOverWidget::TryAgain_Clicked);
    if (Btn_MainMenu) Btn_MainMenu->OnClicked.AddDynamic(this, &UGameOverWidget::MainMenu_Clicked);
}

void UGameOverWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (Txt_Header) Txt_Header->SetText(FText::FromString(TEXT("SHE CAUGHT YOU")));

    // Populate clue count from subsystem
    if (UClueSubsystem* CS = UClueSubsystem::Get(this))
    {
        const int32 Found = CS->GetCollectedClueCount();
        const FString ClueStr = FString::Printf(TEXT("%d of 5 clues found"), Found);
        if (Txt_CluesFound) Txt_CluesFound->SetText(FText::FromString(ClueStr));
    }

    OnRevealAnimationStart();
}

void UGameOverWidget::SetSurvivalTime(float Seconds)
{
    if (Txt_SurvivalTime)
    {
        Txt_SurvivalTime->SetText(
            FText::Format(FText::FromString(TEXT("You survived for {0}")),
                FormatTime(Seconds)));
    }
}

FText UGameOverWidget::FormatTime(float Seconds)
{
    const int32 M = FMath::FloorToInt(Seconds / 60.f);
    const int32 S = FMath::FloorToInt(FMath::Fmod(Seconds, 60.f));
    return FText::FromString(FString::Printf(TEXT("%d:%02d"), M, S));
}

void UGameOverWidget::TryAgain_Clicked()
{
    OnTryAgainClicked();
    // Blueprint handles OpenLevel — avoids hardcoded level name
}

void UGameOverWidget::MainMenu_Clicked()
{
    OnMainMenuClicked();
}
