#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CrowdBlendComponent.generated.h"

/**
 * Level 2 — Night Market: Crowd Blending mechanic.
 * Attach to BP_FindHerCharacter. Active only when Level 2 is loaded.
 *
 * Mechanic: Player stands near ≥ MinNPCsToBlend crowd NPCs and presses Blend
 * (default: Crouch Hold). After BlendTransitionDuration seconds, player is
 * "blended" — detection drops to BlendedDetectionMultiplier (0.05).
 *
 * Breaks automatically if player:
 *   - Sprints (speed > SprintBreakSpeed)
 *   - Opens phone
 *   - Gets farther than BlendBreakRadius from any NPC
 *   - A witch in Chase state is within BreakOnChaseRadius
 *
 * Integration with DetectionComponent:
 *   AWitchAIController reads GetBlendDetectionMultiplier() via:
 *     UCrowdBlendComponent* CBC = PlayerPawn->FindComponentByClass<UCrowdBlendComponent>();
 *     if (CBC) DetectionValue *= CBC->GetBlendDetectionMultiplier();
 *   Add this check in the same block as UHidingComponent in WitchAIController.
 */
UENUM(BlueprintType)
enum class ECrowdBlendState : uint8
{
    Inactive,       // Not blending
    Blending,       // Transitioning in (progress 0→1)
    Blended,        // Fully hidden in crowd
    Exiting,        // Breaking blend (progress 1→0)
};

UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Crowd Blend Component")
class FINDHER_API UCrowdBlendComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCrowdBlendComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Call from enhanced input action (hold Crouch). */
    UFUNCTION(BlueprintCallable, Category="CrowdBlend")
    void RequestBlend();

    /** Call when blend key released or game forces exit. */
    UFUNCTION(BlueprintCallable, Category="CrowdBlend")
    void ExitBlend();

    /** Returns detection multiplier to apply — 1.0 when not blended, ~0.05 when blended. */
    UFUNCTION(BlueprintPure, Category="CrowdBlend")
    float GetBlendDetectionMultiplier() const;

    UFUNCTION(BlueprintPure, Category="CrowdBlend")
    ECrowdBlendState GetBlendState() const { return BlendState; }

    UFUNCTION(BlueprintPure, Category="CrowdBlend")
    float GetBlendProgress() const { return BlendProgress; }

    // ---- Delegates ----

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlendStateChanged, ECrowdBlendState, NewState);
    UPROPERTY(BlueprintAssignable, Category="CrowdBlend")
    FBlendStateChanged OnBlendStateChanged;

    // ---- Config ----

    /** Minimum nearby NPCs with tag "CrowdNPC" to begin blending. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    int32 MinNPCsToBlend = 3;

    /** Radius to count nearby crowd NPCs. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float NPCCheckRadius = 220.f;   // 2.2m

    /** Seconds to fully blend in. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float BlendInDuration = 0.9f;

    /** Seconds to exit blend. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float BlendOutDuration = 0.5f;

    /** Detection multiplier at full blend. 0.05 = 5% chance of detection. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config",
        meta=(ClampMin="0.0", ClampMax="1.0"))
    float BlendedDetectionMultiplier = 0.05f;

    /** If player speed exceeds this, blend breaks. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float SprintBreakSpeed = 450.f;

    /** If a witch in Chase state is within this radius, blend breaks. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float BreakOnChaseRadius = 300.f;

    /** Blend is disabled for this many seconds after a break. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CrowdBlend|Config")
    float BreakCooldown = 4.f;

private:
    bool CanBeginBlend() const;
    bool ShouldBreakBlend() const;
    int32 CountNearbyNPCs() const;
    bool IsChasingWitchNearby() const;
    void SetBlendState(ECrowdBlendState NewState);

    ECrowdBlendState BlendState = ECrowdBlendState::Inactive;
    float BlendProgress = 0.f;     // 0=not blended, 1=fully blended
    float BreakCooldownTimer = 0.f;
};
