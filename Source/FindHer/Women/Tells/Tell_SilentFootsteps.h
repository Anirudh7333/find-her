#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_SilentFootsteps.generated.h"

/**
 * WITCH 7 — Makes no footstep sounds.
 *
 * Implementation:
 *   Overrides the AnimNotify footstep system.
 *   A FootstepProxy component intercepts AnimNotify_Footstep events and
 *   suppresses audio. Occasionally plays a very faint, wrong-surface
 *   footstep sound (e.g., stone echo on a wet-asphalt surface) as the
 *   tell — an uncanny audio glitch rather than full silence.
 *
 *   During the tell window: plays the wrong-surface sound at 0.05 volume.
 *   Outside the window: complete silence.
 *
 *   The player discovers this by:
 *   - Noticing no footstep audio when this woman walks on a resonant surface
 *   - Or hearing the brief wrong-surface echo
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Silent Footsteps")
class FINDHER_API UTell_SilentFootsteps : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_SilentFootsteps();

    /** Called by AnimNotify_Footstep — suppresses or replaces audio. */
    UFUNCTION(BlueprintCallable, Category="WitchTell|Footsteps")
    void OnFootstepAnimNotify(EPhysicalSurface Surface, FVector Location);

    /** Wrong-surface sound played as the glitch tell. Assign in editor. */
    UPROPERTY(EditAnywhere, Category="SilentFootsteps")
    USoundBase* WrongSurfaceSound = nullptr;

    UPROPERTY(EditAnywhere, Category="SilentFootsteps",
        meta=(ClampMin="0.01", ClampMax="0.2"))
    float GlitchVolume = 0.05f;

protected:
    virtual void OnTellBegin() override;
    virtual void OnTellEnd()   override;

private:
    bool bGlitchActive = false;
};
