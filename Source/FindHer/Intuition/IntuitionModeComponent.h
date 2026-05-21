#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Clues/FindHerClueTypes.h"
#include "IntuitionModeComponent.generated.h"

class UClueSubsystem;
class UNiagaraSystem;
class UNiagaraComponent;
class AWomanCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntuitionStateChanged, bool, bActive);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntuitionCooldownTick, float, RemainingSeconds);

/**
 * Player-side component for Intuition Mode (press Q).
 *
 * When activated:
 *   - World time dilation → 0.3 for ActiveDuration seconds (3s)
 *   - Scans for WomanCharacter actors within ScanRadius
 *   - For each witch: sets CustomDepthStencil to ClueStencil::Witch (red outline)
 *     only if player has a trait that corresponds to that witch's tell type
 *   - For real girl: gold outline (ClueStencil::RealGirl) if 3+ clues collected
 *     + spawns jasmine particle if JasminePerfume trait unlocked
 *   - Outlines cleared when active period ends
 *   - 30s cooldown, shown as arc meter on HUD
 *
 * Requires CustomDepth post-process material on a global PostProcessVolume:
 *   M_IntuitionOutline — reads CustomDepthStencilValue, draws 2px colored edge
 *   Stencil 1 = Red (witch), Stencil 2 = Gold (real girl), Stencil 3 = Dim red
 *
 * Blueprint subclass can override OnIntuitionActivated/Deactivated for camera
 * effects (lens distortion, color grading, vignette).
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Intuition Mode")
class FINDHER_API UIntuitionModeComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UIntuitionModeComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    // ---- Activation ----

    UFUNCTION(BlueprintCallable, Category="Intuition")
    void TryActivate();

    void Deactivate();

    bool IsActive() const { return bActive; }

    UFUNCTION(BlueprintPure, Category="Intuition")
    bool IsOnCooldown() const { return CooldownRemaining > 0.f; }

    UFUNCTION(BlueprintPure, Category="Intuition")
    bool CanActivate() const { return !IsActive() && !IsOnCooldown(); }

    UFUNCTION(BlueprintPure, Category="Intuition")
    float GetCooldownRemaining() const { return FMath::Max(CooldownRemaining, 0.f); }

    UFUNCTION(BlueprintPure, Category="Intuition")
    float GetCooldownPercent() const { return CooldownRemaining / CooldownDuration; }

    UFUNCTION(BlueprintPure, Category="Intuition")
    float GetActiveTimeRemaining() const { return ActiveTimeRemaining; }

    // ---- Events ----

    UPROPERTY(BlueprintAssignable, Category="Intuition|Events")
    FOnIntuitionStateChanged OnIntuitionStateChanged;

    UPROPERTY(BlueprintAssignable, Category="Intuition|Events")
    FOnIntuitionCooldownTick OnCooldownTick;

    // ---- Blueprint events (implement post-process visuals in BP) ----

    UFUNCTION(BlueprintImplementableEvent, Category="Intuition")
    void OnIntuitionActivated();

    UFUNCTION(BlueprintImplementableEvent, Category="Intuition")
    void OnIntuitionDeactivated();

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config",
        meta=(ClampMin="1.0", ClampMax="10.0"))
    float ActiveDuration = 3.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config",
        meta=(ClampMin="5.0", ClampMax="120.0"))
    float CooldownDuration = 30.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config",
        meta=(ClampMin="0.1", ClampMax="1.0"))
    float TimeDilationFactor = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config",
        meta=(ClampMin="500", ClampMax="10000"))
    float ScanRadius = 3000.f;  // 30m scan radius

    /** Min clues to show WITCH outlines (0 = always show suspects) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config")
    int32 MinCluesForWitchOutline = 1;

    /** Min clues before real girl gets gold outline */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config")
    int32 MinCluesForGirlOutline = 3;

    /** Jasmine Niagara system — spawned on real girl when JasminePerfume unlocked */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Intuition|Config")
    UNiagaraSystem* JasmineParticleSystem;

protected:
    virtual void BeginPlay() override;

private:
    bool  bActive              = false;
    float ActiveTimeRemaining  = 0.f;
    float CooldownRemaining    = 0.f;

    // Characters that currently have outlines applied (cleared on deactivate)
    UPROPERTY()
    TArray<AWomanCharacter*> OutlinedCharacters;

    UPROPERTY()
    UNiagaraComponent* SpawnedJasmineVFX;

    void ScanAndApplyOutlines();
    void ClearAllOutlines();
    void ApplyOutlineToCharacter(AWomanCharacter* Woman, EIntuitionOutline OutlineType);
    EIntuitionOutline DetermineOutline(AWomanCharacter* Woman) const;

    // Map witch variant index to which trait the player needs to reveal it
    ERevealedTrait GetTraitForWitchVariant(int32 VariantIndex) const;

    void SpawnJasmineOnRealGirl(AWomanCharacter* RealGirl);
};
