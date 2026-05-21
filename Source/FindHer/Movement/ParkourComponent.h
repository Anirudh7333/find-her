#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ParkourComponent.generated.h"

class UWallRunComponent;
class UMantleComponent;
class UCoverComponent;
class UStaminaComponent;

UENUM(BlueprintType)
enum class EParkourState : uint8
{
    None        UMETA(DisplayName="None"),
    WallRunning UMETA(DisplayName="WallRunning"),
    Mantling    UMETA(DisplayName="Mantling"),
    GapGliding  UMETA(DisplayName="GapGliding"),    // rooftop gap assist
    InCover     UMETA(DisplayName="InCover"),
    Peeking     UMETA(DisplayName="Peeking"),
};

UENUM(BlueprintType)
enum class EWallRunSide : uint8
{
    None  UMETA(DisplayName="None"),
    Left  UMETA(DisplayName="Left"),
    Right UMETA(DisplayName="Right"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnParkourStateChanged,
    EParkourState, OldState, EParkourState, NewState);

/**
 * Orchestrator for all advanced movement.
 * Attach to FindHerCharacter alongside WallRunComponent, MantleComponent, CoverComponent.
 *
 * This component:
 *   - Maintains the authoritative EParkourState
 *   - Prevents conflicting states (can't mantle while wall-running)
 *   - Exposes tick-level state so FindHerAnimInstance can read it
 *   - Broadcasts state changes for camera and audio reactions
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Parkour Orchestrator")
class FINDHER_API UParkourComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UParkourComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- State queries ----

    UFUNCTION(BlueprintPure, Category="Parkour")
    EParkourState GetParkourState() const { return CurrentState; }

    UFUNCTION(BlueprintPure, Category="Parkour")
    bool IsInAnyParkourState() const { return CurrentState != EParkourState::None; }

    UFUNCTION(BlueprintPure, Category="Parkour")
    EWallRunSide GetWallRunSide() const { return CurrentWallSide; }

    // Speed multiplier applied by active parkour state (for camera FOV)
    UFUNCTION(BlueprintPure, Category="Parkour")
    float GetEffectiveSpeedFactor() const;

    // ---- State transitions (called by sub-components) ----

    void RequestState(EParkourState NewState, EWallRunSide Side = EWallRunSide::None);
    void ClearState(EParkourState StateToClear);

    // ---- Gap jump assist ----

    /** Call on jump input — returns true if gap assist was applied */
    UFUNCTION(BlueprintCallable, Category="Parkour")
    bool TryGapJumpAssist();

    // ---- Config ----

    /** Minimum speed (cm/s) to be eligible for wall running */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parkour|Config")
    float MinWallRunSpeed = 450.f;

    /** Downward gravity scale during gap assist (lower = floatier) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parkour|Config",
        meta=(ClampMin="0.1", ClampMax="1.0"))
    float GapGlideGravityScale = 0.55f;

    /** Max duration of gap glide (seconds) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parkour|Config",
        meta=(ClampMin="0.2", ClampMax="3.0"))
    float GapGlideDuration = 1.2f;

    /** Range to scan for target landing point (cm) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parkour|Config")
    float GapScanRange = 4000.f;

    // ---- Events ----

    UPROPERTY(BlueprintAssignable, Category="Parkour|Events")
    FOnParkourStateChanged OnParkourStateChanged;

    // ---- Sub-component references (set at BeginPlay) ----

    UPROPERTY(BlueprintReadOnly, Category="Parkour")
    UWallRunComponent* WallRun;

    UPROPERTY(BlueprintReadOnly, Category="Parkour")
    UMantleComponent* Mantle;

    UPROPERTY(BlueprintReadOnly, Category="Parkour")
    UCoverComponent* Cover;

private:
    EParkourState CurrentState    = EParkourState::None;
    EWallRunSide  CurrentWallSide = EWallRunSide::None;

    float GapGlideTimer = 0.f;
    bool  bGapGlideActive = false;

    void TickGapGlide(float DeltaTime);
    void EndGapGlide();

    // Find the best landing surface ahead (rooftop, platform)
    FVector FindGapLandingTarget() const;
};
