#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/DecalComponent.h"
#include "PuddleDecalSystem.generated.h"

class USceneCaptureComponent2D;
class UTextureRenderTarget2D;

/**
 * Manages rain puddles across the district.
 *
 * Two roles:
 * 1. Static puddle decals — placed in editor on low spots (curbs, alley corners).
 *    These fade in/out via the WeatherSystem's Wetness scalar.
 * 2. Dynamic Witch-3 render target puddles — any BP_PuddleDistortable actor
 *    near Witch 3 receives the SceneCapture RT so her reflection warps.
 *
 * This component lives on a persistent manager actor in the level.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent), DisplayName="Puddle Decal System")
class FINDHER_API UPuddleDecalSystem : public UActorComponent
{
    GENERATED_BODY()

public:
    UPuddleDecalSystem();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Witch-3 Reflection API ----

    /**
     * Called by Witch 3's Tell_ReflectionGlitch when a distortion event fires.
     * Pushes the RT to all nearby puddle actors and drives the DistortionStrength param.
     */
    UFUNCTION(BlueprintCallable, Category="Puddle|Witch3")
    void BeginWitch3Distortion(AActor* Witch3Actor, float Duration, float PeakStrength = 0.35f);

    UFUNCTION(BlueprintCallable, Category="Puddle|Witch3")
    void EndWitch3Distortion();

    // ---- Wetness integration ----

    /**
     * Call this from WeatherSystem's OnWetnessChanged delegate.
     * Drives the Opacity of static puddle decals up/down.
     */
    UFUNCTION(BlueprintCallable, Category="Puddle|Weather")
    void SetWetness(float Wetness);

    // ---- Configuration ----

    /** Radius around Witch 3 in which puddle actors receive the distorted RT */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Witch3",
        meta=(ClampMin="100", ClampMax="1000"))
    float Witch3CaptureRadius = 500.f;

    /**
     * Tag on BP_PuddleDistortable actors in the level.
     * The system finds all actors with this tag each distortion event.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Witch3")
    FName DistortablePuddleTag = TEXT("PuddleDistortable");

    /** Material parameter name on M_Puddle_Distort for distortion strength */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Witch3")
    FName DistortionParamName = TEXT("DistortionStrength");

    /** Material parameter name for which render target to sample */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Witch3")
    FName CaptureRTParamName = TEXT("WitchReflectionRT");

    /** Render target (RT_Witch3_512x512) — assign in Blueprint */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Witch3")
    UTextureRenderTarget2D* Witch3RenderTarget;

    /** Static decal actors placed in the level with tag "StaticPuddle" */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle|Static")
    FName StaticPuddleTag = TEXT("StaticPuddle");

protected:
    virtual void BeginPlay() override;

private:
    // Witch-3 distortion state
    bool  bDistortionActive       = false;
    float DistortionTimer         = 0.f;
    float DistortionDuration      = 0.f;
    float DistortionPeakStrength  = 0.35f;

    UPROPERTY()
    TArray<AActor*> AffectedPuddleActors;

    // Static puddle decals cached at BeginPlay
    UPROPERTY()
    TArray<UDecalComponent*> StaticPuddles;

    void TickWitch3Distortion(float DeltaTime);
    void ApplyDistortionStrength(float Strength);
    void PushRenderTargetToPuddles(TArray<AActor*>& Puddles);
    void CacheStaticPuddles();
};
