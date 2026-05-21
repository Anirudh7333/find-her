#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "FindHerCharacter.h"
#include "FindHerAnimInstance.generated.h"

/**
 * Animation Instance for the player character.
 * All properties here are read by the Animation Blueprint's AnimGraph.
 * Create ABP_Player as a Blueprint subclass of this class.
 */
UCLASS(Transient, Blueprintable, BlueprintType)
class FINDHER_API UFindHerAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    // ---- Locomotion ----

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    float Speed = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    float Direction = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsMoving = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsInAir = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsSprinting = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsCrouching = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsSliding = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsVaulting = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsClimbing = false;

    /** Normalized 0-1 speed for blend space X-axis. */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    float SpeedNormalized = 0.f;

    /** True when velocity and look direction diverge > 45 degrees (strafing). */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    bool bIsStrafing = false;

    // ---- Stamina ----

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stamina")
    float StaminaPercent = 1.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stamina")
    bool bStaminaDepleted = false;

    // ---- Look / Aim ----

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AimOffset",
        meta=(ClampMin="-90.0", ClampMax="90.0"))
    float AimPitch = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AimOffset",
        meta=(ClampMin="-180.0", ClampMax="180.0"))
    float AimYaw = 0.f;

    // ---- Landing ----

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Locomotion")
    float LandVelocityZ = 0.f;

private:
    UPROPERTY()
    AFindHerCharacter* OwnerCharacter = nullptr;

    static constexpr float MaxJogSpeed   = 450.f;
    static constexpr float MaxSprintSpeed = 800.f;
};
