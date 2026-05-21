#include "Environment/PuddleDecalSystem.h"
#include "Components/DecalComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"

UPuddleDecalSystem::UPuddleDecalSystem()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UPuddleDecalSystem::BeginPlay()
{
    Super::BeginPlay();
    CacheStaticPuddles();
}

void UPuddleDecalSystem::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    if (bDistortionActive) TickWitch3Distortion(DeltaTime);
}

// ---- Witch-3 API -----------------------------------------------------------

void UPuddleDecalSystem::BeginWitch3Distortion(AActor* Witch3Actor, float Duration, float PeakStrength)
{
    if (!Witch3Actor || !GetWorld()) return;

    DistortionDuration     = Duration;
    DistortionPeakStrength = PeakStrength;
    DistortionTimer        = 0.f;
    bDistortionActive      = true;

    // Collect nearby distortable puddle actors
    TArray<AActor*> Tagged;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), DistortablePuddleTag, Tagged);
    AffectedPuddleActors.Empty();
    for (AActor* A : Tagged)
    {
        if (FVector::Dist(A->GetActorLocation(), Witch3Actor->GetActorLocation()) <= Witch3CaptureRadius)
            AffectedPuddleActors.Add(A);
    }

    // Push the render target to material instances on affected puddle actors
    PushRenderTargetToPuddles(AffectedPuddleActors);
}

void UPuddleDecalSystem::EndWitch3Distortion()
{
    bDistortionActive = false;
    ApplyDistortionStrength(0.f);
    AffectedPuddleActors.Empty();
}

void UPuddleDecalSystem::TickWitch3Distortion(float DeltaTime)
{
    DistortionTimer += DeltaTime;
    if (DistortionTimer >= DistortionDuration)
    {
        EndWitch3Distortion();
        return;
    }

    // Triangle wave: ramps up to peak at 50%, then back down
    const float T = DistortionTimer / DistortionDuration;
    const float Strength = DistortionPeakStrength *
        (T < 0.5f ? T * 2.f : (1.f - T) * 2.f);

    ApplyDistortionStrength(Strength);
}

// ---- Wetness API -----------------------------------------------------------

void UPuddleDecalSystem::SetWetness(float Wetness)
{
    // Static puddle decals fade in as wetness rises.
    // Wetness threshold: puddles appear above 0.3 wetness, full opacity at 0.7+
    const float PuddleAlpha = FMath::Clamp((Wetness - 0.3f) / 0.4f, 0.f, 1.f);

    for (UDecalComponent* Decal : StaticPuddles)
    {
        if (!Decal) continue;
        UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Decal->GetDecalMaterial());
        if (!MID)
        {
            MID = Decal->CreateDynamicMaterialInstance();
        }
        if (MID)
        {
            MID->SetScalarParameterValue(TEXT("Opacity"), PuddleAlpha);
        }
    }
}

// ---- Helpers ---------------------------------------------------------------

void UPuddleDecalSystem::ApplyDistortionStrength(float Strength)
{
    for (AActor* A : AffectedPuddleActors)
    {
        if (!A) continue;
        TArray<UDecalComponent*> Decals;
        A->GetComponents<UDecalComponent>(Decals);
        for (UDecalComponent* D : Decals)
        {
            UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(D->GetDecalMaterial());
            if (!MID) MID = D->CreateDynamicMaterialInstance();
            if (MID) MID->SetScalarParameterValue(DistortionParamName, Strength);
        }
    }
}

void UPuddleDecalSystem::PushRenderTargetToPuddles(TArray<AActor*>& Puddles)
{
    if (!Witch3RenderTarget) return;
    for (AActor* A : Puddles)
    {
        if (!A) continue;
        TArray<UDecalComponent*> Decals;
        A->GetComponents<UDecalComponent>(Decals);
        for (UDecalComponent* D : Decals)
        {
            UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(D->GetDecalMaterial());
            if (!MID) MID = D->CreateDynamicMaterialInstance();
            if (MID) MID->SetTextureParameterValue(CaptureRTParamName, Witch3RenderTarget);
        }
    }
}

void UPuddleDecalSystem::CacheStaticPuddles()
{
    if (!GetWorld()) return;
    TArray<AActor*> Tagged;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), StaticPuddleTag, Tagged);
    for (AActor* A : Tagged)
    {
        TArray<UDecalComponent*> Decals;
        A->GetComponents<UDecalComponent>(Decals);
        for (UDecalComponent* D : Decals)
        {
            StaticPuddles.Add(D);
            // Start invisible — SetWetness will fade them in during rain
            UMaterialInstanceDynamic* MID = D->CreateDynamicMaterialInstance();
            if (MID) MID->SetScalarParameterValue(TEXT("Opacity"), 0.f);
        }
    }
}
