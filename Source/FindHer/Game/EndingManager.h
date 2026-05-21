#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "EndingManager.generated.h"

UENUM(BlueprintType)
enum class EGameEnding : uint8
{
    Good,           // Saved her. Escaped together. All memories intact.
    Bittersweet,    // Saved her, but she's changed. She remembers less than she should.
    Dark,           // Too late. She became one of them. Or the player never found her.
};

/**
 * Tracks player performance across all 5 levels and determines the ending.
 * UGameInstanceSubsystem — persists across level loads.
 * Access via UEndingManager::Get(WorldContext).
 *
 * Ending criteria:
 *
 *   GOOD:
 *     - AccuracyRate ≥ 0.80 (≥80% of accusations were correct)
 *     - ClueCompletionRate ≥ 0.80 (≥80% of all available clues found)
 *     - WitchQueenPhase < Commanding when real girl found
 *     - TimeCaught ≤ 2 (caught by witches ≤ 2 times total)
 *
 *   BITTERSWEET:
 *     - AccuracyRate 0.50 – 0.79
 *     - OR ClueCompletionRate 0.50 – 0.79
 *     - OR TimeCaught 3-5
 *     - Real girl found before CommandingPhase expires
 *
 *   DARK:
 *     - AccuracyRate < 0.50
 *     - OR CommandingPhase expired
 *     - OR real girl NOT found (player chose wrong girl in Level 5)
 *     - OR TimeCaught ≥ 6
 *
 * Called from:
 *   - AccusationWidget::OnAccusationResult → RecordAccusation()
 *   - HidingComponent::OnWitchSearchEnded → RecordCaught() if actually caught
 *   - ClueSubsystem::OnClueCollected → RecordClueFound()
 *   - Level transitions → RecordLevelComplete(LevelIndex)
 */
UCLASS()
class FINDHER_API UEndingManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    static UEndingManager* Get(const UObject* WorldContext);

    // ---- Record events ----

    UFUNCTION(BlueprintCallable, Category="Endings")
    void RecordAccusation(bool bWasCorrect);

    UFUNCTION(BlueprintCallable, Category="Endings")
    void RecordCaught();

    UFUNCTION(BlueprintCallable, Category="Endings")
    void RecordClueFound();

    UFUNCTION(BlueprintCallable, Category="Endings")
    void RecordLevelComplete(int32 LevelIndex, float LevelTimeSec);

    /** Call when CommandingPhase expires without real girl found. */
    UFUNCTION(BlueprintCallable, Category="Endings")
    void RecordCommandingPhaseExpired();

    // ---- Query ----

    UFUNCTION(BlueprintPure, Category="Endings")
    EGameEnding CalculateEnding() const;

    UFUNCTION(BlueprintPure, Category="Endings")
    float GetAccuracyRate() const;

    UFUNCTION(BlueprintPure, Category="Endings")
    float GetClueCompletionRate() const;

    UFUNCTION(BlueprintPure, Category="Endings")
    float GetTotalTimeSec() const { return TotalElapsedSec; }

    UFUNCTION(BlueprintPure, Category="Endings")
    int32 GetTimesCaught() const { return TimesCaught; }

    // ---- Config ----

    /** Total available clues across all 5 levels. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    int32 TotalAvailableClues = 25;  // 5 per level

    /** Thresholds for Good ending. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    float GoodAccuracyThreshold = 0.80f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    float GoodClueThreshold = 0.80f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    int32 GoodMaxCaught = 2;

    /** Thresholds for Bittersweet ending (Good-threshold and Dark-threshold define the range). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    float BitterswAccuracyThreshold = 0.50f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Endings")
    int32 BitterswMaxCaught = 5;

private:
    int32 TotalAccusations  = 0;
    int32 CorrectAccusations = 0;
    int32 CluesFound        = 0;
    int32 TimesCaught       = 0;
    float TotalElapsedSec   = 0.f;
    bool  bCommandingExpired = false;

    // Per-level data
    struct FLevelRecord { bool bComplete = false; float TimeSec = 0.f; };
    FLevelRecord LevelRecords[5];
};
