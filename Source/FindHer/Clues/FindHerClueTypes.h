#pragma once

#include "CoreMinimal.h"
#include "FindHerClueTypes.generated.h"

// ---- Clue classification --------------------------------------------------

UENUM(BlueprintType)
enum class EClueType : uint8
{
    Photo       UMETA(DisplayName="Photo"),           // texture pinned/dropped
    AudioLog    UMETA(DisplayName="Audio Log"),       // voice memo playback
    Object      UMETA(DisplayName="Object"),          // 3D prop to examine
    MemoryFlash UMETA(DisplayName="Memory Flashback"),// first-person cutscene
};

// ---- Trait IDs mapped to real-girl distinguishing features ----------------

UENUM(BlueprintType)
enum class ERevealedTrait : uint8
{
    None            UMETA(DisplayName="None"),
    SilverPendant   UMETA(DisplayName="Silver Pendant"),    // clue 1
    VoiceNoEcho     UMETA(DisplayName="Voice Without Echo"),// clue 2
    JasminePerfume  UMETA(DisplayName="Jasmine Perfume"),   // clue 3
    MoleLeftCheek   UMETA(DisplayName="Mole on Left Cheek"),// clue 4
    WarmerSkinTone  UMETA(DisplayName="Warmer Skin Tone"),  // clue 5
};

// ---- Intuition mode outline type ------------------------------------------

UENUM(BlueprintType)
enum class EIntuitionOutline : uint8
{
    None    UMETA(DisplayName="None"),
    Witch   UMETA(DisplayName="Witch (Red)"),   // stencil value 1
    Girl    UMETA(DisplayName="Real Girl (Gold)"),// stencil value 2
    Suspect UMETA(DisplayName="Unknown (Dim Red)"),// stencil value 3
};

// ---- Clue save record (for SaveGame serialization) ------------------------

USTRUCT(BlueprintType)
struct FCollectedClueRecord
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FName ClueID;

    UPROPERTY(BlueprintReadWrite)
    ERevealedTrait RevealedTrait = ERevealedTrait::None;

    UPROPERTY(BlueprintReadWrite)
    float CollectionTimeSeconds = 0.f;
};

// ---- Clue stencil values (for CustomDepth post-process) -------------------

namespace ClueStencil
{
    static constexpr int32 Witch    = 1;
    static constexpr int32 RealGirl = 2;
    static constexpr int32 Suspect  = 3;
}

// ---- Map coordinate config ------------------------------------------------

namespace MapConfig
{
    // World origin of the downtown map image (UU)
    static const FVector2D WorldMin = FVector2D(-10240.f, -10240.f);
    static const FVector2D WorldMax = FVector2D( 10240.f,  10240.f);
    // Map image size in pixels
    static const FVector2D MapImageSize = FVector2D(512.f, 512.f);

    inline FVector2D WorldToMapUV(const FVector& WorldLoc)
    {
        const float U = (WorldLoc.X - WorldMin.X) / (WorldMax.X - WorldMin.X);
        const float V = (WorldLoc.Y - WorldMin.Y) / (WorldMax.Y - WorldMin.Y);
        return FVector2D(FMath::Clamp(U, 0.f, 1.f),
                         FMath::Clamp(V, 0.f, 1.f));
    }
}
