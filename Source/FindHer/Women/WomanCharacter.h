#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "WomanCharacter.generated.h"

class UNiagaraComponent;
class UAudioComponent;
class UWitchTellComponent;

UENUM(BlueprintType)
enum class EWomanType : uint8
{
    RealGirl  UMETA(DisplayName="Real Girl"),
    Witch     UMETA(DisplayName="Witch"),
};

UENUM(BlueprintType)
enum class EWomanState : uint8
{
    Idle        UMETA(DisplayName="Idle"),
    Walking     UMETA(DisplayName="Walking"),
    Running     UMETA(DisplayName="Running"),
    Interacting UMETA(DisplayName="Interacting"),
    Fleeing     UMETA(DisplayName="Fleeing"),   // real girl only
    Chasing     UMETA(DisplayName="Chasing"),   // witches only
    Revealing   UMETA(DisplayName="Revealing"), // witch reveal sequence
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWomanStateChanged, EWomanState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWitchRevealed);

/**
 * Base class shared by RealGirlCharacter and all WitchCharacter variants.
 * Handles appearance, shared locomotion, and the reveal system.
 * All 8 instances use the same MetaHuman mesh — differentiation is
 * purely through material parameters, VFX, and behavioral Blueprint logic.
 */
UCLASS(Abstract)
class FINDHER_API AWomanCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AWomanCharacter();

    virtual void Tick(float DeltaTime) override;

    // ---- Identity ----
    UFUNCTION(BlueprintPure, Category="Woman|Identity")
    EWomanType GetWomanType() const { return WomanType; }

    UFUNCTION(BlueprintPure, Category="Woman|Identity")
    EWomanState GetWomanState() const { return WomanState; }

    UFUNCTION(BlueprintPure, Category="Woman|Identity")
    int32 GetVariantIndex() const { return VariantIndex; }

    // ---- Reveal ----
    /** Called when player correctly accuses this character as a witch. */
    UFUNCTION(BlueprintCallable, Category="Woman|Reveal")
    void TriggerReveal();

    /** True during the reveal animation window. */
    UFUNCTION(BlueprintPure, Category="Woman|Reveal")
    bool IsRevealing() const { return bIsRevealing; }

    UPROPERTY(BlueprintAssignable, Category="Woman|Events")
    FOnWomanStateChanged OnWomanStateChanged;

    UPROPERTY(BlueprintAssignable, Category="Woman|Events")
    FOnWitchRevealed OnWitchRevealed;

    // ---- Material interface (called by child classes & game systems) ----
    UFUNCTION(BlueprintCallable, Category="Woman|Appearance")
    void SetSkinToneTint(FLinearColor Tint);

    UFUNCTION(BlueprintCallable, Category="Woman|Appearance")
    void SetEyeGlowIntensity(float Intensity);   // 0 = normal, 1 = full green glow

    UFUNCTION(BlueprintCallable, Category="Woman|Appearance")
    void SetCrackProgress(float Alpha);           // 0 = normal face, 1 = fully cracked

    UFUNCTION(BlueprintCallable, Category="Woman|Appearance")
    void SetHairTipSmoke(float Intensity);

protected:
    virtual void BeginPlay() override;
    void SetWomanState(EWomanState NewState);

    // ---- Shared VFX components (present on all variants) ----

    /** Crack/reveal effect. Intensity driven by SetCrackProgress(). */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="VFX")
    UNiagaraComponent* NS_RevealCrack;

    /** Black smoke around the body during reveal. */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="VFX")
    UNiagaraComponent* NS_RevealSmoke;

    /** Eye glow — dormant on real girl, activates on witches during reveal. */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="VFX")
    UNiagaraComponent* NS_EyeGlow;

    // ---- Config (set in each subclass constructor) ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Woman|Config")
    EWomanType WomanType = EWomanType::Witch;

    /** 0 = Real Girl. 1-7 = Witch variants. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Woman|Config",
        meta=(ClampMin="0", ClampMax="7"))
    int32 VariantIndex = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Woman|Config")
    FLinearColor BaseSkinTint = FLinearColor(1.f, 0.92f, 0.84f, 1.f);

    // ---- Reveal timing ----
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Woman|Reveal")
    float RevealDuration = 3.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Woman|Reveal")
    UCurveFloat* RevealCrackCurve;  // set in editor; drives SetCrackProgress

private:
    EWomanState WomanState = EWomanState::Idle;
    bool bIsRevealing = false;
    float RevealTimer = 0.f;

    /** Cached dynamic material instances — one per mesh section. */
    UPROPERTY()
    TArray<UMaterialInstanceDynamic*> DynMaterials;

    void InitDynamicMaterials();
    void TickReveal(float DeltaTime);
};
