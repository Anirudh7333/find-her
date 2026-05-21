#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MantleComponent.generated.h"

class UParkourComponent;
class UMotionWarpingComponent;

UENUM(BlueprintType)
enum class EMantleType : uint8
{
    None    UMETA(DisplayName="None"),
    Vault   UMETA(DisplayName="Vault"),   // chest-high obstacle (80–130 cm)
    Mantle  UMETA(DisplayName="Mantle"),  // tall ledge (130–260 cm)
};

/**
 * Handles chest-high vault and tall ledge mantle.
 * Requires UMotionWarpingComponent on the character.
 * Motion Warp target name: "MantleTarget"
 *
 * TryMantle() is called from jump or interact input when moving toward geometry.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Mantle Component")
class FINDHER_API UMantleComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMantleComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /**
     * Call on jump/interact input when moving toward a wall.
     * Returns true if a mantle was initiated.
     */
    UFUNCTION(BlueprintCallable, Category="Mantle")
    bool TryMantle();

    UFUNCTION(BlueprintPure, Category="Mantle")
    bool IsMantling() const { return bIsMantling; }

    UFUNCTION(BlueprintPure, Category="Mantle")
    EMantleType GetMantleType() const { return ActiveMantleType; }

    // ---- Config ----

    /** Max forward distance to search for a mantleable wall. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float ForwardTraceDistance = 120.f;

    /** Minimum ledge height to consider (below = not a ledge). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float LedgeMinHeight = 80.f;

    /** Maximum ledge height for vault (above = full mantle). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float VaultMaxHeight = 130.f;

    /** Maximum ledge height for full mantle. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float MantleMaxHeight = 260.f;

    /** Duration of the mantle animation lock (seconds). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float MantleDuration = 0.65f;

    /** Duration of the vault animation lock (seconds). */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    float VaultDuration = 0.45f;

    /** Name of the Motion Warping target set during mantle. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mantle|Config")
    FName WarpTargetName = FName("MantleTarget");

    /** Vault montage — played on chest-high objects. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mantle|Animations")
    UAnimMontage* VaultMontage = nullptr;

    /** Mantle montage — played on tall ledges. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mantle|Animations")
    UAnimMontage* MantleMontage = nullptr;

    // ---- Event (Blueprint override for VFX/SFX) ----
    UFUNCTION(BlueprintNativeEvent, Category="Mantle")
    void OnMantleStarted(EMantleType Type, const FVector& TargetLocation);
    virtual void OnMantleStarted_Implementation(EMantleType Type, const FVector& TargetLocation) {}

private:
    bool TraceForLedge(FVector& OutLedgeTop, EMantleType& OutType) const;
    void ExecuteMantle(const FVector& LedgeTop, EMantleType Type);
    void EndMantle();

    UPROPERTY()
    UParkourComponent* Parkour = nullptr;

    UPROPERTY()
    UMotionWarpingComponent* MotionWarping = nullptr;

    bool bIsMantling = false;
    EMantleType ActiveMantleType = EMantleType::None;
    float MantleTimer = 0.f;
    float ActiveMantleDuration = 0.f;
};
