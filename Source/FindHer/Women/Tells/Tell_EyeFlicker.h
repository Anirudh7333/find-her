#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_EyeFlicker.generated.h"

/** WITCH 1 — Eyes flicker solid black for 0.1s every 6–10 seconds.
 *  Implementation: drives EyeBlackAlpha material parameter on head mesh.
 *  The alpha pulse is a sharp square wave: instant on, instant off. */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Eye Flicker")
class FINDHER_API UTell_EyeFlicker : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_EyeFlicker();
protected:
    virtual void OnTellBegin() override;
    virtual void OnTellEnd() override;
    virtual void OnTellTick(float DeltaTime, float Progress) override;
};
