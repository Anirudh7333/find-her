#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_FingerElongate.generated.h"

/**
 * WITCH 6 — Fingertips elongate when not directly observed.
 *
 * Implementation:
 *   Uses UAnimInstance bone scale override via a custom AnimBP slot node.
 *   When the player is NOT watching (IsPlayerObserving() == false),
 *   the finger bones (index/middle/ring/little *3 each hand) are scaled
 *   up along the bone axis, making fingers visibly longer.
 *
 *   The tell fires continuously — fingers are elongated BETWEEN tell windows
 *   (inverse of other tells). When player looks: fingers snap back instantly.
 *   If player catches a brief transition: clue registered.
 *
 *   BoneScaleAlpha parameter is read by ABP_WomanBase in a
 *   "Transform (Modify) Bone" node chain for all 8 finger bones.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Finger Elongation")
class FINDHER_API UTell_FingerElongate : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_FingerElongate();

    /** Scale multiplier applied to finger length bones. */
    UPROPERTY(EditAnywhere, Category="FingerElongate",
        meta=(ClampMin="1.0", ClampMax="2.5"))
    float ElongateScale = 1.45f;

    /** How fast fingers extend/retract (interp speed). */
    UPROPERTY(EditAnywhere, Category="FingerElongate")
    float InterpSpeed = 8.f;

    UFUNCTION(BlueprintPure, Category="WitchTell")
    float GetCurrentElongateAlpha() const { return CurrentAlpha; }

protected:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

private:
    float CurrentAlpha  = 0.f;
    float TargetAlpha   = 0.f;
};
