#include "Environment/DayNightCycle.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Atmosphere/AtmosphericFog.h"
#include "Kismet/KismetMathLibrary.h"

UDayNightCycle::UDayNightCycle()
{
    PrimaryComponentTick.bCanEverTick = true;
    CurrentHour = StartHour;
}

void UDayNightCycle::BeginPlay()
{
    Super::BeginPlay();
    CurrentHour = StartHour;
    UpdateLighting();
}

void UDayNightCycle::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (!bAutoAdvanceTime || bPauseCycle) return;

    const float HoursPerSecond = (1.f / SecondsPerHour) * TimeScale;
    CurrentHour = FMath::Fmod(CurrentHour + DeltaTime * HoursPerSecond, 24.f);

    UpdateLighting();
    CheckHourEvents();
}

// ---- Public --------------------------------------------------------

ETimeOfDay UDayNightCycle::GetTimeOfDay() const
{
    if (CurrentHour >= 5.f  && CurrentHour < 7.f)  return ETimeOfDay::Dawn;
    if (CurrentHour >= 7.f  && CurrentHour < 11.f) return ETimeOfDay::Morning;
    if (CurrentHour >= 11.f && CurrentHour < 14.f) return ETimeOfDay::Midday;
    if (CurrentHour >= 14.f && CurrentHour < 17.f) return ETimeOfDay::Afternoon;
    if (CurrentHour >= 17.f && CurrentHour < 19.f) return ETimeOfDay::Sunset;
    if (CurrentHour >= 19.f && CurrentHour < 21.f) return ETimeOfDay::Dusk;
    if (CurrentHour >= 21.f && CurrentHour < 23.f) return ETimeOfDay::Night;
    return ETimeOfDay::Midnight;
}

bool UDayNightCycle::IsRaining() const { return false; } // delegated to WeatherSystem

void UDayNightCycle::SetTimeOfDay(float Hour)
{
    CurrentHour = FMath::Clamp(Hour, 0.f, 23.99f);
    UpdateLighting();
}

// ---- Private -------------------------------------------------------

void UDayNightCycle::UpdateLighting()
{
    UpdateSunPosition();
    UpdateSkyLight();
    UpdateFog();
}

void UDayNightCycle::UpdateSunPosition()
{
    if (!SunLightActor) return;
    if (UDirectionalLightComponent* Sun = SunLightActor->FindComponentByClass<UDirectionalLightComponent>())
    {
        float PitchDeg;
        if (SunPitchCurve)
            PitchDeg = SunPitchCurve->GetFloatValue(CurrentHour);
        else
            // Default: simple sine — 90 at noon, -90 at midnight
            PitchDeg = FMath::Sin((CurrentHour - 6.f) / 12.f * PI) * 90.f - 90.f;

        const float YawDeg = (CurrentHour / 24.f) * 360.f;
        SunLightActor->SetActorRotation(FRotator(PitchDeg, YawDeg, 0.f));

        float Intensity;
        if (SunIntensityCurve)
            Intensity = SunIntensityCurve->GetFloatValue(CurrentHour);
        else
            Intensity = FMath::Max(0.f, FMath::Sin((CurrentHour - 6.f) / 12.f * PI)) * 120000.f;

        Sun->SetIntensity(Intensity);

        // Color temperature: warmer at dawn/dusk, cooler at noon
        const float TempK = (CurrentHour >= 6.f && CurrentHour <= 18.f)
            ? FMath::Lerp(2800.f, 6500.f,
                FMath::Sin((CurrentHour - 6.f) / 12.f * PI))
            : 4000.f; // night moon color
        Sun->SetTemperature(TempK);
    }
}

void UDayNightCycle::UpdateSkyLight()
{
    if (!SkyLightActor) return;
    if (USkyLightComponent* Sky = SkyLightActor->FindComponentByClass<USkyLightComponent>())
    {
        float Mult = SkyLightCurve
            ? SkyLightCurve->GetFloatValue(CurrentHour)
            : FMath::Clamp(FMath::Sin((CurrentHour - 6.f) / 12.f * PI) * 0.8f + 0.2f,
                0.05f, 1.f);
        Sky->SetIntensity(Mult * 3.f);
        Sky->RecaptureSky();
    }
}

void UDayNightCycle::UpdateFog()
{
    if (!FogActor) return;
    if (UExponentialHeightFogComponent* Fog =
        FogActor->FindComponentByClass<UExponentialHeightFogComponent>())
    {
        float Density = FogDensityCurve
            ? FogDensityCurve->GetFloatValue(CurrentHour)
            : FMath::Lerp(0.02f, 0.06f, IsNightTime() ? 1.f : 0.3f);

        Fog->SetFogDensity(Density);
        // Night fog is slightly blue-tinted
        const FLinearColor NightColor(0.05f, 0.08f, 0.15f, 1.f);
        const FLinearColor DayColor(0.6f, 0.7f, 0.9f, 1.f);
        Fog->SetFogInscatteringColor(FMath::Lerp(DayColor, NightColor, IsNightTime() ? 1.f : 0.f));
    }
}

void UDayNightCycle::CheckHourEvents()
{
    const int32 CurrentHourInt = FMath::FloorToInt(CurrentHour);
    if (CurrentHourInt != LastBroadcastHour)
    {
        LastBroadcastHour = CurrentHourInt;
        OnHourChanged.Broadcast(CurrentHourInt);
    }

    const ETimeOfDay NewTOD = GetTimeOfDay();
    if (NewTOD != LastTimeOfDay)
    {
        LastTimeOfDay = NewTOD;
        OnTimeOfDayChanged.Broadcast(NewTOD);
    }
}
