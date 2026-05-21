#include "RealGirlCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/SkeletalMeshComponent.h"

const FLinearColor ARealGirlCharacter::RealGirlSkinTint =
    FLinearColor(1.f, 0.91f, 0.84f, 1.f); // warmer than witch base

ARealGirlCharacter::ARealGirlCharacter()
{
    WomanType    = EWomanType::RealGirl;
    VariantIndex = 0;
    BaseSkinTint = RealGirlSkinTint;

    PendantMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("PendantMesh"));
    PendantMesh->SetupAttachment(GetMesh(), FName("chest_socket"));
    // Assign SM_SilverPendant in Blueprint subclass
}

void ARealGirlCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Mole — opacity set via material parameter on head mesh section
    if (USkeletalMeshComponent* SkelMesh = GetMesh())
    {
        for (int32 i = 0; i < SkelMesh->GetNumMaterials(); ++i)
        {
            if (UMaterialInstanceDynamic* Mat = Cast<UMaterialInstanceDynamic>(SkelMesh->GetMaterial(i)))
                Mat->SetScalarParameterValue(FName("MoleOpacity"), 1.f);
        }
    }

    // Skin tint already set via BaseSkinTint in Super::BeginPlay
}

void ARealGirlCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateEyeContactAvoidance(DeltaTime);
}

// ---- Behavioral tells ---------------------------------------------

void ARealGirlCharacter::UpdateEyeContactAvoidance(float DeltaTime)
{
    if (!IsPlayerLookingAtMe())
    {
        // Not observed — slowly return to neutral
        CurrentFacingOffset = FMath::FInterpTo(CurrentFacingOffset, 0.f,
            DeltaTime, EyeContactAvoidSpeed * 0.3f);
        return;
    }

    // Player IS looking at her — generate a small random avoidance offset
    if (FMath::Abs(TargetFacingOffset) < 3.f)
    {
        TargetFacingOffset = FMath::RandRange(5.f, MaxFacingOffset)
            * (FMath::RandBool() ? 1.f : -1.f);
    }

    CurrentFacingOffset = FMath::FInterpTo(CurrentFacingOffset, TargetFacingOffset,
        DeltaTime, EyeContactAvoidSpeed);

    // Apply to controller rotation offset (subtle head yaw)
    FRotator NewRot = GetActorRotation();
    NewRot.Yaw += CurrentFacingOffset * 0.15f; // very subtle — 15% of offset
    SetActorRotation(NewRot);
}

bool ARealGirlCharacter::IsPlayerLookingAtMe() const
{
    const APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (!PC) return false;

    FVector CamLoc; FRotator CamRot;
    PC->GetPlayerViewPoint(CamLoc, CamRot);

    const FVector ToSelf = (GetActorLocation() - CamLoc).GetSafeNormal();
    const FVector CamFwd = CamRot.Vector();
    const float   Dot    = FVector::DotProduct(CamFwd, ToSelf);

    // Looking at her if within ~30° cone and within 800 units
    return Dot > 0.86f && FVector::Dist(CamLoc, GetActorLocation()) < 800.f;
}

void ARealGirlCharacter::ApplyFacingOffset(float DeltaTime) {}

// ---- Interactions -------------------------------------------------

void ARealGirlCharacter::TriggerReachOut()
{
    // Plays M_RealGirl_ReachOut montage — implemented in Blueprint event
    OnWomanStateChanged.Broadcast(EWomanState::Interacting);
}

void ARealGirlCharacter::TriggerCallSoftly()
{
    // Plays M_RealGirl_CallSoftly montage — implemented in Blueprint event
    OnWomanStateChanged.Broadcast(EWomanState::Interacting);
}
