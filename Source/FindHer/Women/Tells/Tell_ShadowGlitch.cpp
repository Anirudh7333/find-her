#include "Women/Tells/Tell_ShadowGlitch.h"
#include "Women/WomanCharacter.h"
#include "Components/DecalComponent.h"
#include "Kismet/KismetMathLibrary.h"

UTell_ShadowGlitch::UTell_ShadowGlitch()
{
    IntervalMin  = 7.f;
    IntervalMax  = 14.f;
    TellDuration = 1.8f;
    ObserveRadius = 700.f;
    ObserveDotThreshold = 0.5f; // visible from more angles — shadow is on ground
}

void UTell_ShadowGlitch::BeginPlay()
{
    Super::BeginPlay();

    if (AActor* Owner = GetOwner())
    {
        // Disable real shadow on the character mesh
        if (USkeletalMeshComponent* Mesh = Owner->FindComponentByClass<USkeletalMeshComponent>())
            Mesh->CastShadow = false;

        // Create a decal-based shadow (assign M_BlobShadow in editor)
        ShadowDecal = NewObject<UDecalComponent>(Owner, TEXT("ShadowDecal"));
        ShadowDecal->RegisterComponent();
        ShadowDecal->AttachToComponent(Owner->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);
        ShadowDecal->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
        ShadowDecal->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
        ShadowDecal->DecalSize = FVector(80.f, 40.f, 40.f);

        OriginalShadowRelLoc = ShadowDecal->GetRelativeLocation();
    }
}

void UTell_ShadowGlitch::OnTellBegin()
{
    // Snap shadow to glitched offset position
    const float OffX = FMath::RandRange(-MaxShadowOffset, MaxShadowOffset);
    const float OffY = FMath::RandRange(-MaxShadowOffset * 0.5f, MaxShadowOffset * 0.5f);
    GlitchedShadowRelLoc = OriginalShadowRelLoc + FVector(OffX, OffY, 0.f);

    if (ShadowDecal)
    {
        ShadowDecal->SetRelativeLocation(GlitchedShadowRelLoc);
        ShadowDecal->DecalSize = FVector(80.f * ShadowDistortScale,
            40.f / ShadowDistortScale, 40.f);
    }
}

void UTell_ShadowGlitch::OnTellTick(float DeltaTime, float Progress)
{
    // Smoothly drift shadow back to correct position over the tell window
    if (!ShadowDecal) return;
    const FVector Lerped = FMath::Lerp(GlitchedShadowRelLoc, OriginalShadowRelLoc, Progress);
    ShadowDecal->SetRelativeLocation(Lerped);
}

void UTell_ShadowGlitch::OnTellEnd()
{
    if (ShadowDecal)
    {
        ShadowDecal->SetRelativeLocation(OriginalShadowRelLoc);
        ShadowDecal->DecalSize = FVector(80.f, 40.f, 40.f);
    }
}
