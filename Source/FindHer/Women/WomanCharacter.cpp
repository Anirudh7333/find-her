#include "WomanCharacter.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AWomanCharacter::AWomanCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCharacterMovement()->MaxWalkSpeed = 280.f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 360.f, 0.f);

    // VFX — all dormant until triggered
    NS_RevealCrack = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NS_RevealCrack"));
    NS_RevealCrack->SetupAttachment(GetMesh(), FName("head"));
    NS_RevealCrack->SetAutoActivate(false);

    NS_RevealSmoke = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NS_RevealSmoke"));
    NS_RevealSmoke->SetupAttachment(RootComponent);
    NS_RevealSmoke->SetAutoActivate(false);

    NS_EyeGlow = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NS_EyeGlow"));
    NS_EyeGlow->SetupAttachment(GetMesh(), FName("head"));
    NS_EyeGlow->SetAutoActivate(false);
}

void AWomanCharacter::BeginPlay()
{
    Super::BeginPlay();
    InitDynamicMaterials();
    SetSkinToneTint(BaseSkinTint);
}

void AWomanCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bIsRevealing) TickReveal(DeltaTime);
}

// ---- Reveal --------------------------------------------------------

void AWomanCharacter::TriggerReveal()
{
    if (bIsRevealing || WomanType == EWomanType::RealGirl) return;

    bIsRevealing = true;
    RevealTimer  = 0.f;

    NS_RevealCrack->Activate(true);
    NS_RevealSmoke->Activate(true);
    NS_EyeGlow->Activate(true);

    SetWomanState(EWomanState::Revealing);
    OnWitchRevealed.Broadcast();

    // Disable navigation during reveal
    GetCharacterMovement()->DisableMovement();
}

void AWomanCharacter::TickReveal(float DeltaTime)
{
    RevealTimer += DeltaTime;
    const float Alpha = FMath::Clamp(RevealTimer / RevealDuration, 0.f, 1.f);

    if (RevealCrackCurve)
        SetCrackProgress(RevealCrackCurve->GetFloatValue(Alpha));
    else
        SetCrackProgress(Alpha);

    SetEyeGlowIntensity(FMath::Pow(Alpha, 0.5f));

    if (RevealTimer >= RevealDuration)
    {
        bIsRevealing = false;
        // Blueprint handles: play death anim, spawn pickup, remove actor
    }
}

// ---- Material ------------------------------------------------------

void AWomanCharacter::InitDynamicMaterials()
{
    DynMaterials.Empty();
    if (USkeletalMeshComponent* SkelMesh = GetMesh())
    {
        for (int32 i = 0; i < SkelMesh->GetNumMaterials(); ++i)
        {
            UMaterialInstanceDynamic* DynMat =
                SkelMesh->CreateAndSetMaterialInstanceDynamic(i);
            DynMaterials.Add(DynMat);
        }
    }
}

void AWomanCharacter::SetSkinToneTint(FLinearColor Tint)
{
    for (auto* Mat : DynMaterials)
        if (Mat) Mat->SetVectorParameterValue(FName("SkinTint"), Tint);
}

void AWomanCharacter::SetEyeGlowIntensity(float Intensity)
{
    for (auto* Mat : DynMaterials)
        if (Mat) Mat->SetScalarParameterValue(FName("EyeGlowIntensity"), Intensity);
    NS_EyeGlow->SetFloatParameter(FName("Intensity"), Intensity);
}

void AWomanCharacter::SetCrackProgress(float Alpha)
{
    for (auto* Mat : DynMaterials)
        if (Mat) Mat->SetScalarParameterValue(FName("CrackProgress"), Alpha);
    NS_RevealCrack->SetFloatParameter(FName("CrackAlpha"), Alpha);
}

void AWomanCharacter::SetHairTipSmoke(float Intensity)
{
    for (auto* Mat : DynMaterials)
        if (Mat) Mat->SetScalarParameterValue(FName("HairSmokeIntensity"), Intensity);
}

void AWomanCharacter::SetWomanState(EWomanState NewState)
{
    if (WomanState == NewState) return;
    WomanState = NewState;
    OnWomanStateChanged.Broadcast(WomanState);
}
