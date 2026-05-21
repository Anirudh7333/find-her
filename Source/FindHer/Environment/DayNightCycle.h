#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Curves/CurveFloat.h"
#include "DayNightCycle.generated.h"

class UDirectionalLightComponent;
class USkyAtmosphereComponent;
class UExponentialHeightFogComponent;
class USkyLightComponent;

UENUM(BlueprintType)
enum class ETimeOfDay : uint8
{
    Dawn        UMETA(DisplayName="Dawn (06:00)"),
    Morning     UMETA(DisplayName="Morning (09:00)"),
    Midday      UMETA(DisplayName="Midday (12:00)"),
    Afternoon   UMETA(DisplayName="Afternoon (15:00)"),
    Sunset      UMETA(DisplayName="Sunset (18:00)"),
    Dusk        UMETA(DisplayName="Dusk (20:00)"),
    Night       UMETA(DisplayName="Night (22:00)"),
    Midnight    UMETA(DisplayName="Midnight (00:00)"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimeOfDayChanged, ETimeOfDay, NewTime);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHourChanged, int32, Hour);

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent), DisplayName="Day Night Cycle")
class FINDHER_API UDayNightCycle : public UActorComponent
{
    GENERATED_BODY()

public:
    UDayNightCycle();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Time queries ----
    UFUNCTION(BlueprintPure, Category="DayNight")
    float GetCurrentHour() const { return CurrentHour; }   // 0.0–24.0

    UFUNCTION(BlueprintPure, Category="DayNight")
    float GetNormalizedTime() const { return CurrentHour / 24.f; }

    UFUNCTION(BlueprintPure, Category="DayNight")
    ETimeOfDay GetTimeOfDay() const;

    UFUNCTION(BlueprintPure, Category="DayNight")
    bool IsNightTime() const { return CurrentHour >= 20.f || CurrentHour < 6.f; }

    UFUNCTION(BlueprintPure, Category="DayNight")
    bool IsRaining() const;

    // ---- Control ----
    UFUNCTION(BlueprintCallable, Category="DayNight")
    void SetTimeOfDay(float Hour);

    UFUNCTION(BlueprintCallable, Category="DayNight")
    void SetTimeScale(float Scale) { TimeScale = Scale; }

    UFUNCTION(BlueprintCallable, Category="DayNight")
    void Pause(bool bPaused) { bPauseCycle = bPaused; }

    // ---- Events ----
    UPROPERTY(BlueprintAssignable, Category="DayNight|Events")
    FOnTimeOfDayChanged OnTimeOfDayChanged;

    UPROPERTY(BlueprintAssignable, Category="DayNight|Events")
    FOnHourChanged OnHourChanged;

    // ---- Config ----

    /** How many real seconds = one in-game hour. Default 60s = 24min real day. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Config")
    float SecondsPerHour = 60.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Config")
    float StartHour = 22.f; // game starts at 10pm

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Config")
    bool bAutoAdvanceTime = true;

    /** Real-time multiplier. 2.0 = twice as fast. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Config",
        meta=(ClampMin="0.1", ClampMax="100.0"))
    float TimeScale = 1.f;

    // ---- Light references (set in Blueprint) ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Lights")
    AActor* SunLightActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Lights")
    AActor* MoonLightActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Lights")
    AActor* SkyLightActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Lights")
    AActor* FogActor;

    // ---- Curves (assign in editor for custom response) ----

    /** Sun pitch angle (degrees) over 24h. Y=-90=midnight, Y=90=noon. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Curves")
    UCurveFloat* SunPitchCurve;

    /** Sun light intensity (lux) over 24h. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Curves")
    UCurveFloat* SunIntensityCurve;

    /** Sky light intensity multiplier over 24h. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Curves")
    UCurveFloat* SkyLightCurve;

    /** Fog density over 24h. Higher at night. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DayNight|Curves")
    UCurveFloat* FogDensityCurve;

protected:
    virtual void BeginPlay() override;

private:
    void UpdateLighting();
    void UpdateSunPosition();
    void UpdateSkyLight();
    void UpdateFog();
    void CheckHourEvents();

    float CurrentHour;
    int32 LastBroadcastHour = -1;
    ETimeOfDay LastTimeOfDay = ETimeOfDay::Night;
    bool  bPauseCycle = false;
};
