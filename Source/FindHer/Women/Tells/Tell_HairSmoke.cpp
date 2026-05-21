#include "Women/Tells/Tell_HairSmoke.h"
#include "Women/WomanCharacter.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

UTell_HairSmoke::UTell_HairSmoke()
{
    IntervalMin  = 8.f;
    IntervalMax  = 15.f;
    TellDuration = 2.0f;
    ObserveRadius = 350.f;       // must be quite close
    ObserveDotThreshold = 0.70f; // and looking at her
}

void UTell_HairSmoke::BeginPlay()
{
    Super::BeginPlay();

    if (AActor* Owner = GetOwner())
    {
        HairSmokeVFX = NewObject<UNiagaraComponent>(Owner, TEXT("HairSmokeVFX"));
        HairSmokeVFX->RegisterComponent();
        HairSmokeVFX->AttachToComponent(
            Owner->FindComponentByClass<USkeletalMeshComponent>(),
            FAttachmentTransformRules::KeepRelativeTransform,
            FName("head"));
        HairSmokeVFX->SetAutoActivate(false);
        // Asset: assign NS_HairTipSmoke in Blueprint
    }
}

void UTell_HairSmoke::OnTellBegin()
{
    if (HairSmokeVFX)
    {
        HairSmokeVFX->Activate(true);
        HairSmokeVFX->SetFloatParameter(FName("SpawnRate"), 0.f);
    }
}

void UTell_HairSmoke::OnTellTick(float DeltaTime, float Progress)
{
    // Bell curve: 0 → peak → 0
    const float Bell = FMath::Sin(Progress * PI);
    const float Rate = Bell * PeakSpawnRate;

    if (HairSmokeVFX)
        HairSmokeVFX->SetFloatParameter(FName("SpawnRate"), Rate);

    if (OwnerWoman)
        OwnerWoman->SetHairTipSmoke(Bell * 0.6f);
}

void UTell_HairSmoke::OnTellEnd()
{
    if (HairSmokeVFX)
    {
        HairSmokeVFX->SetFloatParameter(FName("SpawnRate"), 0.f);
        HairSmokeVFX->Deactivate();
    }
    if (OwnerWoman) OwnerWoman->SetHairTipSmoke(0.f);
}
