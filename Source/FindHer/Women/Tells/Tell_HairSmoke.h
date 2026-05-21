#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_HairSmoke.generated.h"

class UNiagaraComponent;

/**
 * WITCH 5 — Hair tips occasionally emit faint dark smoke.
 *
 * Implementation:
 *   A UNiagaraComponent (NS_HairTipSmoke) is attached to the head socket.
 *   The system emits from 4 spawn locations mapped to the outer hair tips.
 *   During the tell window:
 *     - Smoke SpawnRate ramps 0 → 15 → 0 particles/second (bell curve)
 *     - Particle color: very dark gray (#1A1A1A) with 0.4 opacity max
 *     - Particle lifetime: 0.8s, upward drift + slight horizontal spread
 *     - Smoke size: tiny (2–4cm), so only noticeable at <3m range
 *
 *   The SetHairTipSmoke() call on WomanCharacter drives a material parameter
 *   that adds a subtle surface darkening to hair tips simultaneously.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Hair Smoke")
class FINDHER_API UTell_HairSmoke : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_HairSmoke();

    UPROPERTY(EditAnywhere, Category="HairSmoke")
    float PeakSpawnRate = 15.f;

protected:
    virtual void BeginPlay() override;
    virtual void OnTellBegin() override;
    virtual void OnTellTick(float DeltaTime, float Progress) override;
    virtual void OnTellEnd() override;

private:
    UPROPERTY()
    UNiagaraComponent* HairSmokeVFX = nullptr;
};
