// WetnessMovementModifier.cpp
#include "Mechanics/WetnessMovementModifier.h"
#include "Mechanics/LightningRevealSystem.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Engine/World.h"

UWetnessMovementModifier::UWetnessMovementModifier()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UWetnessMovementModifier::BeginPlay()
{
    Super::BeginPlay();

    ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (Char)
    {
        Movement = Char->GetCharacterMovement();
        if (Movement)
        {
            OriginalBrakingFriction = Movement->BrakingFrictionFactor;
            OriginalMaxWalkSpeed    = Movement->MaxWalkSpeed;
        }
    }

    if (LightningSystem)
        LightningSystem->OnLightningStrike.AddDynamic(this,
            &UWetnessMovementModifier::OnLightningStrikeReceived);
}

void UWetnessMovementModifier::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    if (!bWetnessActive || !Movement) return;

    SurfaceCheckTimer += DeltaTime;
    if (SurfaceCheckTimer >= SurfaceCheckInterval)
    {
        SurfaceCheckTimer = 0.f;
        CheckSurface();
    }

    // Restore friction smoothly after leaving wet surface
    if (!bOnWetSurface && DryTimer < DryRecoveryTime)
    {
        DryTimer += DeltaTime;
        const float Alpha = FMath::Clamp(DryTimer / DryRecoveryTime, 0.f, 1.f);
        // Final restoration is done in RestoreDefaultParams when DryTimer >= DryRecoveryTime
        if (DryTimer >= DryRecoveryTime)
            RestoreDefaultParams();
    }
}

// ---------------------------------------------------------------------------

void UWetnessMovementModifier::CheckSurface()
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return;

    const FVector Start = Char->GetActorLocation();
    const FVector End   = Start - FVector(0, 0, 120.f);

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());
    Params.bReturnPhysicalMaterial = true;

    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        bOnWetSurface = false;
        return;
    }

    if (!Hit.PhysMaterial.IsValid())
    {
        bOnWetSurface = false;
        return;
    }

    const EPhysicalSurface Surface = Hit.PhysMaterial->SurfaceType;
    // SurfaceType3 = Metal, SurfaceType1 = Concrete (matches FootstepComponent enum)
    const bool bWet = (Surface == SurfaceType3 || Surface == SurfaceType1
                    || Surface == SurfaceType4  // Wood
                    || Surface == SurfaceType5); // Grass

    if (bWet)
    {
        bOnWetSurface = true;
        DryTimer = 0.f;

        float Friction, MaxSpeed;
        switch (Surface)
        {
        case SurfaceType3: Friction = 0.25f * RainIntensityScale; MaxSpeed = 380.f; break; // Metal
        case SurfaceType1: Friction = 0.50f * RainIntensityScale; MaxSpeed = 450.f; break; // Concrete
        case SurfaceType4: Friction = 0.70f * RainIntensityScale; MaxSpeed = 490.f; break; // Wood
        case SurfaceType5: Friction = 0.80f * RainIntensityScale; MaxSpeed = 500.f; break; // Grass
        default:           Friction = OriginalBrakingFriction;    MaxSpeed = OriginalMaxWalkSpeed; break;
        }
        ApplyWetnessParams(Friction, MaxSpeed);
    }
    else
    {
        bOnWetSurface = false;
    }
}

void UWetnessMovementModifier::ApplyWetnessParams(float BrakingFriction, float MaxWalkSpeed)
{
    if (!Movement) return;
    Movement->BrakingFrictionFactor = BrakingFriction;
    Movement->MaxWalkSpeed          = MaxWalkSpeed;
}

void UWetnessMovementModifier::RestoreDefaultParams()
{
    if (!Movement) return;
    Movement->BrakingFrictionFactor = OriginalBrakingFriction;
    Movement->MaxWalkSpeed          = OriginalMaxWalkSpeed;
}

void UWetnessMovementModifier::OnLightningStrikeReceived()
{
    // Haptic/camera feedback handled by LightningRevealSystem broadcasting to camera manager
    // This hook is available for Blueprint override (e.g., play footstep slip sound)
}
