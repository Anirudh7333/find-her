#include "Women/Tells/Tell_SilentFootsteps.h"
#include "Kismet/GameplayStatics.h"
#include "Women/WomanCharacter.h"

UTell_SilentFootsteps::UTell_SilentFootsteps()
{
    IntervalMin   = 10.f;
    IntervalMax   = 20.f;
    TellDuration  = 0.05f; // just one glitch footstep sound
    ObserveRadius = 350.f;
    ObserveDotThreshold = 0.0f; // this is audio — proximity matters, not looking
}

void UTell_SilentFootsteps::OnTellBegin()
{
    bGlitchActive = true;
}

void UTell_SilentFootsteps::OnTellEnd()
{
    bGlitchActive = false;
}

void UTell_SilentFootsteps::OnFootstepAnimNotify(EPhysicalSurface Surface, FVector Location)
{
    if (bGlitchActive && WrongSurfaceSound)
    {
        // Play wrong-surface sound very quietly
        UGameplayStatics::PlaySoundAtLocation(this, WrongSurfaceSound,
            Location, GlitchVolume);
        bGlitchActive = false; // one glitch per tell window
        bObservedThisCycle = IsPlayerObserving();
    }
    // Otherwise: silence — no footstep plays at all
}
