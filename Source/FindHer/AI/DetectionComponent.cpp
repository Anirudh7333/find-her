#include "AI/DetectionComponent.h"
#include "Engine/World.h"

UDetectionComponent::UDetectionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UDetectionComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UDetectionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);
    FlushFrameContributions(DeltaTime);

    // Reset frame accumulation for next tick
    FrameContributionSum = 0.f;
    bHadContributionThisFrame = false;
}

void UDetectionComponent::AddDetectionContribution(float Contribution, AActor* FromWitch)
{
    // Accumulate highest contribution this frame (not additive — one fully-seeing
    // witch is already a full detection; two witches don't stack to 2x)
    FrameContributionSum = FMath::Max(FrameContributionSum, Contribution);
    bHadContributionThisFrame = true;
}

void UDetectionComponent::FlushFrameContributions(float DeltaTime)
{
    const float OldLevel = ExposureLevel;

    if (bHadContributionThisFrame)
    {
        // Drive toward the accumulated contribution level
        ExposureLevel = FMath::FInterpTo(ExposureLevel,
            FMath::Max(ExposureLevel, FrameContributionSum), DeltaTime, 3.f);
        ExposureLevel = FMath::Clamp(ExposureLevel, 0.f, 1.f);
    }
    else
    {
        // Decay when no witch is watching
        ExposureLevel = FMath::Max(ExposureLevel - DecayRate * DeltaTime, 0.f);
        if (ExposureLevel <= 0.f) bFullyDetectedFired = false;
    }

    // Broadcast change if meaningful
    if (!FMath::IsNearlyEqual(OldLevel, ExposureLevel, 0.005f))
        OnDetectionLevelChanged.Broadcast(ExposureLevel);

    // Fire fully-detected event once
    if (ExposureLevel >= 1.f && !bFullyDetectedFired)
    {
        bFullyDetectedFired = true;
        OnFullyDetected.Broadcast();
    }
}
