#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AdaptiveMusicComponent.generated.h"

class UAudioComponent;
class USoundBase;

/**
 * Adaptive music system using UE5 MetaSounds.
 * Attach to the player character.
 *
 * Drives a single MetaSound asset "MS_MusicMaster" which contains four
 * independently-volume-controlled stems. This component polls witch proximity
 * and maps distance to MetaSound float parameters:
 *
 *   TensionLevel  [0..1]  — string pulses fade in at 50m, full at 20m
 *   ChaseLevel    [0..1]  — percussion/urgency, full at 10m
 *   ReunionTrigger        — one-shot trigger for reunion ending cue
 *   MusicEnabled  [bool]  — mutes/unmutes the master mix
 *
 * MetaSound parameter names (must match MS_MusicMaster input nodes):
 *   "TensionLevel"   → float
 *   "ChaseLevel"     → float
 *   "ReunionTrigger" → trigger
 *   "MusicEnabled"   → bool
 *
 * Phase transitions:
 *   Exploration → Tension  when any witch < TensionStartDist
 *   Tension     → Chase    when any witch < ChaseStartDist
 *   Chase       → Tension  when all witches > ChaseStartDist for 3s
 *   Any         → Reunion  on TriggerReunion() call
 */
UENUM(BlueprintType)
enum class EMusicPhase : uint8
{
    Silent      UMETA(DisplayName="Silent"),
    MainMenu    UMETA(DisplayName="MainMenu"),
    Exploration UMETA(DisplayName="Exploration"),
    Tension     UMETA(DisplayName="Tension"),
    Chase       UMETA(DisplayName="Chase"),
    Caught      UMETA(DisplayName="Caught"),
    Reunion     UMETA(DisplayName="Reunion"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMusicPhaseChanged,
    EMusicPhase, OldPhase, EMusicPhase, NewPhase);

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Adaptive Music Component")
class FINDHER_API UAdaptiveMusicComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAdaptiveMusicComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- External triggers ----

    UFUNCTION(BlueprintCallable, Category="Music")
    void TriggerReunion();

    UFUNCTION(BlueprintCallable, Category="Music")
    void SetMusicEnabled(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Music")
    void ForcePhase(EMusicPhase Phase);

    UFUNCTION(BlueprintPure, Category="Music")
    EMusicPhase GetCurrentPhase() const { return CurrentPhase; }

    // ---- Events ----

    UPROPERTY(BlueprintAssignable, Category="Music|Events")
    FOnMusicPhaseChanged OnMusicPhaseChanged;

    // ---- Asset ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Music|Assets")
    USoundBase* MusicMetaSound = nullptr;

    // ---- Distance thresholds (cm) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Config")
    float TensionStartDist  = 6000.f;   // 60m — tension strings start

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Config")
    float ChaseStartDist    = 2500.f;   // 25m — chase percussion kicks in

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Config")
    float ChaseMaxDist      = 800.f;    // 8m  — max chase intensity

    /** Seconds of no-witch-in-range before transitioning back from Chase. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Config",
        meta=(ClampMin="1.0"))
    float ChaseReleaseDelay = 4.f;

    /** How fast TensionLevel/ChaseLevel parameters interpolate. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Config",
        meta=(ClampMin="0.1"))
    float ParameterInterpSpeed = 1.5f;

    // ---- MetaSound parameter names (must match asset) ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Parameters")
    FName Param_TensionLevel  = FName("TensionLevel");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Parameters")
    FName Param_ChaseLevel    = FName("ChaseLevel");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Parameters")
    FName Param_ReunionTrigger= FName("ReunionTrigger");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Music|Parameters")
    FName Param_MusicEnabled  = FName("MusicEnabled");

private:
    void TickDistanceScan(float DeltaTime);
    void TickPhaseTransition(float DeltaTime);
    void TickParameterInterp(float DeltaTime);
    void SetPhase(EMusicPhase NewPhase);
    float GetNearestWitchDistance() const;
    void SendParameters();

    UPROPERTY()
    UAudioComponent* MusicAC = nullptr;

    EMusicPhase CurrentPhase  = EMusicPhase::Exploration;

    float TensionLevel        = 0.f;    // current
    float ChaseLevel          = 0.f;    // current
    float TargetTensionLevel  = 0.f;
    float TargetChaseLevel    = 0.f;

    float ScanTimer           = 0.f;
    float CachedWitchDist     = 99999.f;
    float ChaseReleaseTimer   = 0.f;

    static constexpr float ScanInterval = 0.2f;
};
