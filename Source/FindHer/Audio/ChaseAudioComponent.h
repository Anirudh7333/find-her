#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ChaseAudioComponent.generated.h"

class UAudioComponent;
class UStaminaComponent;

/**
 * Manages proximity-driven chase audio.
 *
 * Heartbeat:
 *   Looping SFX_Heartbeat, volume + pitch scale with nearest witch distance.
 *   200m → silent | 50m → faint | 20m → loud | 10m → max intensity
 *
 * Breathing:
 *   Looping SFX_Breathing, intensity driven by stamina depletion.
 *   Full stamina → silent | 50% → audible | 0% → heavy breathing
 *
 * Caught sting:
 *   One-shot SFX_Caught played on witch catch event.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Chase Audio Component")
class FINDHER_API UChaseAudioComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UChaseAudioComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Play one-shot caught sound (called by BTTask_WitchCatch). */
    UFUNCTION(BlueprintCallable, Category="ChaseAudio")
    void PlayCaughtSting();

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ChaseAudio|Sounds")
    USoundBase* HeartbeatSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ChaseAudio|Sounds")
    USoundBase* BreathingSound = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ChaseAudio|Sounds")
    USoundBase* CaughtSound = nullptr;

    /** Distance at which heartbeat starts (cm). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ChaseAudio|Config")
    float HeartbeatStartDist = 5000.f;

    /** Distance at which heartbeat is at maximum volume (cm). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ChaseAudio|Config")
    float HeartbeatMaxDist   = 1000.f;

    /** Max pitch multiplier for heartbeat at closest range. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ChaseAudio|Config",
        meta=(ClampMin="1.0", ClampMax="2.0"))
    float HeartbeatMaxPitch = 1.6f;

    /** Stamina fraction below which breathing becomes audible. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ChaseAudio|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float BreathingStaminaThreshold = 0.5f;

    /** Audio interpolation speed. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ChaseAudio|Config",
        meta=(ClampMin="1.0"))
    float AudioFadeSpeed = 3.f;

private:
    void TickHeartbeat(float DeltaTime);
    void TickBreathing(float DeltaTime);
    float GetNearestWitchDistance() const;

    UPROPERTY()
    UAudioComponent* HeartbeatAC = nullptr;

    UPROPERTY()
    UAudioComponent* BreathingAC = nullptr;

    UPROPERTY()
    UStaminaComponent* Stamina = nullptr;

    float CurrentHeartbeatVolume = 0.f;
    float CurrentHeartbeatPitch  = 1.f;
    float CurrentBreathingVolume = 0.f;

    // Scan for nearest witch every 0.1s, not every frame
    float WitchScanTimer = 0.f;
    float CachedWitchDist = 99999.f;
    static constexpr float WitchScanInterval = 0.1f;
};
