#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FootstepComponent.generated.h"

class UNiagaraSystem;

/**
 * Surface types mapped from UPhysicalMaterial::SurfaceType.
 * Configure surface types in Project Settings → Physics → Physical Surface.
 *   SurfaceType1 = Concrete
 *   SurfaceType2 = Metal
 *   SurfaceType3 = Wood
 *   SurfaceType4 = Gravel
 *   SurfaceType5 = Water
 *   SurfaceType6 = Grass
 *   SurfaceType7 = Carpet
 */
UENUM(BlueprintType)
enum class EFootstepSurface : uint8
{
    Default  UMETA(DisplayName="Default"),
    Concrete UMETA(DisplayName="Concrete"),
    Metal    UMETA(DisplayName="Metal"),
    Wood     UMETA(DisplayName="Wood"),
    Gravel   UMETA(DisplayName="Gravel"),
    Water    UMETA(DisplayName="Water"),
    Grass    UMETA(DisplayName="Grass"),
    Carpet   UMETA(DisplayName="Carpet"),
};

/**
 * Footstep sound system driven by Animation Notifies.
 *
 * The ABP fires AnimNotify_Footstep(EFootFoot Foot) which calls
 * FootstepComponent->PlayFootstep(bLeftFoot).
 * This component line-traces to the floor, identifies the PhysicalMaterial,
 * and plays the appropriate sound cue.
 *
 * Assign sounds in BP_FindHerCharacter's FootstepComponent details panel.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Footstep Component")
class FINDHER_API UFootstepComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFootstepComponent();

    /** Called by animation notify. bLeftFoot selects foot bone for VFX. */
    UFUNCTION(BlueprintCallable, Category="Footstep")
    void PlayFootstep(bool bLeftFoot);

    /** Override volume multiplier from external system (e.g., cloth crouch = 0.3). */
    UFUNCTION(BlueprintCallable, Category="Footstep")
    void SetVolumeMultiplier(float Multiplier) { VolumeOverride = Multiplier; }

    // ---- Sound Arrays (one cue per surface; random variation handled inside the cue) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Default = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Concrete = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Metal = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Wood = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Gravel = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Water = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Grass = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Sounds")
    USoundBase* Sound_Carpet = nullptr;

    /** Left/right foot bone names for trace origin. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Config")
    FName LeftFootBone  = FName("foot_l");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Config")
    FName RightFootBone = FName("foot_r");

    /** Distance below foot bone to trace for ground. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Config")
    float TraceLength = 40.f;

    /** Base volume for all footstep sounds. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Config",
        meta=(ClampMin="0.0", ClampMax="2.0"))
    float BaseVolume = 1.f;

    /** Volume multiplier for sprinting footsteps (harder impact). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Footstep|Config")
    float SprintVolumeMultiplier = 1.3f;

    /** Niagara system to spawn on water step. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Footstep|VFX")
    UNiagaraSystem* WaterSplashVFX = nullptr;

private:
    EFootstepSurface GetSurfaceUnderFoot(bool bLeftFoot, FVector& OutLocation) const;
    USoundBase*      GetSoundForSurface(EFootstepSurface Surface) const;
    float            GetCurrentVolumeMultiplier() const;

    float VolumeOverride = 1.f;
};
