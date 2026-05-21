#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NpcSplineWalker.generated.h"

class USplineComponent;

UENUM(BlueprintType)
enum class ENpcWalkState : uint8
{
    Walking,
    IdlePause,
    LookAround,
    Resuming,
};

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent), DisplayName="NPC Spline Walker")
class FINDHER_API UNpcSplineWalker : public UActorComponent
{
    GENERATED_BODY()

public:
    UNpcSplineWalker();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Assign the spline and optionally start from a specific distance along it */
    UFUNCTION(BlueprintCallable, Category="NpcWalk")
    void AssignSpline(USplineComponent* Spline, float StartDistance = -1.f, bool bLoop = true);

    UFUNCTION(BlueprintPure, Category="NpcWalk")
    ENpcWalkState GetWalkState() const { return WalkState; }

    UFUNCTION(BlueprintPure, Category="NpcWalk")
    float GetCurrentSpeed() const { return CurrentSpeed; }

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config",
        meta=(ClampMin="50", ClampMax="600"))
    float MinWalkSpeed = 80.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config",
        meta=(ClampMin="50", ClampMax="600"))
    float MaxWalkSpeed = 160.f;

    /** Chance per meter walked to trigger an idle pause (0=never) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float PauseChancePerMeter = 0.003f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config")
    float MinPauseDuration = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config")
    float MaxPauseDuration = 5.f;

    /** Rotation speed while walking toward next spline point */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config",
        meta=(ClampMin="30", ClampMax="720"))
    float RotationSpeed = 180.f;

    /** Enable look-around during idle pause */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NpcWalk|Config")
    bool bLookAroundOnPause = true;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    USplineComponent* AssignedSpline = nullptr;

    ENpcWalkState WalkState    = ENpcWalkState::Walking;
    float CurrentSpeed         = 0.f;
    float DistanceAlongSpline  = 0.f;
    float SplineLength         = 0.f;
    bool  bLooping             = true;

    // Pause state
    float PauseTimeRemaining   = 0.f;
    float LookYawTarget        = 0.f;
    float LookYawCurrent       = 0.f;

    void TickWalking(float DeltaTime);
    void TickPause(float DeltaTime);
    void BeginPause();
    void EndPause();

    // Smooth random speed variation
    float SpeedTargetTimer  = 0.f;
    float SpeedTarget       = 0.f;
    void UpdateSpeedTarget();
};
