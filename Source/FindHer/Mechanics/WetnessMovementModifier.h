#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Audio/FootstepComponent.h"
#include "WetnessMovementModifier.generated.h"

class UCharacterMovementComponent;
class ALightningRevealSystem;

/**
 * Level 3 — Rainy Rooftops: Slippery surface modifier.
 * Attach to BP_FindHerCharacter alongside FootstepComponent.
 *
 * Periodically sweeps the surface below the player; if it's a wet surface
 * (Metal or Concrete during rain) applies reduced friction and capped walk speed.
 *
 * Also listens to ALightningRevealSystem::OnLightningStrike for camera haptic feedback.
 *
 * Surface wetness table (slipperiest to least):
 *   Metal   → BrakingFriction 0.25, MaxWalkSpeed 380
 *   Concrete → BrakingFriction 0.5,  MaxWalkSpeed 450
 *   Wood    → BrakingFriction 0.7,  MaxWalkSpeed 490
 *   Gravel  → BrakingFriction 0.9,  MaxWalkSpeed 520  (retains grip)
 *   Grass   → BrakingFriction 0.8,  MaxWalkSpeed 500
 *   Others  → no modification
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Wetness Movement Modifier")
class FINDHER_API UWetnessMovementModifier : public UActorComponent
{
    GENERATED_BODY()

public:
    UWetnessMovementModifier();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Enable/disable this modifier (disable in non-rain levels). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wetness")
    bool bWetnessActive = true;

    /** Multiplier on slipperiness. 1.0 = normal rain. 1.5 = heavy downpour. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wetness")
    float RainIntensityScale = 1.0f;

    /** Seconds between surface checks. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wetness")
    float SurfaceCheckInterval = 0.15f;

    /** Delay after leaving wet surface before friction is fully restored. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wetness")
    float DryRecoveryTime = 1.2f;

    /** Reference to level's LightningRevealSystem for strike camera feedback. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wetness")
    ALightningRevealSystem* LightningSystem = nullptr;

private:
    void CheckSurface();
    void ApplyWetnessParams(float BrakingFriction, float MaxWalkSpeed);
    void RestoreDefaultParams();

    UFUNCTION() void OnLightningStrikeReceived();

    UCharacterMovementComponent* Movement = nullptr;

    float OriginalBrakingFriction     = 2.0f;
    float OriginalMaxWalkSpeed        = 600.f;
    bool  bOnWetSurface               = false;
    float DryTimer                    = 0.f;
    float SurfaceCheckTimer           = 0.f;
};
