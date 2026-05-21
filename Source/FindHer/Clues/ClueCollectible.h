#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Clues/FindHerClueTypes.h"
#include "ClueCollectible.generated.h"

class UClueDataAsset;
class UStaticMeshComponent;
class USphereComponent;
class UWidgetComponent;
class UNiagaraComponent;
class URotatingMovementComponent;

/**
 * World-placed actor that the player interacts with to collect a clue.
 *
 * Variants by EClueType:
 *   Photo       — flat picture frame mesh + glow rim light
 *   AudioLog    — phone/recorder mesh + pulsing EQ anim
 *   Object      — 3D prop mesh (necklace, lipstick, etc.)
 *   MemoryFlash — invisible trigger, plays flashback on approach
 *
 * Interaction: player presses E within ProximityRadius.
 * A floating world-space "[ E ] Examine" widget appears on approach.
 *
 * Blueprint subclass (BP_ClueCollectible) can add visual polish:
 *   - Niagara idle shimmer
 *   - Idle bobbing via timeline
 *   - Post-collect fade-out animation
 */
UCLASS()
class FINDHER_API AClueCollectible : public AActor
{
    GENERATED_BODY()

public:
    AClueCollectible();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // ---- Called by player on E press ----
    UFUNCTION(BlueprintCallable, Category="Clue")
    void Interact(APawn* InteractingPawn);

    UFUNCTION(BlueprintPure, Category="Clue")
    bool IsAlreadyCollected() const { return bCollected; }

    UFUNCTION(BlueprintPure, Category="Clue")
    bool IsPlayerInRange() const { return bPlayerInRange; }

    // ---- Blueprint events (implement visual feedback in BP subclass) ----
    UFUNCTION(BlueprintImplementableEvent, Category="Clue")
    void OnClueHighlighted(bool bHighlighted);

    UFUNCTION(BlueprintImplementableEvent, Category="Clue")
    void OnClueCollectedFX();  // play pickup VFX, audio, then destroy

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue")
    UClueDataAsset* ClueAsset;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clue")
    float ProximityRadius = 200.f;  // 2m — within this range prompt appears

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clue")
    float InteractRadius = 150.f;   // 1.5m — within this range E collects

    /** Destroy actor after collection (false = keep mesh as picked-up prop) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clue")
    bool bDestroyOnCollect = true;

    /** Seconds before destroying after collection (time for pickup anim) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clue")
    float DestroyDelay = 2.f;

    // ---- Components ----

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UStaticMeshComponent* ClueMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    USphereComponent* ProximitySphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UWidgetComponent* InteractPromptWidget;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UNiagaraComponent* IdleVFX;

protected:
    // Proximity overlap callbacks
    UFUNCTION()
    void OnProximityBeginOverlap(UPrimitiveComponent* Overlapped, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& Hit);

    UFUNCTION()
    void OnProximityEndOverlap(UPrimitiveComponent* Overlapped, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
    bool bCollected     = false;
    bool bPlayerInRange = false;

    void SetupMeshFromAsset();
    void ShowInteractPrompt(bool bShow);
    void DoCollect(APawn* Collector);
};
