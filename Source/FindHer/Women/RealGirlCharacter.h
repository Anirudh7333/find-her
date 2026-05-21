#pragma once

#include "CoreMinimal.h"
#include "Women/WomanCharacter.h"
#include "RealGirlCharacter.generated.h"

class UNiagaraComponent;

/**
 * The one real girl among six identical-looking women.
 * Her differentiators are subtle and behavioral — revealed through clues.
 *
 * VISUAL TELLS (always present, require close observation):
 *   - Small mole on left cheek  (set via material parameter MoleOpacity=1.0)
 *   - Silver pendant necklace   (extra skeletal mesh component on chest socket)
 *   - Slightly warmer skin tone (#FFE8D6 vs witch base #FFF0E8)
 *
 * BEHAVIORAL TELLS (discovered via clue pickups):
 *   1. Avoids eye contact — head subtly turns away when player faces her
 *   2. 0.3s hesitation before cornering (navigation path query delay)
 *   3. Never directly faces the player — always 5-25 degrees offset
 */
UCLASS()
class FINDHER_API ARealGirlCharacter : public AWomanCharacter
{
    GENERATED_BODY()

public:
    ARealGirlCharacter();

    virtual void Tick(float DeltaTime) override;

    // ---- Interaction ----
    UFUNCTION(BlueprintCallable, Category="RealGirl|Interaction")
    void TriggerReachOut();

    UFUNCTION(BlueprintCallable, Category="RealGirl|Interaction")
    void TriggerCallSoftly();

    UFUNCTION(BlueprintPure, Category="RealGirl|Clues")
    bool IsPlayerLookingAtMe() const;

protected:
    virtual void BeginPlay() override;

    // ---- Pendant (extra mesh component) ----
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RealGirl|Appearance")
    USkeletalMeshComponent* PendantMesh;

    // ---- Behavioral tell config ----

    /** Max angle offset from direct player-facing direction (degrees). */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="RealGirl|Behavior",
        meta=(ClampMin="5.0", ClampMax="30.0"))
    float MaxFacingOffset = 18.f;

    /** How quickly she avoids eye contact (interp speed). */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="RealGirl|Behavior")
    float EyeContactAvoidSpeed = 3.f;

    /** Seconds of path delay before cornering. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="RealGirl|Behavior")
    float CornerHesitationDelay = 0.3f;

    // ---- Warm skin constants ----
    static const FLinearColor RealGirlSkinTint;

private:
    void UpdateEyeContactAvoidance(float DeltaTime);
    void ApplyFacingOffset(float DeltaTime);

    float CurrentFacingOffset = 0.f;
    float TargetFacingOffset  = 0.f;
};
