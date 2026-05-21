#pragma once
#include "Women/Tells/WitchTellComponent.h"
#include "Tell_ReflectionGlitch.generated.h"

class USceneCaptureComponent2D;

/**
 * WITCH 3 — Reflection in puddles/mirrors shows a distorted face.
 *
 * Implementation:
 *   A USceneCaptureComponent2D faces the character from below (puddle POV).
 *   A render target (RT_Witch3Reflection) is distorted via material before
 *   being fed to the puddle/mirror material in the level.
 *   During tell window: the DistortionStrength parameter is ramped 0→1→0,
 *   making the reflected face briefly melt/warp.
 *
 * The level's puddle material must sample RT_Witch3Reflection when
 * the player is within range of this character (ID-matched via material).
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Tell: Reflection Glitch")
class FINDHER_API UTell_ReflectionGlitch : public UWitchTellComponent
{
    GENERATED_BODY()
public:
    UTell_ReflectionGlitch();

    UPROPERTY(EditAnywhere, Category="ReflectionGlitch")
    float MaxDistortionStrength = 0.35f;

protected:
    virtual void BeginPlay() override;
    virtual void OnTellBegin() override;
    virtual void OnTellTick(float DeltaTime, float Progress) override;
    virtual void OnTellEnd() override;

private:
    UPROPERTY()
    USceneCaptureComponent2D* ReflectionCapture = nullptr;

    UPROPERTY()
    UMaterialInstanceDynamic* DistortionMID = nullptr;

    void SetDistortion(float Strength);
};
