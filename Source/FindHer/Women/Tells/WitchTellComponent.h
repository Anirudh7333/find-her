#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WitchTellComponent.generated.h"

class AWomanCharacter;

/**
 * Abstract base for all 7 witch-tell components.
 * Each witch has exactly one Tell component attached.
 * The tell fires on a configurable random interval and lasts a set duration.
 * Observability is tracked so clue-discovery only registers when player
 * is actually watching.
 */
UCLASS(Abstract, ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent))
class FINDHER_API UWitchTellComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWitchTellComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Queries ----
    UFUNCTION(BlueprintPure, Category="WitchTell")
    bool IsTellActive() const { return bTellActive; }

    UFUNCTION(BlueprintPure, Category="WitchTell")
    float GetTellProgress() const; // 0→1 during active window

    /** True when the tell was observed by the player this cycle. */
    UFUNCTION(BlueprintPure, Category="WitchTell")
    bool WasObservedThisCycle() const { return bObservedThisCycle; }

    // ---- Config ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchTell|Timing")
    float IntervalMin = 6.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchTell|Timing")
    float IntervalMax = 12.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchTell|Timing")
    float TellDuration = 0.2f;

    /** Player must be within this radius to observe the tell. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchTell|Observability")
    float ObserveRadius = 600.f;

    /** Player camera angle threshold (dot product) to observe. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WitchTell|Observability")
    float ObserveDotThreshold = 0.75f;

protected:
    /** Override: activate the specific visual/audio effect for this tell. */
    virtual void OnTellBegin() {}

    /** Override: deactivate the effect. */
    virtual void OnTellEnd() {}

    /** Override: tick the effect each frame during active window. */
    virtual void OnTellTick(float DeltaTime, float Progress) {}

    UPROPERTY()
    AWomanCharacter* OwnerWoman = nullptr;

    bool IsPlayerObserving() const;

    virtual void BeginPlay() override;

    bool bObservedThisCycle = false;

private:
    void BeginPlay_Internal();
    void ScheduleNextTell();
    void StartTell();
    void EndTell();

    float NextTellCountdown = 0.f;
    float TellTimer         = 0.f;
    bool  bTellActive       = false;
};
