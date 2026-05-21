#include "Women/Tells/Tell_EyeFlicker.h"
#include "Women/WomanCharacter.h"

UTell_EyeFlicker::UTell_EyeFlicker()
{
    IntervalMin  = 6.f;
    IntervalMax  = 10.f;
    TellDuration = 0.1f;   // brief flash
    ObserveRadius = 500.f;
    ObserveDotThreshold = 0.80f; // must be looking fairly directly
}

void UTell_EyeFlicker::OnTellBegin()
{
    if (OwnerWoman) OwnerWoman->SetEyeGlowIntensity(-1.f); // -1 signals "black" in material
}

void UTell_EyeFlicker::OnTellTick(float DeltaTime, float Progress)
{
    // Square wave: full black the entire duration, then snap off
}

void UTell_EyeFlicker::OnTellEnd()
{
    if (OwnerWoman) OwnerWoman->SetEyeGlowIntensity(0.f);
}
