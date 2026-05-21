# Find Her — Complete Witch Tells Reference
## Game Design Document — Internal

> This document lists all differentiators between the 8 women characters.
> Keep secret from playtesters until post-research reveal.

---

## THE REAL GIRL (Variant 0 — ARealGirlCharacter)

**Blueprint**: BP_RealGirl  
**MetaHuman**: MH_TheGirl (base, exported from MetaHuman Creator)  
**Skin Tint**: #FFE8D6 (warmer, more golden than witches)

| Differentiator | Type | How to Observe | Clue Required? |
|----------------|------|----------------|----------------|
| Mole on left cheek (small, 3mm) | Visual | Get within 2m and look at face | No |
| Silver pendant necklace | Visual | Look at chest area | No |
| Slightly warmer skin tone | Visual | Compare side-by-side | Clue #1 |
| Never fully faces the player | Behavioral | Watch from in front for 10s | Clue #2 |
| 0.3s hesitation before corners | Behavioral | Follow her around a corner | Clue #3 |

**Designer Note**: The mole and necklace are visible without clues but subtle.
The behavioral tells only become obvious once the player reads the clue card.

---

## WITCH 1 — EyeFlicker (Variant 1)

**Blueprint**: BP_Witch_EyeFlicker  
**Tell Component**: UTell_EyeFlicker  
**Skin Tint**: #FFF0E8 (standard witch base)

| Property | Value |
|----------|-------|
| Tell type | Visual — eye color |
| Interval | 6–10 seconds |
| Duration | 0.1 seconds |
| Observe requirement | Within 500cm, camera dot > 0.80 |
| What player sees | Eyes go momentarily solid black |
| Clue text | "Look into her eyes. Don't blink." |

**Implementation**: `UTell_EyeFlicker::OnTellBegin()` sets `EyeGlowIntensity(-1.f)` which triggers the EyeBlackAlpha material parameter on M_Woman_Head. The material blends iris + sclera to pure #000000 when EyeBlackAlpha == -1.

---

## WITCH 2 — ShadowGlitch (Variant 2)

**Blueprint**: BP_Witch_ShadowGlitch  
**Tell Component**: UTell_ShadowGlitch  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Visual — cast shadow |
| Interval | 7–14 seconds |
| Duration | 1.8 seconds (gradual drift back) |
| Observe requirement | Within 700cm, any angle (looking at ground) |
| What player sees | Shadow snaps to wrong position / distorted shape, drifts back |
| Clue text | "Her shadow lies. Watch the ground beneath her." |

**Implementation**: Character mesh has `CastShadow = false`. A `UDecalComponent` renders a custom blob shadow (M_BlobShadow projected downward). During the tell, it offsets ±40cm and changes scale, then slowly returns. Requires level to have a flat floor under the character (puddle or pavement).

---

## WITCH 3 — ReflectionGlitch (Variant 3)

**Blueprint**: BP_Witch_ReflectionGlitch  
**Tell Component**: UTell_ReflectionGlitch  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Visual — puddle/mirror reflection |
| Interval | 8–18 seconds |
| Duration | 2.5 seconds (triangle wave distortion) |
| Observe requirement | Within 450cm, player looking at puddle area |
| What player sees | Her reflection briefly warps / melts in puddles |
| Clue text | "She doesn't trust mirrors. Neither should you." |

**Implementation**: `USceneCaptureComponent2D` captures her from below into RT_Witch3_512x512. The puddle material in the level reads this render target when the witch is within 5m. A `DistortionStrength` scalar parameter applied in M_Puddle_Distort warps the UV sample — peak at 0.35 strength (barely perceptible but clearly wrong).

**Level Setup Required**: Place BP_PuddleDistortable (custom blueprint) wherever puddles exist in the city. These automatically detect nearby Witch3 and apply the render target.

---

## WITCH 4 — VoiceEcho (Variant 4)

**Blueprint**: BP_Witch_VoiceEcho  
**Tell Component**: UTell_VoiceEcho  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Audio — voice delay |
| Interval | N/A (fires on every spoken line) |
| Duration | Entire voice line + 0.05s |
| Observe requirement | Within 400cm (proximity only) |
| What player sees | Hears voice line twice: original + quiet echo 50ms later |
| Clue text | "Listen carefully. Some voices carry more than words." |

**Implementation**: Every time the AI plays a voice line, `PlayWithEcho()` is called instead of direct audio. A second `UAudioComponent` plays the same sound at -2 semitones and 30% volume, 0.05s delayed via `FTimerHandle`. All NPC voice assets for women must route through this component.

---

## WITCH 5 — HairSmoke (Variant 5)

**Blueprint**: BP_Witch_HairSmoke  
**Tell Component**: UTell_HairSmoke  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Visual — particle effect |
| Interval | 8–15 seconds |
| Duration | 2.0 seconds (bell curve) |
| Observe requirement | Within 350cm, camera dot > 0.70 |
| What player sees | Faint dark wisps rising from hair tips (peak 15 particles/s) |
| Clue text | "Something burns behind her beauty." |

**Implementation**: `NS_HairTipSmoke` Niagara system on 4 spawn points around head socket. SpawnRate driven by `UTell_HairSmoke::OnTellTick()` via bell curve. Particle size 1–3cm — requires the player to be close and looking. Also drives `SetHairTipSmoke()` material parameter which darkens hair tips slightly during the window.

---

## WITCH 6 — FingerElongate (Variant 6)

**Blueprint**: BP_Witch_FingerElongate  
**Tell Component**: UTell_FingerElongate  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Visual — skeletal deformation |
| Pattern | INVERSE: elongated when NOT observed, normal when watched |
| Transition speed | InterpSpeed 8.0 (snaps back in ~0.3s) |
| Observe requirement | Within 500cm, camera dot > 0.70 |
| What player sees | Glimpses fingers snapping from long back to normal |
| Clue text | "She hides her hands when you look at her." |

**Implementation**: Uses "Transform (Modify) Bone" nodes in ABP_Witch6 AnimGraph for all 8 distal finger bones (index/middle/ring/little × both hands). Scale multiplier on bone X-axis: Lerp(1.0, 1.45, FingerElongateAlpha). The alpha is 1.0 (elongated) when player NOT watching, and interpolates to 0.0 when player looks. Player must catch the transition moment.

---

## WITCH 7 — SilentFootsteps (Variant 7)

**Blueprint**: BP_Witch_SilentFootsteps  
**Tell Component**: UTell_SilentFootsteps  
**Skin Tint**: #FFF0E8

| Property | Value |
|----------|-------|
| Tell type | Audio — footstep absence |
| Pattern | Constant silence, occasional wrong-surface glitch |
| Interval | 10–20 seconds (glitch tell) |
| Duration | 0.05s (single sound event) |
| Observe requirement | Within 350cm (audio proximity) |
| What player sees | No footstep audio on resonant surfaces + rare wrong sound |
| Clue text | "She walks without making a sound. Not even on wet stone." |

**Implementation**: `OnFootstepAnimNotify()` intercepts the AnimNotify_Footstep Blueprint event (override in BP_Witch_SilentFootsteps, do NOT call Super). Outside tell window: returns without playing any sound. During tell window: plays `SFX_Footstep_Stone_Echo` (wrong surface for wet asphalt) at 5% volume.

---

## Clue System Integration

Each tell is registered with the ClueSystem when `WasObservedThisCycle() == true`:

```cpp
// In WitchCharacter.cpp (Tick):
if (TellComponent->WasObservedThisCycle())
{
    UClueSubsystem::Get(this)->RegisterObservation(VariantIndex, TellComponent->GetTellId());
    // After 3 observations of the same tell: unlock that witch's clue card
}
```

### Clue Cards (in-game collectibles near each witch's zone)
```
CLUE_01 (Any): "I found a note. One of them has a mark on her cheek."
CLUE_02 (Witch1): "I looked into her eyes and for a moment they were gone."
CLUE_03 (Witch2): "Something is wrong with her shadow."
CLUE_04 (Witch3): "The puddle showed something that wasn't there."
CLUE_05 (Witch4): "Her voice came twice. I'm sure of it."
CLUE_06 (Witch5): "There was smoke. From her hair."
CLUE_07 (Witch6): "I only saw it for a second. Her fingers."
CLUE_08 (Witch7): "Six pairs of footsteps. I only heard five."
```

---

## MetaHuman Setup in Editor (8 variants)

1. **Create base MetaHuman** (MH_TheGirl) — see METAHUMAN_SETUP_GUIDE.md
2. In UE5 Content Browser:
   ```
   Right-click MH_TheGirl folder → Duplicate → Rename MH_Witch1 ... MH_Witch7
   ```
3. Open each witch's BP:
   - Add the appropriate Tell component
   - Set VariantIndex (1–7)
   - Leave mesh, skeleton, materials IDENTICAL to base
4. For Real Girl only:
   - Set MoleOpacity material parameter = 1.0 on head mesh
   - Attach SM_SilverPendant to chest_socket
   - Set BaseSkinTint = #FFE8D6

**No mesh or texture changes between variants** — only component differences.
