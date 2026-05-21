// EndingManager.cpp
#include "Game/EndingManager.h"
#include "Kismet/GameplayStatics.h"

UEndingManager* UEndingManager::Get(const UObject* WorldContext)
{
    if (!WorldContext) return nullptr;
    const UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContext);
    return GI ? GI->GetSubsystem<UEndingManager>() : nullptr;
}

// ---------------------------------------------------------------------------

void UEndingManager::RecordAccusation(bool bWasCorrect)
{
    ++TotalAccusations;
    if (bWasCorrect) ++CorrectAccusations;
}

void UEndingManager::RecordCaught()
{
    ++TimesCaught;
}

void UEndingManager::RecordClueFound()
{
    ++CluesFound;
}

void UEndingManager::RecordLevelComplete(int32 LevelIndex, float LevelTimeSec)
{
    if (LevelIndex < 0 || LevelIndex >= 5) return;
    LevelRecords[LevelIndex].bComplete = true;
    LevelRecords[LevelIndex].TimeSec   = LevelTimeSec;
    TotalElapsedSec += LevelTimeSec;
}

void UEndingManager::RecordCommandingPhaseExpired()
{
    bCommandingExpired = true;
}

// ---------------------------------------------------------------------------

EGameEnding UEndingManager::CalculateEnding() const
{
    // Immediate dark conditions
    if (bCommandingExpired)                  return EGameEnding::Dark;
    if (TimesCaught >= 6)                    return EGameEnding::Dark;
    if (GetAccuracyRate() < BitterswAccuracyThreshold) return EGameEnding::Dark;

    // Good ending
    if (GetAccuracyRate()        >= GoodAccuracyThreshold &&
        GetClueCompletionRate()  >= GoodClueThreshold     &&
        TimesCaught              <= GoodMaxCaught)
    {
        return EGameEnding::Good;
    }

    // Bittersweet — made it but imperfectly
    if (GetAccuracyRate()       >= BitterswAccuracyThreshold &&
        TimesCaught             <= BitterswMaxCaught)
    {
        return EGameEnding::Bittersweet;
    }

    return EGameEnding::Dark;
}

float UEndingManager::GetAccuracyRate() const
{
    if (TotalAccusations == 0) return 1.f;  // no accusations made = neutral
    return static_cast<float>(CorrectAccusations) / static_cast<float>(TotalAccusations);
}

float UEndingManager::GetClueCompletionRate() const
{
    if (TotalAvailableClues == 0) return 0.f;
    return static_cast<float>(CluesFound) / static_cast<float>(TotalAvailableClues);
}
