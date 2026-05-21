#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float, NewStaminaPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaDepleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaRestored);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSprintAvailabilityChanged, bool, bCanSprint);

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent), DisplayName="Stamina Component")
class FINDHER_API UStaminaComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UStaminaComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

    // ---- Actions ----
    UFUNCTION(BlueprintCallable, Category="Stamina")
    void StartSprinting();

    UFUNCTION(BlueprintCallable, Category="Stamina")
    void StopSprinting();

    UFUNCTION(BlueprintCallable, Category="Stamina")
    void ConsumeStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category="Stamina")
    void RestoreStamina(float Amount);

    // ---- Queries ----
    UFUNCTION(BlueprintPure, Category="Stamina")
    float GetCurrentStamina() const { return CurrentStamina; }

    UFUNCTION(BlueprintPure, Category="Stamina")
    float GetMaxStamina() const { return MaxStamina; }

    UFUNCTION(BlueprintPure, Category="Stamina")
    float GetStaminaPercent() const { return CurrentStamina / MaxStamina; }

    UFUNCTION(BlueprintPure, Category="Stamina")
    bool CanSprint() const { return bCanSprint; }

    UFUNCTION(BlueprintPure, Category="Stamina")
    bool IsSprinting() const { return bIsSprinting; }

    /** True when stamina is below ShowBarThreshold — drives HUD visibility. */
    UFUNCTION(BlueprintPure, Category="Stamina")
    bool ShouldShowBar() const { return GetStaminaPercent() < ShowBarThreshold; }

    // ---- Events ----
    UPROPERTY(BlueprintAssignable, Category="Stamina|Events")
    FOnStaminaChanged OnStaminaChanged;

    UPROPERTY(BlueprintAssignable, Category="Stamina|Events")
    FOnStaminaDepleted OnStaminaDepleted;

    /** Fired when stamina recovers from 0 back to SprintReenableThreshold. */
    UPROPERTY(BlueprintAssignable, Category="Stamina|Events")
    FOnStaminaRestored OnStaminaRestored;

    UPROPERTY(BlueprintAssignable, Category="Stamina|Events")
    FOnSprintAvailabilityChanged OnSprintAvailabilityChanged;

protected:
    virtual void BeginPlay() override;

private:
    void DrainTick(float DeltaTime);
    void RegenTick(float DeltaTime);
    void SetCanSprint(bool bNewValue);
    void BroadcastChange();

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="1.0"))
    float MaxStamina = 100.f;

    /** Stamina drained per second while sprinting. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="0.0"))
    float DrainRate = 20.f;

    /** Stamina regenerated per second while walking or idle. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="0.0"))
    float RegenRate = 15.f;

    /** Seconds of non-sprinting required before regen begins. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="0.0"))
    float RegenDelay = 1.5f;

    /**
     * Sprint re-enables only after stamina recovers to this fraction.
     * Prevents rapid sprint-stop-sprint flicker at low stamina.
     */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="1.0"))
    float SprintReenableThreshold = 0.20f;

    /**
     * Stamina bar becomes visible when stamina falls below this fraction.
     * Keeps HUD clean when the player is healthy.
     */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina|Config",
        meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="1.0"))
    float ShowBarThreshold = 0.70f;

    // ---- Runtime state ----
    float CurrentStamina;
    float RegenDelayTimer = 0.f;
    bool bIsSprinting = false;
    bool bCanSprint = true;
    bool bWasDepleted = false;
};
