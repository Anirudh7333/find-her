#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Clues/FindHerClueTypes.h"
#include "ClueSaveGame.generated.h"

UCLASS()
class UClueSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() TArray<FCollectedClueRecord> SavedClues;
};
