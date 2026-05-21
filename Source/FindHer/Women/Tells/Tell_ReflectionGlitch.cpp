#include "Women/Tells/Tell_ReflectionGlitch.h"
#include "Women/WomanCharacter.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"

UTell_ReflectionGlitch::UTell_ReflectionGlitch()
{
    IntervalMin   = 8.f;
    IntervalMax   = 18.f;
    TellDuration  = 2.5f;
    ObserveRadius = 450.f;       // must be near a puddle which is near the witch
    ObserveDotThreshold = 0.3f; // player can be looking sideways — watching puddle
}

void UTell_ReflectionGlitch::BeginPlay()
{
    Super::BeginPlay();
    if (AActor* Owner = GetOwner())
    {
        ReflectionCapture = NewObject<USceneCaptureComponent2D>(Owner, TEXT("ReflectionCapture"));
        ReflectionCapture->RegisterComponent();
        ReflectionCapture->AttachToComponent(Owner->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);
        ReflectionCapture->SetRelativeLocation(FVector(0.f, 0.f, -80.f));
        ReflectionCapture->SetRelativeRotation(FRotator(90.f, 0.f, 0.f)); // looking up at char
        ReflectionCapture->CaptureSource = SCS_SceneColorHDR;
        ReflectionCapture->bCaptureEveryFrame = true;
        // RenderTarget assigned in Blueprint (RT_Witch3_512x512)
    }
}

void UTell_ReflectionGlitch::OnTellBegin() {}

void UTell_ReflectionGlitch::OnTellTick(float DeltaTime, float Progress)
{
    // Triangle curve: peak distortion at midpoint
    const float TriWave = 1.f - FMath::Abs(Progress * 2.f - 1.f);
    SetDistortion(TriWave * MaxDistortionStrength);
}

void UTell_ReflectionGlitch::OnTellEnd()
{
    SetDistortion(0.f);
}

void UTell_ReflectionGlitch::SetDistortion(float Strength)
{
    if (DistortionMID)
        DistortionMID->SetScalarParameterValue(FName("DistortionStrength"), Strength);
}
