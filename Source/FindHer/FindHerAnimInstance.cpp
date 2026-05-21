#include "FindHerAnimInstance.h"
#include "StaminaComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UFindHerAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();
    OwnerCharacter = Cast<AFindHerCharacter>(TryGetPawnOwner());
}

void UFindHerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    if (!OwnerCharacter)
    {
        OwnerCharacter = Cast<AFindHerCharacter>(TryGetPawnOwner());
        if (!OwnerCharacter) return;
    }

    // ---- Locomotion ----
    const FVector Velocity = OwnerCharacter->GetVelocity();
    Speed     = Velocity.Size();
    Direction = OwnerCharacter->GetDirection();
    bIsMoving = OwnerCharacter->IsMoving();

    const UCharacterMovementComponent* MoveComp = OwnerCharacter->GetCharacterMovement();
    bIsInAir    = MoveComp->IsFalling();
    bIsCrouching = MoveComp->IsCrouching();

    const EPlayerMovementState State = OwnerCharacter->GetMovementState();
    bIsSprinting = (State == EPlayerMovementState::Sprinting);
    bIsSliding   = (State == EPlayerMovementState::Sliding);
    bIsVaulting  = (State == EPlayerMovementState::Vaulting);
    bIsClimbing  = (State == EPlayerMovementState::Climbing);

    // Normalized speed for blend space (0 = idle, 0.5 = jog, 1 = sprint)
    SpeedNormalized = FMath::Clamp(Speed / MaxSprintSpeed, 0.f, 1.f);

    // Strafing detection: compare velocity direction to actor facing
    if (bIsMoving)
    {
        const FRotator VelRot   = Velocity.Rotation();
        const FRotator ActorRot = OwnerCharacter->GetActorRotation();
        const float YawDiff = FMath::Abs(FRotator::NormalizeAxis(VelRot.Yaw - ActorRot.Yaw));
        bIsStrafing = (YawDiff > 45.f);
    }
    else
    {
        bIsStrafing = false;
    }

    // ---- Stamina ----
    if (const UStaminaComponent* Stamina = OwnerCharacter->GetStaminaComponent())
    {
        StaminaPercent  = Stamina->GetStaminaPercent();
        bStaminaDepleted = (StaminaPercent <= 0.f);
    }

    // ---- Aim Offset ----
    if (const AController* Ctrl = OwnerCharacter->GetController())
    {
        const FRotator CtrlRot   = Ctrl->GetControlRotation();
        const FRotator ActorRot  = OwnerCharacter->GetActorRotation();
        const FRotator DeltaRot  = UKismetMathLibrary::NormalizedDeltaRotator(CtrlRot, ActorRot);
        AimPitch = FMath::ClampAngle(DeltaRot.Pitch, -90.f, 90.f);
        AimYaw   = FMath::ClampAngle(DeltaRot.Yaw,  -180.f, 180.f);
    }

    // ---- Landing impact ----
    if (bIsInAir)
        LandVelocityZ = Velocity.Z;
}
