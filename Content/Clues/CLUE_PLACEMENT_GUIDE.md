# Find Her — Clue Placement Guide
## 5 Clues Placed in L_Downtown_01

---

## Placement Overview

```
DOWNTOWN MAP — Clue locations
                    
  Zone D (Night Market)
  ────────────────────
  [C5] Photo strip under lantern string
        at market archway entrance
        
  Zone C (Back Alleys)  Zone A (Transit Hub)
  ───────────────────   ───────────────────
  [C2] Cracked phone    [C4] Memory trigger
       at alley          volume at subway
       junction 2        platform pillar
  [C3] Hair tie on
       alley ledge
       
  Zone B (Main Street)
  ─────────────────────
  [C1] Polaroid pinned
       to apartment door
       Building 3 East
```

---

## Clue 1 — Polaroid Photo (Zone B)

**Actor**: `BP_ClueCollectible_01` (subclass of BP_ClueCollectible)  
**Position**: Building 3 East, Zone B — door at street level  
**World Location**: approximately (2400, -800, 90)  
**Rotation**: (0, 90, 0) — flat against door surface

**Setup in UE5:**
```
1. Place BP_ClueCollectible in Level
2. Set ClueAsset = DA_Clue_01_SilverPendant
3. Set StaticMesh = SM_Polaroid
4. Rotate so photo faces outward from door
5. Add a PointLight component (amber, 150 lux, 80cm radius) to make it glow
6. ProximityRadius = 200cm
7. Actor Tags: ["Clue", "CluePhoto"]
```

**Environment context**: The polaroid is pinned with a thumbtack at eye level. A small strip of red tape marks the door frame. The building facade above has faded "FOR RENT" text.

**Scripting — pinned note prop:**
```blueprint
BP_ClueCollectible_01 → Event Begin Play:
  If ClueSubsystem.HasClue("CLUE_01_SilverPendant"):
    SetActorHiddenInGame(true)
    SetActorEnableCollision(false)
```

---

## Clue 2 — Cracked Phone / Audio Log (Zone C)

**Actor**: `BP_ClueCollectible_02`  
**Position**: Zone C, Alley Junction 2 — near dumpster  
**World Location**: approximately (-1200, 2600, 20)  
**Rotation**: (0, 47, -5) — slightly rotated, like it was dropped

**Setup in UE5:**
```
1. Place BP_ClueCollectible in Level
2. Set ClueAsset = DA_Clue_02_VoiceMemo
3. Set StaticMesh = SM_CrackedPhone
   Source: Sketchfab search "cracked phone free"
   Fallback: Create simple box mesh 7×14×1cm, apply M_CrackedPhone material
4. Add emissive pulse to M_CrackedPhone:
   - EmissiveColor: cyan #00BFFF
   - Pulse: sin(Time * 2.0) * 0.3 + 0.7
5. Add ambient sound: SFX_PhoneLoop (low static hum, radius 400cm)
6. ProximityRadius = 250cm (voice memo plays only when very close)
7. Actor Tags: ["Clue", "ClueAudio"]
```

**Ambient setup**: The puddle decal nearest to this clue should be tagged "PuddleDistortable" since Witch 3 patrols nearby. The phone glow reflects faintly in the puddle.

**Audio playback — on Interact:**
```blueprint
OnClueCollectedFX (in BP_ClueCollectible_02):
  Play Animation: raise phone to "face" (small camera shake, 0.3s)
  Wait 0.2s
  Play VoiceMemoAudio: DA_Clue_02.VoiceMemoAudio at 80% volume
  Show RichTextBlock "Transcript" overlay (fade in 0.5s)
  Wait for audio duration
  Fade out transcript
  Destroy
```

---

## Clue 3 — Jasmine Hair Tie / Object (Zone C)

**Actor**: `BP_ClueCollectible_03`  
**Position**: Zone C, dead-end north wall  
**World Location**: approximately (-1600, 3200, 85)  
**On**: stone ledge, 85cm above ground

**Setup in UE5:**
```
1. Place BP_ClueCollectible in Level
2. Set ClueAsset = DA_Clue_03_JasminePerfume
3. StaticMesh = SM_HairTie
   Sketchfab: search "elastic hair tie ring" → free download FBX
   Scale: 0.3 (very small object — 2cm diameter)
4. Add URotatingMovementComponent: RotationRate Z=30 (slow rotation)
5. Idle Niagara: NS_ClueIdleShimmer (small golden dust particles around it)
   Create NS_ClueIdleShimmer:
     - GPU Sprites, 5 particles/s
     - Color: #FFE8A0 (golden)
     - Size: 0.5–1.5cm  
     - Lifetime: 2s
     - Velocity: upward 5cm/s + random sphere 2cm/s
6. ProximityRadius = 150cm (must be close to see it)
7. Actor Tags: ["Clue", "ClueObject"]
```

**Lighting**: Place a USpotLight above pointing down, 50 lux, 60cm radius, angle 30°. Creates a visible pool of light on the ledge to draw the player's eye.

**On Collect:**
```blueprint
OnClueCollectedFX:
  Play NS_JasmineParticle (golden petal burst, 0.8s)
  Camera shake: CS_Subtle_Discovery (very slight 0.3s shake)
  Show floating text "+CLUE" fade up 1s
```

---

## Clue 4 — Memory Flashback Volume (Zone A)

**Actor**: `BP_MemoryFlashbackVolume` (AMemoryFlashbackVolume subclass)  
**Position**: Zone A, subway entrance — platform level, south pillar  
**World Location**: approximately (0, 400, -280) (underground, below street level)

**Setup in UE5:**
```
1. Place BP_MemoryFlashbackVolume in Level
2. Set MemoryClueAsset = DA_Clue_04_MoleMemory
3. TriggerExtent = (300, 300, 200)
4. FreezePlayerDuringFlash = true
5. bOneShot = true
6. Create LS_Memory_MoleFlashback Level Sequence (see below)
7. Assign MemorySequence = LS_Memory_MoleFlashback
```

**Memory shimmer trigger area:**
Add a Niagara emitter `NS_MemoryShimmer` around the trigger area:
```
Sphere spawn, radius 200cm around trigger center
Particles: white dust, very slow upward drift
Opacity: 0.15 (barely visible — player notices when they walk through)
```

**Creating LS_Memory_MoleFlashback:**
```
Content Browser → Cinematics → Level Sequence → LS_Memory_MoleFlashback

Add track: CineCameraActor (BP_MemoryCamera — a dedicated camera actor)
  Key frames:
    0:00  — Position: same as player start inside volume (first-person implied)
            Focal Length: 85mm, Aperture: f/2.0, DOF: near-clip 20cm
    0:15  — Camera push forward 50cm
    0:25  — Cut to: close-up of RealGirl actor (static pose, neutral expression)
    1:00  — Push to: extreme close-up, left cheek area
            PostProcess: desaturate 80%, add film grain 0.3
    1:15  — Pull back, blur
    1:24  — End

Add track: RealGirl actor (BP_RealGirl)
  Position keyframe: static position in subway set piece (off to the side)
  Visibility: Hidden before 0:25, Visible 0:25-1:15, Hidden after
```

**Audio for flashback:**
```
Add Sound track to Level Sequence:
  0:00-0:15: SFX_MemoryWhoosh (soft, reverby transition)
  0:25-1:15: SFX_MemoryAmbient (distant, muffled sounds)
  1:15-1:24: SFX_MemoryWhoosh reversed (exit)
```

---

## Clue 5 — Photo Strip (Zone D)

**Actor**: `BP_ClueCollectible_05`  
**Position**: Zone D, Night Market archway entrance — leaning against post  
**World Location**: approximately (3800, 1200, 10)  
**Rotation**: (0, 180, 8) — leaning slightly

**Setup in UE5:**
```
1. Place BP_ClueCollectible in Level
2. Set ClueAsset = DA_Clue_05_SkinTone
3. StaticMesh = SM_PhotoStrip (horizontal strip, 20×8cm)
   Or use SM_Polaroid scaled (2.5, 1, 0.8)
4. Material: M_CluePhoto with texture T_Clue05_SkinComparison
   Side-by-side comparison: warm skin left, cool skin right
   Add UV offset animation: subtle static scanline effect (0.02 intensity)
5. ProximityRadius = 220cm
6. Actor Tags: ["Clue", "CluePhoto"]
```

**Environment context**: The photo strip is wedged in a crack in the archway stone, catching the warm lantern glow from the market entry. The warm market lighting makes the "warm skin" side of the photo clearly readable.

---

## Player Interaction Wiring

Add to `FindHerCharacter.cpp` — wire the E key to clue interaction:

```cpp
// In FindHerCharacter.h, add:
UFUNCTION(BlueprintCallable, Category="Interaction")
void TryInteract();

// In FindHerCharacter.cpp SetupPlayerInputComponent():
PlayerInputComponent->BindAction("Interact", IE_Pressed, this,
    &AFindHerCharacter::TryInteract);

// TryInteract() implementation:
void AFindHerCharacter::TryInteract()
{
    // Forward LineTrace to find clue collectible
    FVector Start, End;
    GetController()->GetPlayerViewPoint(Start, FVector Dir;
    // ... standard linetraces pattern
    
    // Or: check all nearby AClueCollectible actors by overlap
    TArray<AActor*> Nearby;
    UKismetSystemLibrary::SphereOverlapActors(this, GetActorLocation(),
        200.f, {EObjectTypeQuery::ObjectTypeQuery3}, AClueCollectible::StaticClass(),
        {this}, Nearby);
    
    for (AActor* A : Nearby)
    {
        if (AClueCollectible* Clue = Cast<AClueCollectible>(A))
        {
            if (Clue->IsPlayerInRange())
            {
                Clue->Interact(this);
                break;
            }
        }
    }
}
```

**Input Action setup** (in `Content/Input/IA_Interact.uasset`):
```
Type: Digital (Bool)
Key: E
Triggers: Pressed
```

---

## Phone Open/Close Wiring

In player's HUD Blueprint (WBP_PlayerHUD) or FindHerCharacter:
```blueprint
InputAction Tab → Pressed:
  PhoneWidget.TogglePhone()
```

Or in C++ FindHerCharacter:
```cpp
// SetupPlayerInputComponent:
PlayerInputComponent->BindAction("Phone", IE_Pressed, this,
    &AFindHerCharacter::TogglePhone);

void AFindHerCharacter::TogglePhone()
{
    if (PhoneWidgetInstance)
        PhoneWidgetInstance->TogglePhone();
}
```

---

## Intuition Mode Wiring

In FindHerCharacter or Player Blueprint:
```cpp
// Component is added in FindHerCharacter constructor:
IntuitionMode = CreateDefaultSubobject<UIntuitionModeComponent>(TEXT("IntuitionMode"));

// Input:
PlayerInputComponent->BindAction("Intuition", IE_Pressed, this,
    &AFindHerCharacter::TryActivateIntuition);

void AFindHerCharacter::TryActivateIntuition()
{
    IntuitionMode->TryActivate();
}
```

**Input Action** (IA_Intuition): Key Q, Type Digital

---

## Post-Process Material for Outlines (M_IntuitionOutline)

Create a Post Process Material in Content/Materials/PostProcess/:
```
Material domain: Post Process
Blendable location: Before Translucency

Node graph:
1. SceneTexture(CustomDepth) → extract R channel
2. SceneTexture(CustomStencil) → stencil value (1, 2, or 3)
3. Sobel edge detection on CustomDepth R channel
4. If edge AND stencil==1: output Red  (0.9, 0.1, 0.05) * EdgeIntensity
5. If edge AND stencil==2: output Gold (1.0, 0.8, 0.1) * EdgeIntensity
6. If edge AND stencil==3: output Dim  (0.4, 0.05, 0.05) * EdgeIntensity * 0.5
7. Multiply by step function (edge detect threshold 0.1)
8. Add on top of SceneColor

Edge thickness: 2px (controlled by Sobel kernel size 2)
```

Assign to PostProcessVolume in L_Downtown_01:
```
Post Process Volume → Materials → Add M_IntuitionOutline
Weight: 1.0 when IntuitionMode is active
BlendWeight driven by IntuitionModeComponent → driven via MPC or Timeline in BP
```

---

## Intuition Mode Slow Motion Visual Effects

Add to BP_FindHerCharacter → OnIntuitionActivated event:
```blueprint
OnIntuitionActivated:
  // Vignette + color shift
  PostProcessComponent.SetBlendWeight(1.0)
  Timeline_IntuitionBlend → drive:
    ChromaticAberration: 0 → 1.5 (0.2s)
    Vignette: 0.5 → 0.85 (0.2s)
    Saturation: 1.0 → 0.6 (0.3s)  [world desaturates slightly]
    FilmGrain: 0.15 → 0.4 (0.2s)

  // Sound
  Play SFX_IntuitionActivate (deep breath in, reverb swell)
  
  // Camera
  PlayerCameraManager.SetFOV(75)  [from default 90 — slight zoom]

OnIntuitionDeactivated:
  Reverse all above timelines
  Play SFX_IntuitionDeactivate (exhale, world snaps back)
  PlayerCameraManager.SetFOV(90)
```
