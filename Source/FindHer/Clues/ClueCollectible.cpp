#include "Clues/ClueCollectible.h"
#include "Clues/ClueDataAsset.h"
#include "Clues/ClueSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "TimerManager.h"

AClueCollectible::AClueCollectible()
{
    PrimaryActorTick.bCanEverTick = false;  // tick disabled; overlap-driven

    ClueMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ClueMesh"));
    RootComponent = ClueMesh;
    ClueMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    ClueMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    ProximitySphere = CreateDefaultSubobject<USphereComponent>(TEXT("ProximitySphere"));
    ProximitySphere->SetupAttachment(RootComponent);
    ProximitySphere->SetSphereRadius(ProximityRadius);
    ProximitySphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    ProximitySphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ProximitySphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    InteractPromptWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractPrompt"));
    InteractPromptWidget->SetupAttachment(RootComponent);
    InteractPromptWidget->SetRelativeLocation(FVector(0.f, 0.f, 80.f));
    InteractPromptWidget->SetWidgetSpace(EWidgetSpace::World);
    InteractPromptWidget->SetDrawSize(FVector2D(180.f, 60.f));
    InteractPromptWidget->SetVisibility(false);

    IdleVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("IdleVFX"));
    IdleVFX->SetupAttachment(RootComponent);
    IdleVFX->SetAutoActivate(false);
}

void AClueCollectible::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AClueCollectible::BeginPlay()
{
    Super::BeginPlay();

    ProximitySphere->SetSphereRadius(ProximityRadius);
    ProximitySphere->OnComponentBeginOverlap.AddDynamic(
        this, &AClueCollectible::OnProximityBeginOverlap);
    ProximitySphere->OnComponentEndOverlap.AddDynamic(
        this, &AClueCollectible::OnProximityEndOverlap);

    SetupMeshFromAsset();

    // Already collected in a prior session
    if (ClueAsset)
    {
        if (UClueSubsystem* CS = UClueSubsystem::Get(this))
        {
            if (CS->HasClue(ClueAsset->ClueID))
            {
                bCollected = true;
                SetActorHiddenInGame(true);
                SetActorEnableCollision(false);
            }
        }
    }
}

void AClueCollectible::SetupMeshFromAsset()
{
    if (!ClueAsset || !ClueAsset->PickupMesh) return;
    ClueMesh->SetStaticMesh(ClueAsset->PickupMesh);
}

// ---- Interaction -----------------------------------------------------------

void AClueCollectible::Interact(APawn* InteractingPawn)
{
    if (bCollected || !InteractingPawn) return;

    const float Dist = FVector::Dist(GetActorLocation(),
        InteractingPawn->GetActorLocation());
    if (Dist > InteractRadius) return;

    DoCollect(InteractingPawn);
}

void AClueCollectible::DoCollect(APawn* Collector)
{
    bCollected = true;
    ShowInteractPrompt(false);

    if (ClueAsset)
    {
        // Play pickup sound at location
        if (ClueAsset->PickupSound)
            UGameplayStatics::SpawnSoundAtLocation(this, ClueAsset->PickupSound,
                GetActorLocation());

        // Register with subsystem
        if (UClueSubsystem* CS = UClueSubsystem::Get(this))
            CS->CollectClue(ClueAsset);
    }

    // Blueprint visual feedback
    OnClueCollectedFX();

    // Destroy after animation
    if (bDestroyOnCollect)
    {
        FTimerHandle DestroyTimer;
        GetWorldTimerManager().SetTimer(DestroyTimer, [this]()
        {
            Destroy();
        }, DestroyDelay, false);
    }
    else
    {
        SetActorEnableCollision(false);
    }
}

// ---- Proximity overlap -----------------------------------------------------

void AClueCollectible::OnProximityBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (bCollected) return;
    if (!Cast<ACharacter>(OtherActor)) return;
    if (OtherActor != UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)) return;

    bPlayerInRange = true;
    ShowInteractPrompt(true);
    OnClueHighlighted(true);
}

void AClueCollectible::OnProximityEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (OtherActor != UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)) return;

    bPlayerInRange = false;
    ShowInteractPrompt(false);
    OnClueHighlighted(false);
}

void AClueCollectible::ShowInteractPrompt(bool bShow)
{
    if (InteractPromptWidget)
        InteractPromptWidget->SetVisibility(bShow);
}
