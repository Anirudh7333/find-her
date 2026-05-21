#include "Environment/WeatherSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"

// Rain intensity config per state
static const float RainIntensityTable[] = { 0.f, 0.f, 0.35f, 0.80f, 1.f };
static const float WindStrengthTable[]  = { 0.f, 0.1f, 0.25f, 0.55f, 1.f };

UWeatherSystem::UWeatherSystem()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UWeatherSystem::BeginPlay()
{
    Super::BeginPlay();
    NextWeatherChangeTime = FMath::RandRange(MinWeatherDuration, MaxWeatherDuration);
}

void UWeatherSystem::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    DestroyRainComponent();
    DespawnPuddleDecals();
    Super::EndPlay(EndPlayReason);
}

void UWeatherSystem::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    TickTransition(DeltaTime);
    TickWetness(DeltaTime);
    TickRainVFX(DeltaTime);
    if (bAutoProgress) TickAutoProgress(DeltaTime);
}

// ---- Public ----------------------------------------------------------------

void UWeatherSystem::SetWeather(EWeatherState NewWeather, float TransitionTime)
{
    if (NewWeather == TargetWeather) return;

    TargetWeather    = NewWeather;
    TransitionAlpha  = 0.f;
    TransitionDuration = FMath::Max(0.1f, TransitionTime);

    if (IsRaining() || NewWeather == EWeatherState::LightRain ||
        NewWeather == EWeatherState::HeavyRain ||
        NewWeather == EWeatherState::Storm)
    {
        if (!ActiveRainComponent) SpawnRainComponent();
    }

    if (NewWeather == EWeatherState::Clear || NewWeather == EWeatherState::Overcast)
    {
        // Begin drying — puddles fade via wetness, removed when fully dry
    }
    else
    {
        SpawnPuddleDecals();
    }
}

// ---- Private ---------------------------------------------------------------

void UWeatherSystem::TickTransition(float DeltaTime)
{
    if (TransitionAlpha >= 1.f) return;

    TransitionAlpha = FMath::Min(TransitionAlpha + DeltaTime / TransitionDuration, 1.f);
    ApplyWeatherState(TargetWeather, TransitionAlpha);

    if (TransitionAlpha >= 1.f)
    {
        const bool bWeatherActuallyChanged = (CurrentWeather != TargetWeather);
        CurrentWeather = TargetWeather;
        if (bWeatherActuallyChanged)
            OnWeatherChanged.Broadcast(CurrentWeather);
    }
}

void UWeatherSystem::ApplyWeatherState(EWeatherState State, float Alpha)
{
    const int32 Idx = static_cast<int32>(State);
    const int32 PrevIdx = FMath::Max(0, Idx - 1);

    CurrentRainIntensity = FMath::Lerp(RainIntensityTable[PrevIdx], RainIntensityTable[Idx], Alpha);
    CurrentWindStrength  = FMath::Lerp(WindStrengthTable[PrevIdx],  WindStrengthTable[Idx],  Alpha);
}

void UWeatherSystem::TickWetness(float DeltaTime)
{
    const float OldWetness = CurrentWetness;
    if (IsRaining())
    {
        // Wet rate scales with rain intensity
        const float Rate = TargetWetnessRate() * CurrentRainIntensity;
        CurrentWetness = FMath::Min(CurrentWetness + Rate * DeltaTime, 1.f);
    }
    else
    {
        CurrentWetness = FMath::Max(CurrentWetness - TargetDryRate() * DeltaTime, 0.f);
        if (CurrentWetness <= 0.f && FMath::IsNearlyZero(CurrentWetness))
        {
            DespawnPuddleDecals();
        }
    }

    // Only broadcast when wetness meaningfully changes (avoid spamming)
    if (!FMath::IsNearlyEqual(OldWetness, CurrentWetness, 0.01f))
    {
        UpdateMaterialWetness(CurrentWetness, CurrentRainIntensity);
        OnWetnessChanged.Broadcast(CurrentWetness);
    }
}

void UWeatherSystem::TickRainVFX(float DeltaTime)
{
    if (!ActiveRainComponent) return;

    // Follow player pawn
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (Player)
    {
        FVector RainOrigin = Player->GetActorLocation();
        RainOrigin.Z += RainSpawnHeight;
        ActiveRainComponent->SetWorldLocation(RainOrigin);
    }

    // Drive spawn rate from CurrentRainIntensity
    ActiveRainComponent->SetVariableFloat(TEXT("SpawnRateScale"), CurrentRainIntensity);
    ActiveRainComponent->SetVariableFloat(TEXT("WindStrength"), CurrentWindStrength);

    // Shut down if fully clear
    if (!IsRaining() && FMath::IsNearlyZero(CurrentRainIntensity))
        DestroyRainComponent();
}

void UWeatherSystem::TickAutoProgress(float DeltaTime)
{
    WeatherTimer += DeltaTime;
    if (WeatherTimer >= NextWeatherChangeTime)
    {
        WeatherTimer = 0.f;
        NextWeatherChangeTime = FMath::RandRange(MinWeatherDuration, MaxWeatherDuration);
        SetWeather(PickNextWeather(), FMath::RandRange(4.f, 10.f));
    }
}

void UWeatherSystem::SpawnRainComponent()
{
    if (!RainNiagaraSystem || !GetWorld()) return;

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    FVector SpawnLoc = Player ? Player->GetActorLocation() + FVector(0, 0, RainSpawnHeight)
                               : FVector::ZeroVector;

    ActiveRainComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
        GetWorld(), RainNiagaraSystem, SpawnLoc,
        FRotator::ZeroRotator, FVector::OneVector,
        /*bAutoDestroy=*/false, /*bAutoActivate=*/true,
        ENCPoolMethod::None
    );
}

void UWeatherSystem::DestroyRainComponent()
{
    if (ActiveRainComponent)
    {
        ActiveRainComponent->DestroyComponent();
        ActiveRainComponent = nullptr;
    }
}

void UWeatherSystem::SpawnPuddleDecals()
{
    if (!PuddleDecalMaterial || !GetWorld()) return;
    if (ActivePuddles.Num() >= MaxPuddles) return;

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player) return;

    const FVector PlayerLoc = Player->GetActorLocation();
    const int32 ToSpawn = MaxPuddles - ActivePuddles.Num();

    for (int32 i = 0; i < ToSpawn; ++i)
    {
        // Random position in radius, biased toward player
        const float Angle  = FMath::RandRange(0.f, 360.f);
        const float Radius = FMath::RandRange(50.f, PuddleSpawnRadius);
        FVector Loc = PlayerLoc + FVector(
            FMath::Cos(FMath::DegreesToRadians(Angle)) * Radius,
            FMath::Sin(FMath::DegreesToRadians(Angle)) * Radius,
            200.f  // above ground, decal projects downward
        );

        // Line trace to find ground
        FHitResult Hit;
        FCollisionQueryParams Params;
        Params.AddIgnoredActor(Player);
        if (GetWorld()->LineTraceSingleByChannel(Hit, Loc, Loc - FVector(0,0,500),
            ECC_WorldStatic, Params))
        {
            Loc = Hit.Location + FVector(0, 0, 2.f);
        }

        // Random puddle size (60-200cm)
        const float Size = FMath::RandRange(60.f, 200.f);
        UDecalComponent* Decal = UGameplayStatics::SpawnDecalAtLocation(
            GetWorld(), PuddleDecalMaterial,
            FVector(Size, Size, 20.f),
            Loc, FRotator(-90.f, 0.f, 0.f), 0.f  // 0 = persist
        );

        if (Decal)
        {
            Decal->SetFadeScreenSize(0.f);
            ActivePuddles.Add(Decal);
        }
    }
}

void UWeatherSystem::DespawnPuddleDecals()
{
    for (UDecalComponent* D : ActivePuddles)
    {
        if (D) D->DestroyComponent();
    }
    ActivePuddles.Empty();
}

void UWeatherSystem::UpdateMaterialWetness(float Wetness, float RippleIntensity)
{
    if (!GetWorld()) return;
    for (UMaterialParameterCollection* MPC : WetMaterialCollections)
    {
        if (!MPC) continue;
        UMaterialParameterCollectionInstance* Inst = GetWorld()->GetParameterCollectionInstance(MPC);
        if (Inst)
        {
            Inst->SetScalarParameterValue(WetnessParameterName, Wetness);
            Inst->SetScalarParameterValue(RainRippleParameterName, RippleIntensity);
        }
    }
}

float UWeatherSystem::TargetRainIntensity() const
{
    return RainIntensityTable[static_cast<int32>(CurrentWeather)];
}

float UWeatherSystem::TargetWetnessRate() const
{
    // Seconds to reach full wetness: ~120s in light rain, ~40s in storm
    switch (CurrentWeather)
    {
        case EWeatherState::LightRain:  return 1.f / 120.f;
        case EWeatherState::HeavyRain:  return 1.f / 60.f;
        case EWeatherState::Storm:      return 1.f / 40.f;
        default:                        return 0.f;
    }
}

float UWeatherSystem::TargetDryRate() const
{
    // Dries in ~300 seconds after rain stops
    return 1.f / 300.f;
}

EWeatherState UWeatherSystem::PickNextWeather() const
{
    // Weighted transition table: cannot jump from Clear directly to Storm
    static const EWeatherState Transitions[][3] = {
        /* Clear     */ { EWeatherState::Clear,     EWeatherState::Overcast,  EWeatherState::LightRain },
        /* Overcast  */ { EWeatherState::Clear,     EWeatherState::LightRain, EWeatherState::HeavyRain },
        /* LightRain */ { EWeatherState::Overcast,  EWeatherState::LightRain, EWeatherState::HeavyRain },
        /* HeavyRain */ { EWeatherState::LightRain, EWeatherState::HeavyRain, EWeatherState::Storm     },
        /* Storm     */ { EWeatherState::HeavyRain, EWeatherState::HeavyRain, EWeatherState::LightRain },
    };
    const int32 Idx = static_cast<int32>(CurrentWeather);
    return Transitions[Idx][FMath::RandRange(0, 2)];
}
