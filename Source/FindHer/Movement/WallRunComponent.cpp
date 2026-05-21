// WallRunComponent.cpp
#include "Movement/WallRunComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

UWallRunComponent::UWallRunComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UWallRunComponent::BeginPlay()
{
    Super::BeginPlay();

    if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
    {
        Movement = Char->GetCharacterMovement();
    }

    Parkour = GetOwner()->FindComponentByClass<UParkourComponent>();
}

void UWallRunComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (WallJumpCooldown > 0.f)
    {
        WallJumpCooldown -= DeltaTime;
    }

    if (bIsWallRunning)
    {
        TickWallRun(DeltaTime);
        return;
    }

    // Not wall running — check if we should start
    if (!Movement || Movement->IsMovingOnGround()) return;
    if (WallJumpCooldown > 0.f) return;

    const float HorizSpeed = Movement->Velocity.Size2D();
    if (HorizSpeed < MinRunSpeed) return;

    FHitResult LeftHit, RightHit;
    const bool bLeft  = SweepForWall(true,  LeftHit);
    const bool bRight = SweepForWall(false, RightHit);

    if (bLeft)  { StartWallRun(EWallRunSide::Left,  LeftHit.Normal);  return; }
    if (bRight) { StartWallRun(EWallRunSide::Right, RightHit.Normal); return; }
}

// ---------------------------------------------------------------------------

bool UWallRunComponent::SweepForWall(bool bLeft, FHitResult& OutHit) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    const FVector Origin  = Char->GetActorLocation();
    const FVector Right   = Char->GetActorRightVector();
    const FVector Dir     = bLeft ? -Right : Right;
    const FVector TraceEnd = Origin + Dir * WallDetectRadius;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Char);

    const bool bHit = GetWorld()->SweepSingleByChannel(OutHit, Origin, TraceEnd,
        FQuat::Identity, ECC_WorldStatic,
        FCollisionShape::MakeSphere(10.f), Params);

    if (!bHit) return false;

    // Wall must be roughly vertical
    return FMath::Abs(OutHit.Normal.Z) <= WallNormalZTolerance;
}

void UWallRunComponent::StartWallRun(EWallRunSide Side, const FVector& WallNormal)
{
    if (!Movement || !Parkour) return;

    bIsWallRunning    = true;
    CurrentSide       = Side;
    CurrentWallNormal = WallNormal;
    WallRunTimer      = 0.f;

    Movement->GravityScale    = WallRunGravityScale;
    Movement->SetMovementMode(MOVE_Flying);

    // Preserve horizontal velocity, zero vertical
    FVector Vel = Movement->Velocity;
    Vel.Z = 0.f;
    Movement->Velocity = Vel;

    Parkour->RequestState(EParkourState::WallRunning, Side);
}

void UWallRunComponent::StopWallRun()
{
    if (!bIsWallRunning) return;

    bIsWallRunning    = false;
    CurrentSide       = EWallRunSide::None;
    CurrentWallNormal = FVector::ZeroVector;

    if (Movement)
    {
        Movement->GravityScale = 1.f;
        Movement->SetMovementMode(MOVE_Falling);
    }

    if (Parkour) Parkour->ClearState(EParkourState::WallRunning);
}

void UWallRunComponent::TickWallRun(float DeltaTime)
{
    WallRunTimer += DeltaTime;

    // Time limit
    if (WallRunTimer >= MaxWallRunDuration)
    {
        StopWallRun();
        return;
    }

    // Confirm wall is still there
    FHitResult Hit;
    const bool bStillOnWall = SweepForWall(CurrentSide == EWallRunSide::Left, Hit);
    if (!bStillOnWall)
    {
        StopWallRun();
        return;
    }

    CurrentWallNormal = Hit.Normal;
    ApplyAdhesionForce(CurrentWallNormal);
}

void UWallRunComponent::ApplyAdhesionForce(const FVector& WallNormal)
{
    if (!Movement) return;
    // Push player into wall to maintain contact
    const FVector Force = -WallNormal * WallAdhesionForce;
    Movement->AddForce(Force);
}

bool UWallRunComponent::TryWallJump()
{
    if (!bIsWallRunning) return false;

    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    // Launch: up + away from wall
    const FVector LaunchDir = CurrentWallNormal + FVector(0, 0, 1.f);
    const FVector Launch = LaunchDir.GetSafeNormal() * WallJumpLateralVelocity
                         + FVector(0, 0, WallJumpUpVelocity);

    StopWallRun();
    WallJumpCooldown = CooldownAfterWallJump;
    Char->LaunchCharacter(Launch, true, true);
    return true;
}
