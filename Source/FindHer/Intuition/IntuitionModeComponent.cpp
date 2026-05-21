#include "Intuition/IntuitionModeComponent.h"
#include "Clues/ClueSubsystem.h"
#include "Women/WomanCharacter.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/WorldSettings.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "Components/SkeletalMeshComponent.h"

UIntuitionModeComponent::UIntuitionModeComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UIntuitionModeComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UIntuitionModeComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* Func)
{
    Super::TickComponent(DeltaTime, TickType, Func);

    if (bActive)
    {
        ActiveTimeRemaining -= DeltaTime;
        if (ActiveTimeRemaining <= 0.f)
            Deactivate();
    }
    else if (CooldownRemaining > 0.f)
    {
        // Cooldown uses unscaled time so it doesn't freeze during slow motion
        CooldownRemaining -= GetWorld()->GetDeltaSeconds();
        OnCooldownTick.Broadcast(FMath::Max(CooldownRemaining, 0.f));
    }
}

// ---- Activation / deactivation --------------------------------------------

void UIntuitionModeComponent::TryActivate()
{
    if (bActive || CooldownRemaining > 0.f) return;

    bActive            = true;
    ActiveTimeRemaining = ActiveDuration;
    CooldownRemaining  = 0.f;  // will start after deactivate

    // Slow world time
    UGameplayStatics::SetGlobalTimeDilation(GetWorld(), TimeDilationFactor);

    // Restore player's own tick speed so they feel responsive
    if (GetOwner())
        GetOwner()->CustomTimeDilation = 1.f / TimeDilationFactor;

    ScanAndApplyOutlines();

    OnIntuitionActivated();
    OnIntuitionStateChanged.Broadcast(true);
}

void UIntuitionModeComponent::Deactivate()
{
    if (!bActive) return;

    bActive             = false;
    ActiveTimeRemaining = 0.f;
    CooldownRemaining   = CooldownDuration;

    // Restore time
    UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);
    if (GetOwner())
        GetOwner()->CustomTimeDilation = 1.f;

    ClearAllOutlines();

    // Remove jasmine VFX
    if (SpawnedJasmineVFX)
    {
        SpawnedJasmineVFX->DeactivateImmediate();
        SpawnedJasmineVFX = nullptr;
    }

    OnIntuitionDeactivated();
    OnIntuitionStateChanged.Broadcast(false);
}

// ---- Scan + outline --------------------------------------------------------

void UIntuitionModeComponent::ScanAndApplyOutlines()
{
    if (!GetOwner() || !GetWorld()) return;

    const FVector Origin = GetOwner()->GetActorLocation();

    // Sphere overlap to find all WomanCharacters in radius
    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());

    GetWorld()->OverlapMultiByChannel(Overlaps, Origin, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(ScanRadius), Params);

    OutlinedCharacters.Empty();

    for (const FOverlapResult& O : Overlaps)
    {
        AWomanCharacter* Woman = Cast<AWomanCharacter>(O.GetActor());
        if (!Woman) continue;

        const EIntuitionOutline OutlineType = DetermineOutline(Woman);
        if (OutlineType != EIntuitionOutline::None)
        {
            ApplyOutlineToCharacter(Woman, OutlineType);
            OutlinedCharacters.Add(Woman);

            // Jasmine effect on real girl
            if (OutlineType == EIntuitionOutline::Girl)
            {
                UClueSubsystem* CS = UClueSubsystem::Get(this);
                if (CS && CS->HasTrait(ERevealedTrait::JasminePerfume))
                    SpawnJasmineOnRealGirl(Woman);
            }
        }
    }
}

EIntuitionOutline UIntuitionModeComponent::DetermineOutline(AWomanCharacter* Woman) const
{
    if (!Woman) return EIntuitionOutline::None;

    UClueSubsystem* CS = UClueSubsystem::Get(this);
    if (!CS) return EIntuitionOutline::None;

    const int32 ClueCount = CS->GetCollectedClueCount();

    if (Woman->GetWomanType() == EWomanType::RealGirl)
    {
        // Gold outline only when player has enough clues
        if (ClueCount >= MinCluesForGirlOutline)
            return EIntuitionOutline::Girl;
        return EIntuitionOutline::None;
    }

    // Witch — check if player has the trait that reveals this specific witch's tell
    const ERevealedTrait WitchTrait = GetTraitForWitchVariant(Woman->GetVariantIndex());

    if (WitchTrait != ERevealedTrait::None && CS->HasTrait(WitchTrait))
        return EIntuitionOutline::Witch;

    // Generic suspect dim-red if player has any clue at all
    if (ClueCount >= MinCluesForWitchOutline)
        return EIntuitionOutline::Suspect;

    return EIntuitionOutline::None;
}

ERevealedTrait UIntuitionModeComponent::GetTraitForWitchVariant(int32 VariantIndex) const
{
    // VoiceNoEcho clue reveals that Witch 4 (VoiceEcho) is a witch
    // (player learns "real girl has NO echo" → witch WITH echo is suspicious)
    switch (VariantIndex)
    {
        case 4: return ERevealedTrait::VoiceNoEcho;
        default: return ERevealedTrait::None;
    }
}

void UIntuitionModeComponent::ApplyOutlineToCharacter(AWomanCharacter* Woman,
    EIntuitionOutline OutlineType)
{
    TArray<UMeshComponent*> Meshes;
    Woman->GetComponents<UMeshComponent>(Meshes);

    int32 StencilValue = 0;
    switch (OutlineType)
    {
        case EIntuitionOutline::Witch:   StencilValue = ClueStencil::Witch;    break;
        case EIntuitionOutline::Girl:    StencilValue = ClueStencil::RealGirl; break;
        case EIntuitionOutline::Suspect: StencilValue = ClueStencil::Suspect;  break;
        default: return;
    }

    for (UMeshComponent* Mesh : Meshes)
    {
        Mesh->SetRenderCustomDepth(true);
        Mesh->SetCustomDepthStencilValue(StencilValue);
    }
}

void UIntuitionModeComponent::ClearAllOutlines()
{
    for (AWomanCharacter* Woman : OutlinedCharacters)
    {
        if (!IsValid(Woman)) continue;
        TArray<UMeshComponent*> Meshes;
        Woman->GetComponents<UMeshComponent>(Meshes);
        for (UMeshComponent* Mesh : Meshes)
        {
            Mesh->SetRenderCustomDepth(false);
            Mesh->SetCustomDepthStencilValue(0);
        }
    }
    OutlinedCharacters.Empty();
}

void UIntuitionModeComponent::SpawnJasmineOnRealGirl(AWomanCharacter* RealGirl)
{
    if (!JasmineParticleSystem || SpawnedJasmineVFX) return;

    SpawnedJasmineVFX = UNiagaraFunctionLibrary::SpawnSystemAttached(
        JasmineParticleSystem,
        RealGirl->GetRootComponent(),
        NAME_None,
        FVector(0.f, 0.f, 90.f),  // above her head
        FRotator::ZeroRotator,
        EAttachLocation::KeepRelativeOffset,
        /*bAutoDestroy=*/false
    );
}
