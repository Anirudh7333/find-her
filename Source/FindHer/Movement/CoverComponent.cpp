// CoverComponent.cpp
#include "Movement/CoverComponent.h"
#include "Movement/ParkourComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"

UCoverComponent::UCoverComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UCoverComponent::BeginPlay()
{
    Super::BeginPlay();;

    Parkour   = GetOwner()->FindComponentByClass<UParkourComponent>();
    SpringArm = GetOwner()->FindComponentByClass<USpringArmComponent>();

    if (SpringArm)
    {
        BaseCameraOffset    = SpringArm->SocketOffset;
        CurrentCameraOffset = BaseCameraOffset;
    }
}

void UCoverComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (!bIsInCover) return;

    VerifyWallProximity();
    UpdatePeek(DeltaTime);
}

// ---------------------------------------------------------------------------

void UCoverComponent::ToggleCover()
{
    if (bIsInCover)
    {
        ExitCover();
        return;
    }

    FHitResult WallHit;
    if (FindCoverWall(WallHit))
    {
        EnterCover(WallHit);
    }
}

void UCoverComponent::SetPeekInput(float LateralAxis)
{
    PeekAxis = LateralAxis;
}

bool UCoverComponent::FindCoverWall(FHitResult& OutHit) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    const FVector Origin  = Char->GetActorLocation();
    const FVector Forward = Char->GetActorForwardVector();

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Char);

    // Try forward, then left, then right
    static const TArray<FVector> Dirs = {
        FVector::ForwardVector, FVector::RightVector, -FVector::RightVector
    };

    for (const FVector& LocalDir : Dirs)
    {
        FVector WorldDir = Char->GetActorRotation().RotateVector(LocalDir);
        FVector End = Origin + WorldDir * SnapDistance;

        if (GetWorld()->LineTraceSingleByChannel(OutHit, Origin, End, ECC_WorldStatic, Params))
        {
            if (OutHit.Normal.Z < 0.3f) // vertical-ish surface
            {
                return true;
            }
        }
    }
    return false;
}

void UCoverComponent::EnterCover(const FHitResult& WallHit)
{
    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return;

    bIsInCover      = true;
    CoverWallNormal = WallHit.Normal;

    // Snap character flush to wall (capsule radius offset from wall)
    const float CapsuleRadius = Char->GetCapsuleComponent()
        ? Char->GetCapsuleComponent()->GetScaledCapsuleRadius() : 34.f;
    CoverSnapPoint = WallHit.ImpactPoint + WallHit.Normal * (CapsuleRadius + 2.f);
    CoverSnapPoint.Z = Char->GetActorLocation().Z;

    Char->SetActorLocation(CoverSnapPoint, true);

    // Face away from wall
    const FRotator WallRotation = (-CoverWallNormal).Rotation();
    Char->SetActorRotation(FRotator(0.f, WallRotation.Yaw, 0.f));

    // Prevent character from moving freely (crouch-like)
    Char->GetCharacterMovement()->MaxWalkSpeed = 0.f;

    if (Parkour) Parkour->RequestState(EParkourState::InCover);
}

void UCoverComponent::ExitCover()
{
    ACharacter* Char = Cast<ACharacter>(GetOwner());

    bIsInCover      = false;
    CurrentPeekSide = ECoverSide::None;
    PeekAxis        = 0.f;

    if (Char)
    {
        // Restore speed (FindHerCharacter will re-apply proper speed next tick)
        Char->GetCharacterMovement()->MaxWalkSpeed = 450.f;
    }

    // Reset camera
    if (SpringArm)
    {
        SpringArm->SocketOffset = BaseCameraOffset;
        CurrentCameraOffset     = BaseCameraOffset;
    }

    if (Parkour) Parkour->ClearState(EParkourState::InCover);
}

void UCoverComponent::UpdatePeek(float DeltaTime)
{
    ECoverSide NewPeek = ECoverSide::None;
    if (PeekAxis > PeekDeadzone)       NewPeek = ECoverSide::Right;
    else if (PeekAxis < -PeekDeadzone) NewPeek = ECoverSide::Left;

    if (NewPeek != CurrentPeekSide)
    {
        CurrentPeekSide = NewPeek;
        if (Parkour)
        {
            if (NewPeek != ECoverSide::None)
                Parkour->RequestState(EParkourState::Peeking);
            else
                Parkour->ClearState(EParkourState::Peeking);
        }
    }

    // Smoothly offset camera
    FVector TargetOffset = BaseCameraOffset;
    if (CurrentPeekSide == ECoverSide::Right)
        TargetOffset += PeekCameraOffset;
    else if (CurrentPeekSide == ECoverSide::Left)
        TargetOffset += FVector(PeekCameraOffset.X, -PeekCameraOffset.Y, PeekCameraOffset.Z);

    CurrentCameraOffset = FMath::VInterpTo(CurrentCameraOffset, TargetOffset,
        DeltaTime, PeekLerpSpeed);

    if (SpringArm)
    {
        SpringArm->SocketOffset = CurrentCameraOffset;
    }
}

void UCoverComponent::VerifyWallProximity()
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return;

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Char);

    const FVector Origin = Char->GetActorLocation();
    const FVector End    = Origin - CoverWallNormal * MaxWallDistance;

    const bool bStillNearWall = GetWorld()->LineTraceSingleByChannel(Hit,
        Origin, End, ECC_WorldStatic, Params);

    if (!bStillNearWall)
    {
        ExitCover();
    }
}
