#include "Women/Tells/Tell_FingerElongate.h"
#include "Women/WomanCharacter.h"

UTell_FingerElongate::UTell_FingerElongate()
{
    IntervalMin  = 0.f;   // continuous — not interval-based
    IntervalMax  = 0.f;
    TellDuration = 0.f;
    ObserveRadius = 500.f;
    ObserveDotThreshold = 0.70f;
}

void UTell_FingerElongate::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    // Skip the parent class timer logic — this tell runs continuously
    UActorComponent::TickComponent(DeltaTime, TickType, Func);

    const bool bObserved = IsPlayerObserving();

    // Fingers elongate when NOT observed; snap back when seen
    TargetAlpha = bObserved ? 0.f : 1.f;
    CurrentAlpha = FMath::FInterpTo(CurrentAlpha, TargetAlpha, DeltaTime, InterpSpeed);

    // Catching the transition (CurrentAlpha between 0.3 and 0.7 while observed)
    if (bObserved && CurrentAlpha > 0.25f && CurrentAlpha < 0.85f)
        bObservedThisCycle = true; // base class field, read by clue system
}
