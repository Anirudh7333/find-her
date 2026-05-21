#include "StaminaComponent.h"

UStaminaComponent::UStaminaComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    CurrentStamina = MaxStamina;
}

void UStaminaComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentStamina = MaxStamina;
}

void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (bIsSprinting && bCanSprint)
    {
        DrainTick(DeltaTime);
    }
    else
    {
        RegenTick(DeltaTime);
    }
}

// ---- Actions -------------------------------------------------------

void UStaminaComponent::StartSprinting()
{
    if (!bCanSprint) return;
    bIsSprinting = true;
    RegenDelayTimer = 0.f;
}

void UStaminaComponent::StopSprinting()
{
    if (!bIsSprinting) return;
    bIsSprinting = false;
    RegenDelayTimer = 0.f;
}

void UStaminaComponent::ConsumeStamina(float Amount)
{
    CurrentStamina = FMath::Clamp(CurrentStamina - Amount, 0.f, MaxStamina);
    BroadcastChange();

    if (CurrentStamina <= 0.f && !bWasDepleted)
    {
        bWasDepleted = true;
        SetCanSprint(false);
        OnStaminaDepleted.Broadcast();
    }
}

void UStaminaComponent::RestoreStamina(float Amount)
{
    CurrentStamina = FMath::Clamp(CurrentStamina + Amount, 0.f, MaxStamina);
    BroadcastChange();
}

// ---- Private helpers -----------------------------------------------

void UStaminaComponent::DrainTick(float DeltaTime)
{
    ConsumeStamina(DrainRate * DeltaTime);
}

void UStaminaComponent::RegenTick(float DeltaTime)
{
    if (CurrentStamina >= MaxStamina) return;

    RegenDelayTimer += DeltaTime;
    if (RegenDelayTimer < RegenDelay) return;

    RestoreStamina(RegenRate * DeltaTime);

    // Re-enable sprint once we recover past the threshold
    if (bWasDepleted && GetStaminaPercent() >= SprintReenableThreshold)
    {
        bWasDepleted = false;
        SetCanSprint(true);
        OnStaminaRestored.Broadcast();
    }
}

void UStaminaComponent::SetCanSprint(bool bNewValue)
{
    if (bCanSprint == bNewValue) return;
    bCanSprint = bNewValue;
    OnSprintAvailabilityChanged.Broadcast(bCanSprint);

    // Force-stop sprinting if we just lost the ability
    if (!bCanSprint && bIsSprinting)
    {
        bIsSprinting = false;
    }
}

void UStaminaComponent::BroadcastChange()
{
    OnStaminaChanged.Broadcast(GetStaminaPercent());
}
