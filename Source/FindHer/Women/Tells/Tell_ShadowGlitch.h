#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_ShadowGlitch.generated.h"

class UDecalComponent;

/**
 * WITCH 2 — Her cast shadow doesn't match her body silhouette.
 *
 * Implementation: The character mesh has CastShadow=false.
 * A blob shadow decal (SM_WitchShadow) is driven separately and
 * periodically offsets from the body position, showing a subtly
 * different / distorted silhouette.
 *
 * During a tell window: the shadow decal snaps to an offset position
 * with a different shape, then smoothly drifts back over TellDuration.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Shadow Glitch")
class FINDHER_API UTell_ShadowGlitch : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_ShadowGlitch();

    UPROPERTY(EditAnywhere, Category="ShadowGlitch")
    float MaxShadowOffset = 40.f;

    UPROPERTY(EditAnywhere, Category="ShadowGlitch")
    float ShadowDistortScale = 1.35f;

protected:
    virtual void BeginPlay() override;
    virtual void OnTellBegin() override;
    virtual void OnTellTick(float DeltaTime, float Progress) override;
    virtual void OnTellEnd() override;

private:
    UPROPERTY()
    UDecalComponent* ShadowDecal = nullptr;

    FVector OriginalShadowRelLoc;
    FVector GlitchedShadowRelLoc;
};
