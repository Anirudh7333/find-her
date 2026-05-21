#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelSequencePlayer.h"
#include "Clues/FindHerClueTypes.h"
#include "MemoryFlashbackVolume.generated.h"

class UClueDataAsset;
class UBoxComponent;
class ULevelSequencePlayer;
class ALevelSequenceActor;
class UMaterialInstanceDynamic;

/**
 * Invisible trigger volume that plays a first-person memory cutscene
 * when the player steps into it.
 *
 * Flow:
 *   1. Player enters box overlap
 *   2. Fade to white (not black — "memory" aesthetic)
 *   3. Level Sequence plays (first-person camera cuts)
 *   4. Fade back in
 *   5. ClueSubsystem.CollectClue() fires
 *   6. Phone notification UI pulse
 *
 * Blueprint subclass (BP_MemoryFlashbackVolume) adds:
 *   - Niagara "memory shimmer" particles visible before trigger
 *   - Post-process material override for the sepia memory look
 */
UCLASS()
class FINDHER_API AMemoryFlashbackVolume : public AActor
{
    GENERATED_BODY()

public:
    AMemoryFlashbackVolume();

    virtual void BeginPlay() override;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Memory")
    UClueDataAsset* MemoryClueAsset;

    /** Box size in cm — make it large enough to reliably catch the player */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Memory")
    FVector TriggerExtent = FVector(200.f, 200.f, 100.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Memory")
    float FadeInDuration = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Memory")
    float FadeOutDuration = 1.5f;

    /** If true, player movement is frozen during the flashback */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Memory")
    bool bFreezePlayerDuringFlash = true;

    /** One-shot: trigger only fires once per play session */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Memory")
    bool bOneShot = true;

    // ---- Blueprint events ----
    UFUNCTION(BlueprintImplementableEvent, Category="Memory")
    void OnFlashbackStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Memory")
    void OnFlashbackEnded();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UBoxComponent* TriggerBox;

protected:
    UFUNCTION()
    void OnBoxBeginOverlap(UPrimitiveComponent* Overlapped, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherIdx,
        bool bFromSweep, const FHitResult& SweepResult);

private:
    bool bHasTriggered = false;

    void BeginFlashback(APawn* PlayerPawn);
    void FadeToWhite(float Duration);
    void FadeFromWhite(float Duration);
    void EndFlashback(APawn* PlayerPawn);

    FTimerHandle FadeInHandle;
    FTimerHandle SequenceEndHandle;
    FTimerHandle FadeOutHandle;

    UPROPERTY()
    ALevelSequenceActor* SpawnedSequenceActor;

    UPROPERTY()
    APawn* CachedPlayerPawn;
};
