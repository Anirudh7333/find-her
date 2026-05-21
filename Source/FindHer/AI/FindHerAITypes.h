#pragma once

#include "CoreMinimal.h"
#include "FindHerAITypes.generated.h"

// ---- Shared AI state enum --------------------------------------------------

UENUM(BlueprintType)
enum class EWitchAIState : uint8
{
    Patrol      UMETA(DisplayName="Patrol"),
    Search      UMETA(DisplayName="Search"),
    Chase       UMETA(DisplayName="Chase"),
    Flank       UMETA(DisplayName="Flank"),
    Climb       UMETA(DisplayName="Climb"),
    Catch       UMETA(DisplayName="Catch"),
};

UENUM(BlueprintType)
enum class ERealGirlAIState : uint8
{
    Hide        UMETA(DisplayName="Hide"),
    ScaredIdle  UMETA(DisplayName="ScaredIdle"),
    CallOut     UMETA(DisplayName="CallOut"),
    Flee        UMETA(DisplayName="Flee"),
    Recognize   UMETA(DisplayName="Recognize"),
};

UENUM(BlueprintType)
enum class EWitchRole : uint8
{
    Unassigned  UMETA(DisplayName="Unassigned"),
    Chaser      UMETA(DisplayName="Chaser"),     // sprint directly at player
    FlankerLeft UMETA(DisplayName="FlankerLeft"),
    FlankerRight UMETA(DisplayName="FlankerRight"),
    Rooftop     UMETA(DisplayName="Rooftop"),    // takes high route
};

// ---- Hiding spot modifier types -------------------------------------------

UENUM(BlueprintType)
enum class EHidingSpotType : uint8
{
    None        UMETA(DisplayName="None"),
    Crowd       UMETA(DisplayName="Crowd"),       // -70% detection
    Dumpster    UMETA(DisplayName="Dumpster"),    // -100% detection
    DarkAlley   UMETA(DisplayName="DarkAlley"),   // -50% detection
    Shadow      UMETA(DisplayName="Shadow"),      // -30% detection
};

// ---- Blackboard key name constants ----------------------------------------

namespace BBKeys
{
    // Shared
    static const FName PlayerActor           = TEXT("PlayerActor");
    static const FName LastKnownPlayerLoc    = TEXT("LastKnownPlayerLocation");
    static const FName PatrolSplineActor     = TEXT("PatrolSplineActor");
    static const FName PatrolTargetLocation  = TEXT("PatrolTargetLocation");
    static const FName bCanSeePlayer         = TEXT("bCanSeePlayer");
    static const FName bPlayerHeard          = TEXT("bPlayerHeard");
    static const FName bIsNightTime          = TEXT("bIsNightTime");
    static const FName DetectionLevel        = TEXT("DetectionLevel");  // 0-1

    // Witch-specific
    static const FName WitchAIState          = TEXT("WitchAIState");
    static const FName FlankTargetLocation   = TEXT("FlankTargetLocation");
    static const FName WitchRole             = TEXT("WitchRole");
    static const FName bClimbRequired        = TEXT("bClimbRequired");
    static const FName ClimbTargetLocation   = TEXT("ClimbTargetLocation");

    // Real girl-specific
    static const FName RealGirlAIState       = TEXT("RealGirlAIState");
    static const FName HidingSpotLocation    = TEXT("HidingSpotLocation");
    static const FName FleeTargetLocation    = TEXT("FleeTargetLocation");
    static const FName bPlayerHasClues       = TEXT("bPlayerHasClues");
    static const FName bWitchNearby          = TEXT("bWitchNearby");
    static const FName NearestWitchLocation  = TEXT("NearestWitchLocation");
}

// ---- Detection config constants -------------------------------------------

namespace DetectionConfig
{
    // Day sight
    static constexpr float SightRange_Day           = 4000.f;    // 40m
    static constexpr float SightRange_Night         = 6000.f;    // 60m (night bonus)
    static constexpr float SightFOV_Half            = 60.f;      // 120° total = ±60°
    static constexpr float HearingRange_Sprint      = 1500.f;    // 15m
    static constexpr float HearingRange_Walk        = 400.f;     // 4m

    // Detection build rate (units/sec) based on distance
    static constexpr float DetectionRateClose       = 0.8f;      // <10m
    static constexpr float DetectionRateMid         = 0.4f;      // 10-25m
    static constexpr float DetectionRateFar         = 0.15f;     // 25-40m
    static constexpr float DetectionDecayRate       = 0.25f;     // per second when not seen

    // Hiding spot multipliers (applied to detection build rate)
    static constexpr float HidingMult_Crowd         = 0.30f;     // -70%
    static constexpr float HidingMult_Dumpster      = 0.00f;     // -100%
    static constexpr float HidingMult_DarkAlley     = 0.50f;     // -50%
    static constexpr float HidingMult_Shadow        = 0.70f;     // -30%

    // Catch range
    static constexpr float CatchRange               = 200.f;     // 2m
    static constexpr float SearchTriggerRange       = 5000.f;    // 50m
    static constexpr float NightSpeedMultiplier     = 1.20f;     // +20%

    // Line-of-sight loss → return to patrol
    static constexpr float LoSTReturnDelay          = 20.f;      // 20 seconds
}
