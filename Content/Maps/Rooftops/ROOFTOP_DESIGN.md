# Level 3 — Rainy Rooftops (Storm)
## MAP_Rooftops | 7 Witches | ALightningRevealSystem + UWetnessMovementModifier

**Atmosphere:** Hong Kong rooftops in a typhoon. Vertical, treacherous, beautiful.
**Time of day:** Night. Zero ambient light except city glow below and lightning above.
**Weather:** Full storm. Heavy rain. Wind 40 knots. Visibility 40m.
**Difficulty vs Level 2:** Maximum witch count (7). New movement physics (slippery).
**Key shift:** No crowd to blend into. Hiding is structural — behind chimneys, water tanks, ledges.

---

## Zone Layout (Side View — Vertical is the Primary Axis)

```
LEVEL 6 (Roof Peak)  ══════════════════════════════════════
  [Real Girl — penthouse terrace]   Witch 7 (guardian)

LEVEL 5 (High Rooftops) ══════════════════════════════════
  Zone C: Water tanks, signal towers, witch convergence zone

LEVEL 4 (Mid Rooftops) ═══════════════════════════════════
  Zone B: Maintenance walkways, glass skylights, laundry lines

LEVEL 3 (Lower Rooftops) ═════════════════════════════════
  Zone A: Accessible rooftops, AC units, satellite dishes

LEVEL 2 (Fire Escapes) ═══════════════════════════════════
  Transition zone — vertical connections between levels

LEVEL 1 (Street Level) ═══════════════════════════════════
  NOT PLAYABLE — visible below. Crowds, cars, neon (pure atmosphere)
```

**Top-down footprint:** Each building ~20m × 30m. Level spans 8 buildings connected by gaps, bridges, and maintenance walkways.

---

## Zone Details

### Zone A — Lower Rooftops (Entry, L3)
**Player spawn:** On the fire escape of Building 1, L3.
**Function:** Learning the wetness mechanic. Tutorial through consequence.
- Concrete and gravel surfaces — medium slipperiness
- One covered area (awning) — dry surface, normal movement
- 2 Witches patrol (W1, W2)
- First lightning strike happens within 15 seconds of level start

**First lightning reveal:**
  When the first strike hits, both W1 and W2 are in Zone A.
  Their silhouettes flash white against the rain — then the ghost outline lingers.
  Tutorial text: "The lightning revealed them. Watch for the next strike."

**W1 (Zone A North patrol):**
- Tell: Moves at full speed on metal grating (doesn't slip — supernatural)
- The tell is visible during the lightning reveal: she's on metal, she should be slower
- Speed: 260

**W2 (Zone A South patrol):**
- Tell: Shadow direction wrong during lightning (her shadow points toward the light, not away)
- Detection range: 35m (medium)

### Zone B — Mid Rooftops (Main Gameplay, L4)
**Function:** Primary navigation zone. Complex geometry. Multiple vertical paths.
- Mix of surfaces: metal grating (most slippery), concrete (medium), wood planks (medium)
- 3 Witches (W3, W4, W5)
- Skylights: can be broken (jump through → drop to Zone A-equivalent interior space, exit via stairwell)
- Laundry lines: usable as handholds (mantle/grab from MantleComponent)
- Water tanks: large cylindrical structures, good cover, NPC hiding spots

**Key danger:** Metal walkway between Buildings 3 and 4. 
- 40m of metal grating, exposed, no cover
- W3 patrols this exact walkway
- During lightning: W3's silhouette is visible but SO IS THE PLAYER'S (lightning goes both ways)
- Design intent: the reveal is mutual — the lightning is threat and tool simultaneously

**W3 (Metal walkway):**
- Tell: Doesn't react to rain (no "wet" animation, no shielding eyes from rain)
- Also: Steps on metal at normal speed during lightning-reveal (players notice)
- Speed: 270

**W4 (Zone B interior access):**
- Tell: Eye-flicker. Hardest to see in the dark.
- Uses vertical movement (can be on L3 or L4 in her patrol)
- Speed: 240

**W5 (Zone B rooftop gardens):**
- Tell: Voice echo — plays DIA_Witch_Search lines in this zone
- Patrols the rooftop garden (Zone B-East). Garden has grass — she doesn't slip here.
- A witch who doesn't slip on grass while player does → subtle tell
- Speed: 235

### Zone C — High Rooftops (Escalation, L5)
**Function:** Convergence zone. All remaining witches escalate toward here in final 3 minutes.
- Very few hiding spots — exposed metal antenna towers, one large water tank
- Surfaces: all metal — maximum slipperiness
- Must reach this zone to reach Zone D (real girl)
- Lightning strikes more frequently here (3× normal rate, antenna lightning rods)

**W6 (Zone C guardian):**
- Tell: No blink. At all. Visible in this well-lit zone during lightning flashes.
- Speed: 280 — fastest witch in the level

**W7 (Real girl guardian, L6 penthouse terrace):**
- Tell: Shadow doesn't match posture (her shadow-body is in a different stance)
- She won't leave Zone D — she's guarding the access point to the real girl
- Speed: 250

### Zone D — Penthouse Terrace (Real Girl, L6)
**Function:** Reward zone. Quiet despite the storm. She found a covered space.
- Under a large overhang — rain doesn't reach here
- Warm light from inside the penthouse apartment (not interior accessible)
- Real girl is huddled near the glass door, looking inside at a world she can't reach
- She whispers DIA_Girl_Prox_04: "I've been hiding here so long. I thought no one would come."

---

## Lightning Reveal Mechanic — Design Notes

**ALightningRevealSystem configuration for Level 3:**
```
StrikeInterval = 14.f
StrikeJitter   = 8.f  (strikes every 6–22 seconds)
FlashDuration  = 0.07f
RevealDuration = 0.18f
GhostFadeDuration = 1.8f
```

**MPC_Weather parameters used:**
- `LightningRevealIntensity`: witch emissive silhouette (white/blue during strike)
- `GhostIntensity`: afterimage fade (same color, fading over 1.8s)
- `RainWetness`: scalar 0→1 on all surface materials (wet-look sheen)

**Witch material setup:**
Witches share the base M_WomanCharacter material. Add to it:
- Emissive layer: `LightningRevealIntensity * SilhouetteColor` (white-blue #B0D4FF)
  Added on top of all lighting — so they glow in darkness
- Ghost emissive: `GhostIntensity * GhostColor` (same color, 30% opacity)
  Stays after strike fades — the "memory" of where they were

**Why the ghost works:**
Real lightning leaves a retinal afterimage. The ghost simulates this.
Gameplay benefit: players can navigate TOWARD or AWAY from the ghost position
for 1.8 seconds — enough time to make a move.

**Zone C strike amplification:**
Add a second ALightningRevealSystem in Zone C with StrikeInterval = 5.f, 
StrikeJitter = 2.f. This is the "antenna lightning" — much more frequent.

---

## WetnessMovementModifier — Level 3 Config

On BP_FindHerCharacter in Level 3:
```
UWetnessMovementModifier:
  bWetnessActive        = true
  RainIntensityScale    = 1.0
  SurfaceCheckInterval  = 0.15s
  DryRecoveryTime       = 1.2s
  LightningSystem       = [ref to ALightningRevealSystem in level]
```

**Slipperiness feel targets:**
- Metal: Player takes 2-3 steps to stop when sprinting. Wall-running also affected:
  WallRunComponent::WallAdhesionForce reduced by 25% on SurfaceType3 (add wet check)
- Concrete: Noticeable but manageable. Player learns to slow before turns.
- Grass (rooftop garden): Minor. Just slightly muddy.

---

## Vertical Navigation Design

Gap glide (ParkourComponent::GapGlide) is essential here.
Building gaps range from 3m to 8m. 5m is the glide sweet spot.
Larger gaps (>6m): Need wall-run to gain lateral speed before glide.

Mantle points:
- Every water tank has a mantleable lip (130cm height)
- Every AC unit is vault height (<130cm)
- Window ledges: grab points for swinging movement (future addition)

For every roof, ensure:
- At least one gap of 3-5m to an adjacent building
- At least two mantle-height objects (max 260cm)
- At least one wall suitable for 2s wall-run

---

## 5 Level Clues

| # | Type   | Location                           | Reveals              |
|---|--------|------------------------------------|----------------------|
| 1 | Photo  | Zone A — wet photograph on concrete| Her silhouette, rain |
| 2 | Object | Zone B — her scarf caught on antenna| Jasmine scent persists|
| 3 | Audio  | Zone C — phone shelter (waterproof) | Voice memo, no echo |
| 4 | Memory | Zone B — near the laundry lines     | Flashback_03        |
| 5 | Object | Zone D — penthouse window ledge     | Her initials scratched|

---

## Performance Notes

- Storm rain: Niagara system NS_StormRain — emit from overhead collision volume, not per-actor
- Lightning flash: DirectionalLight intensity keyframe (handled by ALightningRevealSystem)
- Wet surface sheen: MPC_Weather "RainWetness" scalar → R_Wet parameter on Megascans materials
- Wind particles: NS_WindParticles — sparse streaks moving laterally (performance: 2000 max)
- All buildings are Static Meshes (pre-built in UE5) — no physics simulation on buildings
- NPC count: 7 witches only. No crowd NPCs on rooftops. Lower memory budget → higher geometry detail.
