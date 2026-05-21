#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HidingComponent.generated.h"

class UParkourComponent;

UENUM(BlueprintType)
enum class EHideSpotType : uint8
{
    None    UMETA(DisplayName="None"),
    Dumpster UMETA(DisplayName="Dumpster"),  // full hide — 0% detection
    Car      UMETA(DisplayName="Car"),       // crouched behind — 30% detection
    Crowd    UMETA(DisplayName="Crowd"),     // blended in — 60% detection if moving
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHideStateChanged, bool, bIsHiding);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWitchSearchEnded);

/**
 * Manages the player's ability to hide inside/behind props.
 *
 * Hiding types:
 *   Dumpster — press F near a tagged dumpster, enter first-person cramped view,
 *              full cover, witch gives up after 30s search
 *   Car       — crouch behind tagged car, reduced detection
 *   Crowd     — walk into tagged crowd cluster, blended, normal movement restricted
 *
 * A witch within 5m of the dumpster while player is hiding triggers a near-miss
 * event (sound sting + screen vignette) but does NOT auto-catch unless player
 * exits at that moment.
 */
UCLASS(ClassGroup=(FindHer), meta=(BlueprintSpawnableComponent),
    DisplayName="Hiding Component")
class FINDHER_API UHidingComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UHidingComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* Func) override;

    /**
     * Try to enter the nearest valid hiding spot.
     * Returns true if hiding started.
     */
    UFUNCTION(BlueprintCallable, Category="Hiding")
    bool TryHide();

    /** Exit hiding early (player presses F again). */
    UFUNCTION(BlueprintCallable, Category="Hiding")
    void ExitHide();

    UFUNCTION(BlueprintPure, Category="Hiding")
    bool IsHiding() const { return bIsHiding; }

    UFUNCTION(BlueprintPure, Category="Hiding")
    EHideSpotType GetHideSpotType() const { return ActiveSpotType; }

    /** Detection multiplier for current hide spot (0 = invisible, 1 = fully visible). */
    UFUNCTION(BlueprintPure, Category="Hiding")
    float GetDetectionMultiplier() const;

    /** True if a witch is within NearMissDistance of the hiding actor. */
    UFUNCTION(BlueprintPure, Category="Hiding")
    bool IsNearMissActive() const { return bNearMissActive; }

    // ---- Config ----

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hiding|Config")
    float SearchRadius = 200.f;

    /** Witch search timer — after this, witches give up and leave. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hiding|Config",
        meta=(ClampMin="5.0"))
    float WitchSearchDuration = 30.f;

    /** Distance at which a witch can catch player exiting a dumpster. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hiding|Config")
    float NearMissDistance = 500.f;

    /** Suspicion gained per second while witch is nearby during hiding. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Hiding|Config")
    float SuspicionRateNearby = 0.02f;

    // ---- Events ----
    UPROPERTY(BlueprintAssignable, Category="Hiding|Events")
    FOnHideStateChanged OnHideStateChanged;

    UPROPERTY(BlueprintAssignable, Category="Hiding|Events")
    FOnWitchSearchEnded OnWitchSearchEnded;

    // ---- Blueprint hooks for camera/animation ----
    UFUNCTION(BlueprintNativeEvent, Category="Hiding")
    void OnEnterHideSpot(EHideSpotType SpotType, AActor* SpotActor);
    virtual void OnEnterHideSpot_Implementation(EHideSpotType SpotType, AActor* SpotActor) {}

    UFUNCTION(BlueprintNativeEvent, Category="Hiding")
    void OnExitHideSpot(EHideSpotType SpotType);
    virtual void OnExitHideSpot_Implementation(EHideSpotType SpotType) {}

    UFUNCTION(BlueprintNativeEvent, Category="Hiding")
    void OnNearMissTriggered(float WitchDistance);
    virtual void OnNearMissTriggered_Implementation(float WitchDistance) {}

private:
    AActor* FindNearestHideSpot(EHideSpotType& OutType) const;
    void EnterHideSpot(AActor* Spot, EHideSpotType Type);
    void TickHiding(float DeltaTime);
    void CheckNearMiss();
    bool IsWitchNearby(float& OutNearestDistance) const;

    UPROPERTY()
    UParkourComponent* Parkour = nullptr;

    UPROPERTY()
    AActor* ActiveHideActor = nullptr;

    bool bIsHiding = false;
    EHideSpotType ActiveSpotType = EHideSpotType::None;
    float SearchTimer = 0.f;
    bool bNearMissActive = false;
    float NearMissCheckInterval = 0.5f;
    float NearMissCheckTimer    = 0.f;
};
