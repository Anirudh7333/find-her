#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "Movement/ParkourComponent.h"
#include "FindHerCameraManager.generated.h"

class UParkourComponent;
class UStaminaComponent;

/**
 * Custom camera manager for Find Her.
 *
 * Features:
 *   - Dynamic FOV based on movement state (90 walk → 100 jog → 105 sprint)
 *   - Chromatic aberration tied to horizontal speed
 *   - Camera shakes: landing impact, wall-run vibration, chase pulse
 *   - Smooth FOV lerp via FInterpTo each frame
 */
UCLASS()
class FINDHER_API AFindHerCameraManager : public APlayerCameraManager
{
    GENERATED_BODY()

public:
    AFindHerCameraManager();

    virtual void UpdateCamera(float DeltaTime) override;

    // ---- Camera Shakes ----

    UFUNCTION(BlueprintCallable, Category="Camera")
    void PlayLandingShake(float FallSpeed);

    UFUNCTION(BlueprintCallable, Category="Camera")
    void PlayChaseShake();

    UFUNCTION(BlueprintCallable, Category="Camera")
    void StopChaseShake();

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV")
    float FOV_Walk   = 88.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV")
    float FOV_Jog    = 92.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV")
    float FOV_Sprint  = 98.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV")
    float FOV_WallRun = 95.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV")
    float FOV_Hidden  = 75.f;  // tighter FOV when hiding / in cover

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|FOV",
        meta=(ClampMin="1.0"))
    float FOVInterpSpeed = 5.f;

    /** Speed (cm/s) at which chromatic aberration reaches MaxChromaIntensity. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|PostProcess")
    float ChromaMaxSpeed = 900.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera|PostProcess",
        meta=(ClampMin="0.0", ClampMax="5.0"))
    float MaxChromaIntensity = 1.8f;

    /** Landing shake asset. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera|Shakes")
    TSubclassOf<UCameraShakeBase> LandingShakeClass;

    /** Looping subtle chase shake. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera|Shakes")
    TSubclassOf<UCameraShakeBase> ChaseShakeClass;

private:
    float ComputeTargetFOV() const;
    void  ApplyPostProcessParams(float DeltaTime);
    float GetOwnerSpeed() const;

    UPROPERTY()
    UParkourComponent* Parkour = nullptr;

    UPROPERTY()
    UStaminaComponent* Stamina = nullptr;

    float CurrentFOV = 88.f;

    UPROPERTY()
    UCameraShakeBase* ActiveChaseShake = nullptr;

    // Post process is applied through the camera manager's PPBlendWeight + PostProcessSettings
    float CurrentChromaIntensity = 0.f;
};
