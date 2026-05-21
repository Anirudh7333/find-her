// FootstepComponent.cpp
#include "Audio/FootstepComponent.h"
#include "FindHerCharacter.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "NiagaraFunctionLibrary.h"

UFootstepComponent::UFootstepComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UFootstepComponent::PlayFootstep(bool bLeftFoot)
{
    FVector FootLocation;
    const EFootstepSurface Surface = GetSurfaceUnderFoot(bLeftFoot, FootLocation);
    USoundBase* Sound = GetSoundForSurface(Surface);

    if (!Sound) return;

    const float Volume = BaseVolume * VolumeOverride * GetCurrentVolumeMultiplier();
    UGameplayStatics::PlaySoundAtLocation(this, Sound, FootLocation, Volume);

    // Water splash VFX
    if (Surface == EFootstepSurface::Water && WaterSplashVFX)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),
            WaterSplashVFX, FootLocation, FRotator::ZeroRotator);
    }
}

EFootstepSurface UFootstepComponent::GetSurfaceUnderFoot(bool bLeftFoot, FVector& OutLocation) const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return EFootstepSurface::Default;

    const USkeletalMeshComponent* Mesh = Char->GetMesh();
    if (!Mesh) return EFootstepSurface::Default;

    const FName BoneName = bLeftFoot ? LeftFootBone : RightFootBone;
    const FVector BoneLocation = Mesh->GetBoneLocation(BoneName);
    OutLocation = BoneLocation;

    const FVector TraceStart = BoneLocation;
    const FVector TraceEnd   = BoneLocation - FVector(0, 0, TraceLength);

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.bReturnPhysicalMaterial = true;
    Params.AddIgnoredActor(Char);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd,
        ECC_Visibility, Params);

    if (!bHit || !Hit.PhysMaterial.IsValid())
    {
        return EFootstepSurface::Default;
    }

    OutLocation = Hit.ImpactPoint;

    switch (Hit.PhysMaterial->SurfaceType)
    {
    case SurfaceType1: return EFootstepSurface::Concrete;
    case SurfaceType2: return EFootstepSurface::Metal;
    case SurfaceType3: return EFootstepSurface::Wood;
    case SurfaceType4: return EFootstepSurface::Gravel;
    case SurfaceType5: return EFootstepSurface::Water;
    case SurfaceType6: return EFootstepSurface::Grass;
    case SurfaceType7: return EFootstepSurface::Carpet;
    default:           return EFootstepSurface::Default;
    }
}

USoundBase* UFootstepComponent::GetSoundForSurface(EFootstepSurface Surface) const
{
    switch (Surface)
    {
    case EFootstepSurface::Concrete: return Sound_Concrete ? Sound_Concrete : Sound_Default;
    case EFootstepSurface::Metal:    return Sound_Metal    ? Sound_Metal    : Sound_Default;
    case EFootstepSurface::Wood:     return Sound_Wood     ? Sound_Wood     : Sound_Default;
    case EFootstepSurface::Gravel:   return Sound_Gravel   ? Sound_Gravel   : Sound_Default;
    case EFootstepSurface::Water:    return Sound_Water    ? Sound_Water    : Sound_Default;
    case EFootstepSurface::Grass:    return Sound_Grass    ? Sound_Grass    : Sound_Default;
    case EFootstepSurface::Carpet:   return Sound_Carpet   ? Sound_Carpet   : Sound_Default;
    default:                         return Sound_Default;
    }
}

float UFootstepComponent::GetCurrentVolumeMultiplier() const
{
    const ACharacter* Char = Cast<ACharacter>(GetOwner());
    if (!Char) return 1.f;

    const float Speed = Char->GetCharacterMovement()->Velocity.Size2D();
    return (Speed >= 700.f) ? SprintVolumeMultiplier : 1.f;
}
