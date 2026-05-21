#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CoverComponent.generated.h"

class UParkourComponent;
class UCameraComponent;
class USpringArmComponent;

UENUM(BlueprintType)
enum class ECoverSide : uint8
{
    None  UMETA(DisplayName="None"),
    Left  UMETA(DisplayName="Left"),
    Right UMETA(DisplayName="Right"),
};

/**
 * Wall cover and peek system.
 * - Press H near a wall to snap to it
 * - Strafe input while in cover to peek left/right
 * - Camera offsets to show around the corner when peeking
 * - Exit by pressing H again or moving away
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Cover Component")
class FINDHER_API UCoverComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCoverComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Toggle cover on/off. Called from Hide input action. */
    UFUNCTION(BlueprintCallable, Category="Cover")
    void ToggleCover();

    /** Called from move input — drives peek direction while in cover. */
    UFUNCTION(BlueprintCallable, Category="Cover")
    void SetPeekInput(float LateralAxis);

    UFUNCTION(BlueprintPure, Category="Cover")
    bool IsInCover() const { return bIsInCover; }

    UFUNCTION(BlueprintPure, Category="Cover")
    bool IsPeeking() const { return CurrentPeekSide != ECoverSide::None; }

    UFUNCTION(BlueprintPure, Category="Cover")
    ECoverSide GetPeekSide() const { return CurrentPeekSide; }

    // ---- Config ----

    /** Max distance from a wall to snap into cover. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cover|Config")
    float SnapDistance = 80.f;

    /** Offset applied to spring arm when peeking left or right. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cover|Config")
    FVector PeekCameraOffset = FVector(0.f, 60.f, 20.f);

    /** Interpolation speed for camera peek transition. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cover|Config",
        meta=(ClampMin="1.0"))
    float PeekLerpSpeed = 6.f;

    /** Deadzone for peek input axis. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cover|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float PeekDeadzone = 0.3f;

    /** Max distance from cover wall before auto-exiting. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cover|Config")
    float MaxWallDistance = 120.f;

private:
    bool FindCoverWall(FHitResult& OutHit) const;
    void EnterCover(const FHitResult& WallHit);
    void ExitCover();
    void UpdatePeek(float DeltaTime);
    void VerifyWallProximity();

    UPROPERTY()
    UParkourComponent* Parkour = nullptr;

    UPROPERTY()
    USpringArmComponent* SpringArm = nullptr;

    bool bIsInCover = false;
    FVector CoverWallNormal  = FVector::ZeroVector;
    FVector CoverSnapPoint   = FVector::ZeroVector;
    ECoverSide CurrentPeekSide = ECoverSide::None;

    float   PeekAxis          = 0.f;
    FVector BaseCameraOffset  = FVector::ZeroVector;
    FVector CurrentCameraOffset = FVector::ZeroVector;
};
