#include "FindHerCharacter.h"
#include "StaminaComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "InputModifiers.h"
#include "MotionWarpingComponent.h"
#include "DrawDebugHelpers.h"

AFindHerCharacter::AFindHerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
    GetCharacterMovement()->JumpZVelocity = 600.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = JogSpeed;
    GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
    GetCharacterMovement()->NavAgentProps.bCanCrouch = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = NormalArmLength;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = CameraLagSpeed;
    CameraBoom->CameraLagMaxDistance = 80.f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    StaminaComponent = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));

    MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarping"));
}

void AFindHerCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Build runtime input if no Blueprint assets are assigned
    if (!DefaultMappingContext)
        CreateFallbackInputMappings();

    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }

    StaminaComponent->OnStaminaDepleted.AddDynamic(this, &AFindHerCharacter::HandleSprintStop);
}

void AFindHerCharacter::CreateFallbackInputMappings()
{
    UInputMappingContext* IMC = NewObject<UInputMappingContext>(this, TEXT("IMC_Fallback"));

    auto MakeAction = [&](FName Name, EInputActionValueType Type) -> UInputAction*
    {
        UInputAction* IA = NewObject<UInputAction>(this, Name);
        IA->ValueType = Type;
        return IA;
    };

    auto AddSwizzle = [&](FEnhancedActionKeyMapping& M, EInputAxisSwizzle Order)
    {
        UInputModifierSwizzleAxis* Mod = NewObject<UInputModifierSwizzleAxis>(IMC);
        Mod->Order = Order;
        M.Modifiers.Add(Mod);
    };

    auto AddNegate = [&](FEnhancedActionKeyMapping& M)
    {
        UInputModifierNegate* Mod = NewObject<UInputModifierNegate>(IMC);
        M.Modifiers.Add(Mod);
    };

    // Move (WASD → 2D axis)
    IA_Move   = MakeAction(TEXT("IA_Move"),   EInputActionValueType::Axis2D);
    { FEnhancedActionKeyMapping& M = IMC->MapKey(IA_Move, EKeys::W); AddSwizzle(M, EInputAxisSwizzle::YXZ); }
    { FEnhancedActionKeyMapping& M = IMC->MapKey(IA_Move, EKeys::S); AddSwizzle(M, EInputAxisSwizzle::YXZ); AddNegate(M); }
    IMC->MapKey(IA_Move, EKeys::D);
    { FEnhancedActionKeyMapping& M = IMC->MapKey(IA_Move, EKeys::A); AddNegate(M); }

    // Look (mouse → 2D axis)
    IA_Look   = MakeAction(TEXT("IA_Look"),   EInputActionValueType::Axis2D);
    IMC->MapKey(IA_Look, EKeys::Mouse2D);

    // Buttons
    IA_Jump      = MakeAction(TEXT("IA_Jump"),      EInputActionValueType::Boolean);
    IA_Sprint    = MakeAction(TEXT("IA_Sprint"),    EInputActionValueType::Boolean);
    IA_Crouch    = MakeAction(TEXT("IA_Crouch"),    EInputActionValueType::Boolean);
    IA_Slide     = MakeAction(TEXT("IA_Slide"),     EInputActionValueType::Boolean);
    IA_Interact  = MakeAction(TEXT("IA_Interact"),  EInputActionValueType::Boolean);
    IA_Hide      = MakeAction(TEXT("IA_Hide"),      EInputActionValueType::Boolean);
    IA_ViewClues = MakeAction(TEXT("IA_ViewClues"), EInputActionValueType::Boolean);
    IA_Accuse    = MakeAction(TEXT("IA_Accuse"),    EInputActionValueType::Boolean);

    IMC->MapKey(IA_Jump,      EKeys::SpaceBar);
    IMC->MapKey(IA_Sprint,    EKeys::LeftShift);
    IMC->MapKey(IA_Crouch,    EKeys::C);
    IMC->MapKey(IA_Slide,     EKeys::LeftControl);
    IMC->MapKey(IA_Interact,  EKeys::E);
    IMC->MapKey(IA_Hide,      EKeys::H);
    IMC->MapKey(IA_ViewClues, EKeys::Tab);
    IMC->MapKey(IA_Accuse,    EKeys::F);

    DefaultMappingContext = IMC;
}

void AFindHerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateMovementState();

    // Smooth camera arm length toward target
    float TargetArm = (MovementState == EPlayerMovementState::Sprinting)
        ? SprintArmLength : NormalArmLength;
    CameraBoom->TargetArmLength = FMath::FInterpTo(
        CameraBoom->TargetArmLength, TargetArm, DeltaTime, 4.f);
}

// ---- Input ---------------------------------------------------------

void AFindHerCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent)
{
    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InInputComponent))
    {
        EIC->BindAction(IA_Move,     ETriggerEvent::Triggered, this, &AFindHerCharacter::HandleMove);
        EIC->BindAction(IA_Look,     ETriggerEvent::Triggered, this, &AFindHerCharacter::HandleLook);
        EIC->BindAction(IA_Jump,     ETriggerEvent::Started,   this, &AFindHerCharacter::HandleJump);
        EIC->BindAction(IA_Jump,     ETriggerEvent::Completed, this, &AFindHerCharacter::HandleStopJumping);
        EIC->BindAction(IA_Sprint,   ETriggerEvent::Started,   this, &AFindHerCharacter::HandleSprintStart);
        EIC->BindAction(IA_Sprint,   ETriggerEvent::Completed, this, &AFindHerCharacter::HandleSprintStop);
        EIC->BindAction(IA_Crouch,   ETriggerEvent::Started,   this, &AFindHerCharacter::HandleCrouchToggle);
        EIC->BindAction(IA_Slide,    ETriggerEvent::Started,   this, &AFindHerCharacter::HandleSlide);
        EIC->BindAction(IA_Interact, ETriggerEvent::Started,   this, &AFindHerCharacter::HandleInteract);
        EIC->BindAction(IA_Hide,     ETriggerEvent::Started,   this, &AFindHerCharacter::HandleHide);
        EIC->BindAction(IA_ViewClues,ETriggerEvent::Started,   this, &AFindHerCharacter::HandleViewClues);
        EIC->BindAction(IA_Accuse,   ETriggerEvent::Started,   this, &AFindHerCharacter::HandleAccuse);
    }
}

void AFindHerCharacter::HandleMove(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    if (!Controller || Axis.IsNearlyZero()) return;

    // Check for vault/climb opportunity on forward input
    if (Axis.Y > 0.5f)
    {
        TryVault();
        TryClimb();
    }

    const FRotator YawOnly(0.f, Controller->GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::X), Axis.Y);
    AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::Y), Axis.X);
}

void AFindHerCharacter::HandleLook(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    AddControllerYawInput(Axis.X);
    AddControllerPitchInput(Axis.Y);
}

void AFindHerCharacter::HandleJump()
{
    if (bIsSliding)
    {
        bIsSliding = false;
        UnCrouch();
    }
    Jump();
}

void AFindHerCharacter::HandleStopJumping()
{
    StopJumping();
}

void AFindHerCharacter::HandleSprintStart()
{
    bWantsToSprint = true;
    if (StaminaComponent->CanSprint())
    {
        StaminaComponent->StartSprinting();
        SetMovementState(EPlayerMovementState::Sprinting);
        ApplySpeedFromState();
    }
}

void AFindHerCharacter::HandleSprintStop()
{
    bWantsToSprint = false;
    StaminaComponent->StopSprinting();
    UpdateMovementState();
    ApplySpeedFromState();
}

void AFindHerCharacter::HandleCrouchToggle()
{
    if (GetCharacterMovement()->IsCrouching())
        UnCrouch();
    else
        Crouch();
}

void AFindHerCharacter::HandleSlide()
{
    // Slide requires sprinting and minimum speed
    if (MovementState != EPlayerMovementState::Sprinting) return;
    if (GetVelocity().Size() < SlideMinSpeed) return;
    if (bIsSliding) return;

    bIsSliding = true;
    SlideTimer = 0.f;
    Crouch();
    SetMovementState(EPlayerMovementState::Sliding);

    // Launch a forward impulse for the slide feel
    const FVector SlideDir = GetActorForwardVector();
    GetCharacterMovement()->AddImpulse(SlideDir * 400.f, true);
}

void AFindHerCharacter::HandleInteract()
{
    // Implemented in Blueprint subclass via event
    OnMovementStateChanged.Broadcast(MovementState);
}

void AFindHerCharacter::HandleHide()  {}
void AFindHerCharacter::HandleViewClues() {}
void AFindHerCharacter::HandleAccuse() {}

// ---- Parkour -------------------------------------------------------

void AFindHerCharacter::TryVault()
{
    if (MovementState != EPlayerMovementState::Sprinting &&
        MovementState != EPlayerMovementState::Jogging) return;

    const FVector Start = GetActorLocation();
    const FVector End   = Start + GetActorForwardVector() * VaultTraceDistance;

    FHitResult WallHit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (!GetWorld()->LineTraceSingleByChannel(WallHit, Start, End,
        ECC_WorldStatic, Params)) return;

    // Check there's clearance above the obstacle
    const FVector OverStart = WallHit.ImpactPoint + FVector(0, 0, VaultMaxHeight);
    const FVector OverEnd   = OverStart + GetActorForwardVector() * 60.f;

    FHitResult OverHit;
    if (GetWorld()->LineTraceSingleByChannel(OverHit, OverStart, OverEnd,
        ECC_WorldStatic, Params)) return; // blocked — too high to vault

    // Set Motion Warping target and play montage via Blueprint event
    const FVector WarpTarget = WallHit.ImpactPoint
        + GetActorForwardVector() * 50.f
        + FVector(0, 0, 10.f);

    MotionWarpingComponent->AddOrUpdateWarpTargetFromLocation(
        FName("VaultTarget"), WarpTarget);

    SetMovementState(EPlayerMovementState::Vaulting);
}

void AFindHerCharacter::TryClimb()
{
    if (MovementState == EPlayerMovementState::InAir) return;

    const FVector Start  = GetActorLocation() + FVector(0, 0, 50.f);
    const FVector End    = Start + GetActorForwardVector() * ClimbTraceDistance;

    FHitResult WallHit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (!GetWorld()->LineTraceSingleByChannel(WallHit, Start, End,
        ECC_WorldStatic, Params)) return;

    // Top-of-wall trace
    const FVector LedgeStart = WallHit.ImpactPoint + FVector(0, 0, ClimbMaxHeight);
    FHitResult LedgeHit;
    if (!GetWorld()->LineTraceSingleByChannel(LedgeHit, LedgeStart,
        LedgeStart - FVector(0, 0, ClimbMaxHeight + 10.f), ECC_WorldStatic, Params)) return;

    MotionWarpingComponent->AddOrUpdateWarpTargetFromLocation(
        FName("ClimbTarget"), LedgeHit.ImpactPoint);

    SetMovementState(EPlayerMovementState::Climbing);
}

// ---- State ---------------------------------------------------------

void AFindHerCharacter::UpdateMovementState()
{
    if (bIsSliding)
    {
        SlideTimer += GetWorld()->GetDeltaSeconds();
        if (SlideTimer >= SlideDuration)
        {
            bIsSliding = false;
            UnCrouch();
        }
        return;
    }

    if (MovementState == EPlayerMovementState::Vaulting ||
        MovementState == EPlayerMovementState::Climbing) return;

    const float Speed = GetVelocity().Size();
    const bool bInAir = GetCharacterMovement()->IsFalling();
    const bool bCrouching = GetCharacterMovement()->IsCrouching();

    EPlayerMovementState NewState;

    if (bInAir)
        NewState = EPlayerMovementState::InAir;
    else if (bCrouching)
        NewState = EPlayerMovementState::Crouching;
    else if (bWantsToSprint && StaminaComponent->CanSprint() && Speed > JogSpeed * 0.5f)
        NewState = EPlayerMovementState::Sprinting;
    else if (Speed > WalkSpeed * 0.5f)
        NewState = EPlayerMovementState::Jogging;
    else if (Speed > 5.f)
        NewState = EPlayerMovementState::Walking;
    else
        NewState = EPlayerMovementState::Idle;

    SetMovementState(NewState);
    ApplySpeedFromState();
}

void AFindHerCharacter::SetMovementState(EPlayerMovementState NewState)
{
    if (MovementState == NewState) return;
    MovementState = NewState;
    OnMovementStateChanged.Broadcast(MovementState);
}

void AFindHerCharacter::ApplySpeedFromState()
{
    float NewSpeed = JogSpeed;
    switch (MovementState)
    {
        case EPlayerMovementState::Walking:   NewSpeed = WalkSpeed;   break;
        case EPlayerMovementState::Jogging:   NewSpeed = JogSpeed;    break;
        case EPlayerMovementState::Sprinting: NewSpeed = SprintSpeed; break;
        case EPlayerMovementState::Crouching: NewSpeed = CrouchSpeed; break;
        default: break;
    }
    GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
}

// ---- Queries -------------------------------------------------------

float AFindHerCharacter::GetSpeed() const
{
    return GetVelocity().Size();
}

float AFindHerCharacter::GetDirection() const
{
    if (GetVelocity().IsNearlyZero()) return 0.f;
    const FRotator ActorRot = GetActorRotation();
    const FRotator VelRot   = GetVelocity().Rotation();
    float Delta = VelRot.Yaw - ActorRot.Yaw;
    while (Delta > 180.f)  Delta -= 360.f;
    while (Delta < -180.f) Delta += 360.f;
    return Delta;
}

bool AFindHerCharacter::IsMoving() const
{
    return GetVelocity().SizeSquared() > 25.f;
}

void AFindHerCharacter::Landed(const FHitResult& Hit)
{
    Super::Landed(Hit);
    SetMovementState(EPlayerMovementState::Idle);
}
