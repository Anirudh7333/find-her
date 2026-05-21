#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DarknessManager.generated.h"

class USpotLightComponent;
class UPointLightComponent;
class UPostProcessComponent;

/**
 * Level 4 — Abandoned Subway: Manages darkness and phone flashlight.
 *
 * Place ONE instance in Level 4. Possesses the player's phone-flashlight
 * SpotLight via BeginPlay (attaches to player camera).
 *
 * Phone flashlight battery:
 *   - Drains at BatteryDrainRate% per second while on
 *   - Recharges at BatteryRechargeRate% per second while off
 *   - At 0%: auto-off, minimum battery before reactivation = 15%
 *   - On-screen battery indicator driven via OnBatteryChanged delegate
 *
 * Post-process darkness:
 *   - AutoExposureBias = DarkBias (-4.5) while in dark zones
 *   - Near emergency lights: lerp toward EmergencyLightBias (-1.5)
 *   - Near a static lamp prop: NearLampBias (0.0)
 *
 * AudioNavigation integration:
 *   - Darkness makes the voice echo tell the PRIMARY mechanic
 *   - Witches' visual tells are invisible; only the 48ms voice echo differentiates
 *   - DarknessManager sets MPC_Subway "DarknessLevel" 0→1 which dims witch materials
 */
UCLASS(BlueprintType, Blueprintable)
class FINDHER_API ADarknessManager : public AActor
{
    GENERATED_BODY()

public:
    ADarknessManager();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    /** Toggle flashlight on/off (player input). */
    UFUNCTION(BlueprintCallable, Category="Darkness")
    void ToggleFlashlight();

    UFUNCTION(BlueprintPure, Category="Darkness")
    float GetBatteryPercent() const { return FlashlightBattery; }

    UFUNCTION(BlueprintPure, Category="Darkness")
    bool IsFlashlightOn() const { return bFlashlightOn; }

    /** Current darkness level 0.0 (lit) → 1.0 (pitch black). */
    UFUNCTION(BlueprintPure, Category="Darkness")
    float GetDarknessLevel() const { return CurrentDarknessLevel; }

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBatteryChanged, float, BatteryPercent);
    UPROPERTY(BlueprintAssignable, Category="Darkness")
    FBatteryChanged OnBatteryChanged;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFlashlightToggled, bool, bIsOn);
    UPROPERTY(BlueprintAssignable, Category="Darkness")
    FFlashlightToggled OnFlashlightToggled;

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Battery")
    float BatteryDrainRate    = 4.f;    // % per second while on
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Battery")
    float BatteryRechargeRate = 7.f;    // % per second while off
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Battery")
    float MinBatteryToActivate = 15.f;  // can't turn on if battery below this

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Light")
    float FlashlightIntensity   = 8000.f;   // candela
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Light")
    float FlashlightRange       = 1200.f;   // cm (12m)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|Light")
    float FlashlightConeHalfAngle = 14.f;   // degrees (28° total)

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|PostProcess")
    float DarkBias         = -4.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|PostProcess")
    float EmergencyBias    = -1.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|PostProcess")
    float NearLampBias     = 0.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|PostProcess")
    float EmergencyLightCheckRadius = 800.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Darkness|PostProcess")
    UMaterialParameterCollection* MPC_Subway = nullptr;

private:
    void UpdateFlashlightAttachment();
    void UpdatePostProcess(float DeltaTime);
    void UpdateBattery(float DeltaTime);
    float ComputeTargetExposureBias() const;
    void SetMPCScalar(FName Param, float Value);

    UPROPERTY() USpotLightComponent* FlashlightComp = nullptr;
    UPROPERTY() UPostProcessComponent* PPComp       = nullptr;

    float FlashlightBattery = 100.f;
    bool  bFlashlightOn     = true;
    float CurrentDarknessLevel = 1.f;
    float CurrentExposureBias  = -4.5f;
    float TargetExposureBias   = -4.5f;
    float ExposureLerpSpeed    = 1.5f;

    bool bAttachedToPlayer = false;
};
