// DarknessManager.cpp
#include "Mechanics/DarknessManager.h"
#include "Components/SpotLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Materials/MaterialParameterCollection.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

ADarknessManager::ADarknessManager()
{
    PrimaryActorTick.bCanEverTick = true;

    // Flashlight spotlight — attached to player camera at BeginPlay
    FlashlightComp = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
    RootComponent  = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    FlashlightComp->SetupAttachment(RootComponent);

    // Unbound PP — affects entire level
    PPComp = CreateDefaultSubobject<UPostProcessComponent>(TEXT("DarknessPP"));
    PPComp->SetupAttachment(RootComponent);
    PPComp->bUnbound = true;
    PPComp->Priority = 8.f;
}

void ADarknessManager::BeginPlay()
{
    Super::BeginPlay();

    FlashlightComp->SetIntensity(FlashlightIntensity);
    FlashlightComp->SetAttenuationRadius(FlashlightRange);
    FlashlightComp->SetOuterConeAngle(FlashlightConeHalfAngle);
    FlashlightComp->SetInnerConeAngle(FlashlightConeHalfAngle * 0.4f);
    FlashlightComp->CastShadows = false;  // perf — shadows from a phone torch are overkill

    PPComp->Settings.bOverride_AutoExposureBias = true;
    PPComp->Settings.AutoExposureBias = DarkBias;
    CurrentExposureBias = DarkBias;

    SetMPCScalar("DarknessLevel", 1.f);

    UpdateFlashlightAttachment();
}

void ADarknessManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bAttachedToPlayer) UpdateFlashlightAttachment();

    UpdateBattery(DeltaTime);
    UpdatePostProcess(DeltaTime);
}

// ---------------------------------------------------------------------------

void ADarknessManager::ToggleFlashlight()
{
    if (!bFlashlightOn && FlashlightBattery < MinBatteryToActivate) return;

    bFlashlightOn = !bFlashlightOn;
    FlashlightComp->SetVisibility(bFlashlightOn);
    OnFlashlightToggled.Broadcast(bFlashlightOn);
}

void ADarknessManager::UpdateFlashlightAttachment()
{
    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return;

    UCameraComponent* Cam = PC->GetPawn()->FindComponentByClass<UCameraComponent>();
    if (!Cam) return;

    FlashlightComp->AttachToComponent(Cam, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
    FlashlightComp->SetRelativeLocation(FVector(20.f, 8.f, -6.f));  // slightly off-center (phone feel)
    bAttachedToPlayer = true;
}

void ADarknessManager::UpdateBattery(float DeltaTime)
{
    if (bFlashlightOn)
    {
        FlashlightBattery = FMath::Max(0.f, FlashlightBattery - BatteryDrainRate * DeltaTime);
        if (FlashlightBattery <= 0.f)
        {
            bFlashlightOn = false;
            FlashlightComp->SetVisibility(false);
            OnFlashlightToggled.Broadcast(false);
        }
    }
    else
    {
        FlashlightBattery = FMath::Min(100.f, FlashlightBattery + BatteryRechargeRate * DeltaTime);
    }

    OnBatteryChanged.Broadcast(FlashlightBattery);
}

void ADarknessManager::UpdatePostProcess(float DeltaTime)
{
    TargetExposureBias = ComputeTargetExposureBias();
    CurrentExposureBias = FMath::FInterpTo(CurrentExposureBias, TargetExposureBias,
                                            DeltaTime, ExposureLerpSpeed);

    PPComp->Settings.AutoExposureBias = CurrentExposureBias;

    // DarknessLevel: remap bias range [DarkBias, NearLampBias] → [1, 0]
    const float BiasRange = NearLampBias - DarkBias;
    CurrentDarknessLevel = 1.f - FMath::Clamp((CurrentExposureBias - DarkBias) / BiasRange, 0.f, 1.f);
    SetMPCScalar("DarknessLevel", CurrentDarknessLevel);
}

float ADarknessManager::ComputeTargetExposureBias() const
{
    const APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) return DarkBias;

    const FVector PlayerLoc = PC->GetPawn()->GetActorLocation();

    // Check for nearby lamp actors (tag "SubwayLamp")
    TArray<AActor*> Found;
    TArray<TEnumAsByte<EObjectTypeQuery>> LampObjectTypes = { EObjectTypeQuery::ObjectTypeQuery3 };
    TArray<AActor*> LampIgnored;
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(), PlayerLoc,
        EmergencyLightCheckRadius, LampObjectTypes,
        AActor::StaticClass(), LampIgnored, Found);

    bool bNearLamp      = false;
    bool bNearEmergency = false;

    for (const AActor* A : Found)
    {
        if (A->ActorHasTag("SubwayLamp"))      { bNearLamp      = true; break; }
        if (A->ActorHasTag("EmergencyLight"))  { bNearEmergency = true; }
    }

    if (bNearLamp)      return NearLampBias;
    if (bNearEmergency) return EmergencyBias;
    return DarkBias;
}

void ADarknessManager::SetMPCScalar(FName Param, float Value)
{
    if (!MPC_Subway) return;
    UMaterialParameterCollectionInstance* Inst = GetWorld()->GetParameterCollectionInstance(MPC_Subway);
    if (Inst) Inst->SetScalarParameterValue(Param, Value);
}
