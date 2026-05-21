// MantleComponent.cpp
#include "Movement/MantleComponent.h"
#include "Movement/ParkourComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MotionWarpingComponent.h"

UMantleComponent::UMantleComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UMantleComponent::BeginPlay()
{
    Super::BeginPlay();

    Parkour       = GetOwner()->FindComponentByClass<UParkourComponent>();
    MotionWarping = GetOwner()->FindComponentByClass<UMotionWarpingComponent>();
}

void UMantleComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (!bIsMantling) return;

    MantleTimer += DeltaTime;
    if (MantleTimer >= ActiveMantleDuration)
    {
        EndMantle();
    }
}

// ---------------------------------------------------------------------------

bool UMantleComponent::TryMantle()
{
    if (bIsMantling) return false;
    if (Parkour && Parkour->IsInAnyParkourState() &&
        Parkour->GetParkourState() != EParkourState::None) return false;

    FVector LedgeTop;
    EMantleType Type;

    if (!TraceForLedge(LedgeTop, Type)) return false;

    ExecuteMantle(LedgeTop, Type);
    return true;
}

bool UMantleComponent::TraceForLedge(FVector& OutLedgeTop, EMantleType& OutType) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return false;

    const FVector Origin  = Char->GetActorLocation();
    const FVector Forward = Char->GetActorForwardVector();

    // Step 1: Forward trace to find a wall
    FHitResult WallHit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(Char);

    const FVector WallEnd = Origin + Forward * ForwardTraceDistance;
    const bool bWallHit = GetWorld()->LineTraceSingleByChannel(WallHit, Origin, WallEnd,
        ECC_WorldStatic, Params);

    if (!bWallHit) return false;
    // Wall must be roughly vertical
    if (WallHit.Normal.Z > 0.3f) return false;

    // Step 2: Trace downward from above the wall hit to find ledge top
    const FVector AboveWall = WallHit.ImpactPoint + FVector(0, 0, MantleMaxHeight + 10.f);
    const FVector BelowWall = WallHit.ImpactPoint + FVector(0, 0, LedgeMinHeight - 10.f);

    FHitResult LedgeHit;
    const bool bLedgeHit = GetWorld()->LineTraceSingleByChannel(LedgeHit, AboveWall, BelowWall,
        ECC_WorldStatic, Params);

    if (!bLedgeHit) return false;
    if (LedgeHit.Normal.Z < 0.7f) return false; // must be walkable surface

    // Step 3: Confirm clearance above ledge (room to stand)
    const FVector ClearCheck = LedgeHit.ImpactPoint + FVector(Forward.X * 30.f, Forward.Y * 30.f, 100.f);
    FHitResult ClearHit;
    const bool bBlocked = GetWorld()->LineTraceSingleByChannel(ClearHit,
        LedgeHit.ImpactPoint + FVector(0, 0, 5.f), ClearCheck, ECC_WorldStatic, Params);
    if (bBlocked) return false;

    const float LedgeHeight = LedgeHit.ImpactPoint.Z - Origin.Z;

    if (LedgeHeight < LedgeMinHeight || LedgeHeight > MantleMaxHeight) return false;

    OutLedgeTop = LedgeHit.ImpactPoint;
    OutType     = (LedgeHeight <= VaultMaxHeight) ? EMantleType::Vault : EMantleType::Mantle;
    return true;
}

void UMantleComponent::ExecuteMantle(const FVector& LedgeTop, EMantleType Type)
{
    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return;

    bIsMantling       = true;
    ActiveMantleType  = Type;
    MantleTimer       = 0.f;
    ActiveMantleDuration = (Type == EMantleType::Vault) ? VaultDuration : MantleDuration;

    // Disable movement during mantle
    Char->GetCharacterMovement()->DisableMovement();

    // Set motion warp target
    if (MotionWarping)
    {
        const FRotator WarpRotation = Char->GetActorRotation();
        MotionWarping->AddOrUpdateWarpTargetFromLocation(WarpTargetName, LedgeTop);
    }

    // Play montage
    UAnimMontage* Montage = (Type == EMantleType::Vault) ? VaultMontage : MantleMontage;
    if (Montage)
    {
        Char->PlayAnimMontage(Montage);
    }

    if (Parkour) Parkour->RequestState(EParkourState::Mantling);

    OnMantleStarted(Type, LedgeTop);
}

void UMantleComponent::EndMantle()
{
    bIsMantling      = false;
    ActiveMantleType = EMantleType::None;
    MantleTimer      = 0.f;

    if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
    {
        Char->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    }

    if (Parkour) Parkour->ClearState(EParkourState::Mantling);
}
