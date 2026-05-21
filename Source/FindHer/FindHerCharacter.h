#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "FindHerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UStaminaComponent;
class UMotionWarpingComponent;
class UNiagaraComponent;

UENUM(BlueprintType)
enum class EPlayerMovementState : uint8
{
    Idle        UMETA(DisplayName="Idle"),
    Walking     UMETA(DisplayName="Walking"),
    Jogging     UMETA(DisplayName="Jogging"),
    Sprinting   UMETA(DisplayName="Sprinting"),
    Crouching   UMETA(DisplayName="Crouching"),
    Sliding     UMETA(DisplayName="Sliding"),
    Vaulting    UMETA(DisplayName="Vaulting"),
    Climbing    UMETA(DisplayName="Climbing"),
    InAir       UMETA(DisplayName="In Air"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovementStateChanged,
    EPlayerMovementState, NewState);

UCLASS(config=Game)
class FINDHER_API AFindHerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AFindHerCharacter();

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
    virtual void Landed(const FHitResult& Hit) override;

    // ---- Accessors ----
    UFUNCTION(BlueprintPure, Category="FindHer|Character")
    EPlayerMovementState GetMovementState() const { return MovementState; }

    UFUNCTION(BlueprintPure, Category="FindHer|Character")
    float GetSpeed() const;

    UFUNCTION(BlueprintPure, Category="FindHer|Character")
    float GetDirection() const;

    UFUNCTION(BlueprintPure, Category="FindHer|Character")
    bool IsMoving() const;

    UFUNCTION(BlueprintPure, Category="FindHer|Character")
    UStaminaComponent* GetStaminaComponent() const { return StaminaComponent; }

    // ---- Events ----
    UPROPERTY(BlueprintAssignable, Category="FindHer|Events")
    FOnMovementStateChanged OnMovementStateChanged;

protected:
    virtual void BeginPlay() override;

    // ---- Input handlers ----
    void HandleMove(const FInputActionValue& Value);
    void HandleLook(const FInputActionValue& Value);
    void HandleJump();
    void HandleStopJumping();
    void HandleSprintStart();
    UFUNCTION()
    void HandleSprintStop();
    void HandleCrouchToggle();
    void HandleSlide();
    void HandleInteract();
    void HandleHide();
    void HandleViewClues();
    void HandleAccuse();

    // ---- Movement helpers ----
    void TryVault();
    void TryClimb();
    void UpdateMovementState();
    void ApplySpeedFromState();
    void SetMovementState(EPlayerMovementState NewState);
    void CreateFallbackInputMappings();

    // ---- Camera ----
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
        meta=(AllowPrivateAccess="true"))
    USpringArmComponent* CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera",
        meta=(AllowPrivateAccess="true"))
    UCameraComponent* FollowCamera;

    // ---- Components ----
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components",
        meta=(AllowPrivateAccess="true"))
    UStaminaComponent* StaminaComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components",
        meta=(AllowPrivateAccess="true"))
    UMotionWarpingComponent* MotionWarpingComponent;

    // ---- Enhanced Input ----
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Move;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Look;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Jump;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Sprint;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Crouch;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Slide;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Interact;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Hide;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_ViewClues;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input",
        meta=(AllowPrivateAccess="true"))
    UInputAction* IA_Accuse;

    // ---- Speed Config ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed")
    float WalkSpeed = 200.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed")
    float JogSpeed = 450.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed")
    float SprintSpeed = 800.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Speed")
    float CrouchSpeed = 150.f;

    // ---- Vault / Climb Config ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Parkour")
    float VaultTraceDistance = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Parkour")
    float VaultMaxHeight = 120.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Parkour")
    float ClimbTraceDistance = 80.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Parkour")
    float ClimbMaxHeight = 250.f;

    // ---- Camera Config ----
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    float NormalArmLength = 350.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    float SprintArmLength = 420.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    float CameraLagSpeed = 8.f;

private:
    EPlayerMovementState MovementState = EPlayerMovementState::Idle;
    bool bWantsToSprint = false;
    bool bIsSliding = false;
    float SlideTimer = 0.f;

    static constexpr float SlideMinSpeed = 350.f;
    static constexpr float SlideDuration = 0.9f;
};
