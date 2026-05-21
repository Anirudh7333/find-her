#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/Scene.h"
#include "CinematicPostProcess.generated.h"

class UPostProcessComponent;

UENUM(BlueprintType)
enum class ECinematicGrade : uint8
{
    None,       // Default in-game look — no cinematic color grade
    Nostalgic,  // Opening: warm 35mm, slight overexposure, heavy vignette
    Dream,      // Flashbacks: desaturated edges, high bloom, soft halation
    Horror,     // Wrong girl: cold blue, crushed blacks, high contrast, tight vignette
    Reunion,    // Reunion: golden hour, soft glow, lifted shadows
};

/**
 * Manages post-process color grades during cinematics.
 * Attach to the player character (BP_FindHerCharacter).
 *
 * Creates an unbound UPostProcessComponent with Priority=10 so it overrides
 * world post-process volumes during cinematics, then steps back to Grade::None
 * for gameplay.
 *
 * Also drives screen grain intensity for each grade.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Cinematic Post Process")
class FINDHER_API UCinematicPostProcess : public UActorComponent
{
    GENERATED_BODY()

public:
    UCinematicPostProcess();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /** Transition to a cinematic grade over TransitionSeconds. */
    UFUNCTION(BlueprintCallable, Category="CinematicPP")
    void SetGrade(ECinematicGrade Grade, float TransitionSeconds = 1.0f);

    /** Current grade. */
    UFUNCTION(BlueprintPure, Category="CinematicPP")
    ECinematicGrade GetCurrentGrade() const { return ActiveGrade; }

    // ---- Config ----

    /** Weight of the post-process component during cinematics (0=off, 1=full). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CinematicPP")
    float CinematicBlendWeight = 1.0f;

    /** Weight during gameplay (Grade::None). Low but non-zero keeps subtle grain. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CinematicPP")
    float GameplayBlendWeight = 0.0f;

private:
    void BuildPresets();
    void ApplyLerp(float DeltaTime);

    FPostProcessSettings MakeNostalgicPreset() const;
    FPostProcessSettings MakeDreamPreset()     const;
    FPostProcessSettings MakeHorrorPreset()    const;
    FPostProcessSettings MakeReunionPreset()   const;
    FPostProcessSettings MakeNonePreset()      const;

    static void LerpPostProcess(FPostProcessSettings& Current,
                                const FPostProcessSettings& Target, float Alpha);

    UPROPERTY()
    UPostProcessComponent* PPComponent = nullptr;

    TMap<ECinematicGrade, FPostProcessSettings> Presets;

    FPostProcessSettings CurrentSettings;
    FPostProcessSettings TargetSettings;

    ECinematicGrade ActiveGrade  = ECinematicGrade::None;
    float           LerpAlpha    = 1.f;   // 1 = at target, 0 = start of transition
    float           LerpSpeed    = 1.f;   // 1/TransitionSeconds
    bool            bLerping     = false;
};
