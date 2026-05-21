#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "WeatherSystem.generated.h"

UENUM(BlueprintType)
enum class EWeatherState : uint8
{
    Clear       UMETA(DisplayName="Clear"),
    Overcast    UMETA(DisplayName="Overcast"),
    LightRain   UMETA(DisplayName="Light Rain"),
    HeavyRain   UMETA(DisplayName="Heavy Rain"),
    Storm       UMETA(DisplayName="Storm"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, EWeatherState, NewWeather);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWetnessChanged, float, WetnessLevel);  // 0-1

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent), DisplayName="Weather System")
class FINDHER_API UWeatherSystem : public UActorComponent
{
    GENERATED_BODY()

public:
    UWeatherSystem();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Queries ----
    UFUNCTION(BlueprintPure, Category="Weather")
    EWeatherState GetWeatherState() const { return CurrentWeather; }

    UFUNCTION(BlueprintPure, Category="Weather")
    bool IsRaining() const
    {
        return CurrentWeather == EWeatherState::LightRain
            || CurrentWeather == EWeatherState::HeavyRain
            || CurrentWeather == EWeatherState::Storm;
    }

    UFUNCTION(BlueprintPure, Category="Weather")
    float GetWetness() const { return CurrentWetness; }

    UFUNCTION(BlueprintPure, Category="Weather")
    float GetRainIntensity() const { return CurrentRainIntensity; }

    UFUNCTION(BlueprintPure, Category="Weather")
    float GetWindStrength() const { return CurrentWindStrength; }

    // ---- Control ----
    UFUNCTION(BlueprintCallable, Category="Weather")
    void SetWeather(EWeatherState NewWeather, float TransitionTime = 5.f);

    UFUNCTION(BlueprintCallable, Category="Weather")
    void SetRandomWeatherProgression(bool bEnabled) { bAutoProgress = bEnabled; }

    // ---- Events ----
    UPROPERTY(BlueprintAssignable, Category="Weather|Events")
    FOnWeatherChanged OnWeatherChanged;

    UPROPERTY(BlueprintAssignable, Category="Weather|Events")
    FOnWetnessChanged OnWetnessChanged;

    // ---- Niagara VFX ----
    /** NS_Rain particle system — spawned above player, follows camera */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|VFX")
    UNiagaraSystem* RainNiagaraSystem;

    /** NS_RainSplash — small puddle splash impacts */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|VFX")
    UNiagaraSystem* RainSplashSystem;

    /** How high above player to spawn rain emitter (cm) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|VFX",
        meta=(ClampMin="100", ClampMax="2000"))
    float RainSpawnHeight = 800.f;

    // ---- Wet Surface Materials ----
    /**
     * All UMaterialParameterCollections in the level that accept a "Wetness"
     * scalar parameter. Set these in the Blueprint owner.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Materials")
    TArray<UMaterialParameterCollection*> WetMaterialCollections;

    /** Scalar name in each MPC that controls surface wetness [0-1] */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Materials")
    FName WetnessParameterName = TEXT("Wetness");

    /** Scalar name for rain ripple intensity in puddle materials */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Materials")
    FName RainRippleParameterName = TEXT("RainRippleIntensity");

    // ---- Puddle Decals ----
    /** Decal material for rain puddles (M_Puddle_Distort) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Puddles")
    UMaterialInterface* PuddleDecalMaterial;

    /** How many puddle decals to spawn during rain */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Puddles",
        meta=(ClampMin="0", ClampMax="100"))
    int32 MaxPuddles = 40;

    /** Radius around player to scatter puddles */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Puddles",
        meta=(ClampMin="200", ClampMax="5000"))
    float PuddleSpawnRadius = 1500.f;

    // ---- Weather Timing ----
    /** Minimum seconds before weather auto-progresses */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Config")
    float MinWeatherDuration = 120.f;

    /** Maximum seconds before weather auto-progresses */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Config")
    float MaxWeatherDuration = 480.f;

    /** Reference to DayNightCycle — Storm weather more likely at night */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather|Config")
    UActorComponent* DayNightCycleRef;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    // State
    EWeatherState CurrentWeather    = EWeatherState::Clear;
    EWeatherState TargetWeather     = EWeatherState::Clear;
    float CurrentWetness            = 0.f;
    float CurrentRainIntensity      = 0.f;
    float CurrentWindStrength       = 0.f;
    float TransitionAlpha           = 1.f;  // 0=transitioning, 1=settled
    float TransitionDuration        = 5.f;
    float WeatherTimer              = 0.f;
    float NextWeatherChangeTime     = 0.f;
    bool  bAutoProgress             = true;

    // VFX runtime
    UPROPERTY()
    UNiagaraComponent* ActiveRainComponent = nullptr;

    // Puddle decals
    UPROPERTY()
    TArray<UDecalComponent*> ActivePuddles;

    // Internal
    void TickTransition(float DeltaTime);
    void TickRainVFX(float DeltaTime);
    void TickWetness(float DeltaTime);
    void TickAutoProgress(float DeltaTime);

    void ApplyWeatherState(EWeatherState State, float Alpha);
    void SpawnRainComponent();
    void DestroyRainComponent();
    void SpawnPuddleDecals();
    void DespawnPuddleDecals();
    void UpdateMaterialWetness(float Wetness, float RippleIntensity);

    float TargetRainIntensity() const;
    float TargetWetnessRate() const;   // how fast wetness builds
    float TargetDryRate() const;       // how fast it dries
    EWeatherState PickNextWeather() const;
};
