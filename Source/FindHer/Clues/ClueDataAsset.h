#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Clues/FindHerClueTypes.h"
#include "ClueDataAsset.generated.h"

/**
 * Primary data asset defining a single clue.
 * Create instances in Content/Clues/Data/ for each of the 5 clues.
 * Reference via UClueCollectible.ClueAsset or hardcoded FPrimaryAssetId.
 */
UCLASS(BlueprintType)
class FINDHER_API UClueDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // ---- Identity ----

    /** Unique ID used as the save key. e.g. "CLUE_01_SilverPendantPhoto" */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Identity")
    FName ClueID;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Identity")
    EClueType ClueType = EClueType::Photo;

    // ---- Display ----

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Display")
    FText ClueTitle;

    /** Short description shown in journal — 1-2 sentences max */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Display",
        meta=(MultiLine=true))
    FText ClueDescription;

    /** Journal thumbnail (512×512 recommended). For Photo: the actual photo. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Display")
    UTexture2D* JournalImage;

    // ---- Pickup ----

    /** 3D mesh shown in world for Object clues. Null for Photo/Audio/Memory. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Pickup")
    UStaticMesh* PickupMesh;

    /** Sound played when player collects this clue (short sting, ~2s) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Pickup")
    USoundBase* PickupSound;

    /** Particle system burst on collect (optional) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Pickup")
    UParticleSystem* PickupVFX;

    // ---- Audio Log specific ----

    /** For AudioLog clues: the voice memo audio asset */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|AudioLog",
        meta=(EditCondition="ClueType==EClueType::AudioLog"))
    USoundBase* VoiceMemoAudio;

    /** Transcript shown while audio plays */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|AudioLog",
        meta=(MultiLine=true, EditCondition="ClueType==EClueType::AudioLog"))
    FText VoiceMemoTranscript;

    // ---- Memory Flashback specific ----

    /** For MemoryFlash clues: the Level Sequence asset to play */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Memory",
        meta=(EditCondition="ClueType==EClueType::MemoryFlash"))
    TSoftObjectPtr<class ULevelSequence> MemorySequence;

    /** Duration in seconds to fade in/out around the flashback */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Memory",
        meta=(EditCondition="ClueType==EClueType::MemoryFlash"))
    float FlashbackFadeDuration = 1.5f;

    // ---- Trait revelation ----

    /** Which real-girl trait this clue reveals */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Trait")
    ERevealedTrait RevealedTrait = ERevealedTrait::None;

    /** Text shown in the Traits tab after collecting this clue */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Trait",
        meta=(MultiLine=true))
    FText TraitRevealText;

    /** Icon for the trait in the Traits board (64×64 recommended) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Trait")
    UTexture2D* TraitIcon;

    /** Level sequence or Blueprint event name fired on trait reveal (optional) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Clue|Trait")
    FName TraitRevealEventName;

    // ---- Asset manager ----
    virtual FPrimaryAssetId GetPrimaryAssetId() const override
    {
        return FPrimaryAssetId(TEXT("ClueDataAsset"), ClueID);
    }
};
