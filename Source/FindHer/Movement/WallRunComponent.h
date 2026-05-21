#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Movement/ParkourComponent.h"
#include "WallRunComponent.generated.h"

class UParkourComponent;
class UCharacterMovementComponent;

/**
 * Handles side-wall running.
 * - Sweeps left and right each frame to detect runnable walls
 * - Activates when the player is airborne near a wall at sufficient speed
 * - Applies gravity reduction + lateral adhesion force for 2 seconds
 * - Jump during wall-run launches the player away from the wall
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Wall Run Component")
class FINDHER_API UWallRunComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWallRunComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Call from character jump input while wall-running for a wall-kick boost. */
    UFUNCTION(BlueprintCallable, Category="WallRun")
    bool TryWallJump();

    UFUNCTION(BlueprintPure, Category="WallRun")
    bool IsWallRunning() const { return bIsWallRunning; }

    UFUNCTION(BlueprintPure, Category="WallRun")
    EWallRunSide GetWallSide() const { return CurrentSide; }

    // ---- Config ----

    /** Maximum duration of a single wall run (seconds). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config",
        meta=(ClampMin="0.5", ClampMax="5.0"))
    float MaxWallRunDuration = 2.0f;

    /** Reduced gravity scale while wall running (lower = more horizontal). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float WallRunGravityScale = 0.25f;

    /** Lateral force (cm/s²) pushing player into the wall during run. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
    float WallAdhesionForce = 350.f;

    /** Upward component of wall-jump launch velocity. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
    float WallJumpUpVelocity = 650.f;

    /** Lateral (away from wall) component of wall-jump launch velocity. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
    float WallJumpLateralVelocity = 550.f;

    /** Trace distance to detect a wall on each side. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
    float WallDetectRadius = 55.f;

    /** Minimum horizontal speed to initiate or sustain wall running. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config")
    float MinRunSpeed = 450.f;

    /** How steeply a surface can be vertical and still be runnable (dot product). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WallRun|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float WallNormalZTolerance = 0.2f;

private:
    bool SweepForWall(bool bLeft, FHitResult& OutHit) const;
    void StartWallRun(EWallRunSide Side, const FVector& WallNormal);
    void StopWallRun();
    void TickWallRun(float DeltaTime);
    void ApplyAdhesionForce(const FVector& WallNormal);

    UPROPERTY()
    UParkourComponent* Parkour = nullptr;

    UPROPERTY()
    UCharacterMovementComponent* Movement = nullptr;

    bool bIsWallRunning = false;
    EWallRunSide CurrentSide = EWallRunSide::None;
    FVector CurrentWallNormal = FVector::ZeroVector;
    float WallRunTimer = 0.f;

    static constexpr float CooldownAfterWallJump = 0.4f;
    float WallJumpCooldown = 0.f;
};
