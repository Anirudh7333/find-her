#include "Clues/ClueSubsystem.h"
#include "Clues/ClueSaveGame.h"
#include "Clues/ClueDataAsset.h"
#include "AI/RealGirlAIController.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

// ---- Static accessor -------------------------------------------------------

UClueSubsystem* UClueSubsystem::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    UWorld* World = GEngine->GetWorldFromContextObject(WorldContext,
        EGetWorldErrorMode::LogAndReturnNull);
    if (!World) return nullptr;
    UGameInstance* GI = World->GetGameInstance();
    return GI ? GI->GetSubsystem<UClueSubsystem>() : nullptr;
}

// ---- Collection ------------------------------------------------------------

void UClueSubsystem::CollectClue(UClueDataAsset* ClueAsset)
{
    if (!ClueAsset) return;
    if (CollectedClueIDSet.Contains(ClueAsset->ClueID)) return;  // already collected

    // Record
    FCollectedClueRecord Record;
    Record.ClueID              = ClueAsset->ClueID;
    Record.RevealedTrait       = ClueAsset->RevealedTrait;
    Record.CollectionTimeSeconds = GetGameInstance()
        ? GetGameInstance()->GetWorld()->GetTimeSeconds() : 0.f;

    CollectedClues.Add(Record);
    CollectedClueIDSet.Add(ClueAsset->ClueID);

    // Reveal trait
    if (ClueAsset->RevealedTrait != ERevealedTrait::None)
    {
        if (!RevealedTraitSet.Contains(ClueAsset->RevealedTrait))
        {
            RevealedTraitSet.Add(ClueAsset->RevealedTrait);
            OnTraitRevealed.Broadcast(ClueAsset->RevealedTrait);
        }
    }

    OnClueCollected.Broadcast(ClueAsset, ClueAsset->RevealedTrait);

    // Notify real girl AI about clue threshold
    NotifyRealGirlAI(HasEnoughCluesForRecognition());

    // All clues found
    if (CollectedClues.Num() >= TotalCluesToFind)
        OnAllCluesCollected.Broadcast(CollectedClues.Num());

    SaveClueState();
}

bool UClueSubsystem::HasClue(FName ClueID) const
{
    return CollectedClueIDSet.Contains(ClueID);
}

bool UClueSubsystem::HasTrait(ERevealedTrait Trait) const
{
    return RevealedTraitSet.Contains(Trait);
}

TArray<ERevealedTrait> UClueSubsystem::GetRevealedTraits() const
{
    return RevealedTraitSet.Array();
}

// ---- RealGirl notification -------------------------------------------------

void UClueSubsystem::NotifyRealGirlAI(bool bEnoughClues) const
{
    UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
    if (!World) return;

    // Find all actors with an ARealGirlAIController
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(World, AActor::StaticClass(), AllActors);
    for (AActor* A : AllActors)
    {
        if (ARealGirlAIController* RGAIC = Cast<ARealGirlAIController>(
            A->GetInstigatorController()))
        {
            RGAIC->NotifyPlayerHasClues(bEnoughClues);
        }
        // Also check if the actor IS the real girl pawn
        if (APawn* P = Cast<APawn>(A))
        {
            if (ARealGirlAIController* RGAIC = Cast<ARealGirlAIController>(
                P->GetController()))
            {
                RGAIC->NotifyPlayerHasClues(bEnoughClues);
            }
        }
    }
}

// ---- Save / Load -----------------------------------------------------------

static const FString ClueSaveSlot = TEXT("FindHer_Clues");

void UClueSubsystem::SaveClueState()
{
    UClueSaveGame* Save = Cast<UClueSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UClueSaveGame::StaticClass()));
    if (!Save) return;
    Save->SavedClues = CollectedClues;
    UGameplayStatics::SaveGameToSlot(Save, ClueSaveSlot, 0);
}

void UClueSubsystem::LoadClueState()
{
    UClueSaveGame* Save = Cast<UClueSaveGame>(
        UGameplayStatics::LoadGameFromSlot(ClueSaveSlot, 0));
    if (!Save) return;

    CollectedClues.Empty();
    CollectedClueIDSet.Empty();
    RevealedTraitSet.Empty();

    for (const FCollectedClueRecord& R : Save->SavedClues)
    {
        CollectedClues.Add(R);
        CollectedClueIDSet.Add(R.ClueID);
        if (R.RevealedTrait != ERevealedTrait::None)
            RevealedTraitSet.Add(R.RevealedTrait);
    }
}

void UClueSubsystem::ResetAllClues()
{
    CollectedClues.Empty();
    CollectedClueIDSet.Empty();
    RevealedTraitSet.Empty();
    UGameplayStatics::DeleteGameInSlot(ClueSaveSlot, 0);
}
