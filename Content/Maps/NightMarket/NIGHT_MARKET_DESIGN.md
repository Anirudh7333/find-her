# Level 2 — Night Market (Dusk)
## MAP_NightMarket | 6 Witches + 1 Real Girl | UCrowdBlendComponent

**Atmosphere:** Taipei/Bangkok dusk market. Lanterns, food smoke, dense crowd.
**Time of day:** Dusk → night (level starts at golden hour, ends at full dark)
**Weather:** Clear, warm, humid. Occasional steam from food stalls.
**Difficulty vs Level 1:** More witches (+1), new mechanic, crowd obscures visual tells.

---

## Zone Layout (Top-Down, North = Top)

```
┌─────────────────────────────────────────────────────────┐
│                    ZONE E: Temple Gate                   │
│              [Real Girl start position]                  │
│         Stone gates, incense, quiet, fewer NPCs          │
├───────────┬─────────────────────────┬───────────────────┤
│  ZONE D   │      ZONE B: Main       │    ZONE C         │
│  Alley    │    Food Stall Strip     │    Lantern        │
│  Hiding   │  ████ DENSE CROWD ████  │    Square         │
│  Spots    │  Noodles│BBQ│Tofu stalls│  Open dance area  │
│  6 total  │   ██   ██   ██   ██    │                   │
├───────────┴────────────┬────────────┴───────────────────┤
│   ZONE A: Entry Market │      ZONE F: Night Canal       │
│   Player spawn here    │    Water reflections, boats     │
│   Lanterns, vendors    │    Witch patrol zone            │
└────────────────────────┴────────────────────────────────┘

Grid scale: each cell ≈ 40m × 40m
Total playable area: ~200m × 200m
```

---

## Zone Details

### Zone A — Entry Market (Player Spawn)
**Function:** Tutorial for crowd blend mechanic.
- 3 NPCs with "blend_tutorial" tag trigger a prompt: "You can blend into crowds [CROUCH HOLD]"
- Density: Medium (5-8 NPCs/100m²)
- One witch patrols this zone (easiest to spot — slowest, most obvious tells)
- Stalls: lantern vendors, fruit carts, souvenir stands (visual clutter, good cover)
- Lighting: Warm orange from dozens of paper lanterns, string lights
- Sound: Market chatter, vendor calls, distant music

**Witch 1 (Zone A patrol):**
- Tell: Eye-flicker (blinks wrong timing)
- Patrol route: Figure-8 around the two entry stalls
- Speed: 200 (slow, gentle)
- Detection range: 30m (dusk visibility)

### Zone B — Main Food Stall Strip (Core Mechanic Zone)
**Function:** Primary crowd-blend gameplay. Maximum NPC density.
- Density: Very High (15-20 NPCs/100m²) — the game's most crowded space
- 3 Witches patrol here (hardest zone)
- NPCs have tag "CrowdNPC" — crowd blend possible anywhere in this zone
- Crowd flows in a direction (east to west, following the smell of food)
- Witches are harder to spot because they blend with the crowd too
- Floor: wet stone, condensation from steamers — creates reflections

**Key gameplay beat:**
  The real girl is NOT here. Players who chase every figure in Zone B will waste time.
  Zone B is the distraction — the real girl is in the quiet Zone E (temple gate).

**Witch 2 (Zone B North):**
- Tell: Jasmine scent wrong (no audio line — witch says "The jasmine is mine. I wear it.")
- Patrol: between noodle stall and BBQ station

**Witch 3 (Zone B Center):**
- Tell: Voice echo (can be heard from behind stall → key tell)
- Patrol: Slower than crowd — odd in context

**Witch 4 (Zone B South):**
- Tell: No shadow (visible only when walking under a direct-down lantern)
- Patrol: Moves with crowd flow but turns 180° at wrong moments

### Zone C — Lantern Square
**Function:** Medium density, open area, good for visual confirms.
- Density: Low-Medium (3-5 NPCs/100m²)
- Open dance performance in center (distraction event)
- Two hiding spots: bamboo screen behind dance stage, behind lantern cart
- Lighting: Many point-source lanterns overhead — directional shadows help spot witch tells

**Witch 5 (Zone C):**
- Tell: Wrong blinking (eyes open during conversations where real people would blink)
- Patrol: Watches the dance performance, moves counterclockwise around square

### Zone D — Alley Network
**Function:** Escape routes, hiding spots, shortcut between zones.
- Very low NPC density — cannot crowd blend here
- 6 dumpsters/alcoves tagged "HidingDumpster" (from Stage 9 HidingComponent)
- Narrower paths — running here echoes (footstep sound design note)
- Used by players as safe transit between zones
- One of the 5 level clues is hidden here (torn photograph on wall)

### Zone E — Temple Gate (Real Girl Start)
**Function:** Quiet sanctuary. Emotional payoff zone.
- Density: Very Low (1-2 NPCs/100m²) — pilgrims, monks, a few visitors
- Incense smoke acts as decorative fog — no mechanical effect
- Lantern light: warm but dim, intimate
- Real girl is seated near the prayer bell, head down
- She whispers DIA_Girl_Prox lines when player approaches within 5m
- No witches patrol Zone E — it's the only safe zone in the level

**Real Girl positioning:**
- Start: Seated on stone steps near the bronze bell
- She moves slowly around Zone E after first contact (doesn't flee, stays nearby)
- She says DIA_Girl_Prox_06 ("The pendant. Do you see it?") on approach

### Zone F — Night Canal
**Function:** Visual spectacle, lower gameplay intensity, witch patrol zone.
- Paper lanterns float on the canal (Niagara system: NS_FloatingLantern)
- Boats (static or slow-moving) as platforms / hiding spots
- Water reflections of all lights — beautiful and disorienting
- Witch 6 patrols the canal footbridge

**Witch 6 (Zone F):**
- Tell: Steps in water with no splash (PhysicalMaterial Water check)
- Patrol: Footbridge → canal bank → footbridge (loop, 40s cycle)

---

## Witch Placement Summary

| Witch | Zone | Patrol Type  | Primary Tell        | Speed |
|-------|------|--------------|---------------------|-------|
| W1    | A    | Figure-8     | Eye flicker         | 200   |
| W2    | B    | Linear       | Wrong scent line    | 250   |
| W3    | B    | Crowd-follow | Voice echo          | 230   |
| W4    | B    | Counter-flow | No shadow           | 220   |
| W5    | C    | Circular     | Wrong blink timing  | 240   |
| W6    | F    | Looped path  | No water splash     | 210   |

---

## 5 Level Clues

| # | Type   | Location                         | Reveals                  |
|---|--------|----------------------------------|--------------------------|
| 1 | Object | Zone A — behind fruit cart       | A matchbox with her name |
| 2 | Photo  | Zone D — torn photo on wall      | Her face, Zone E steps   |
| 3 | Audio  | Zone B — phone call playing      | Her voice, no echo       |
| 4 | Memory | Zone C — near dance stage        | Flashback: Flashback_01  |
| 5 | Object | Zone E — prayer bracelet         | Silver, identical pendant|

---

## Crowd Blend Mechanic — Design Notes

**Tuning (Night Market specific):**
- MinNPCsToBlend = 3 (meets minimum in all of Zone B)
- NPCCheckRadius = 220cm (dense crowd, easy to satisfy)
- BlendInDuration = 0.9s (slightly faster than default — busy crowd moves fast)
- SprintBreakSpeed = 450 (same as default)

**Crowd density visual:**
- Zone B NPCs: 3 distinct crowd-NPC blueprints (BP_MarketVisitor_A/B/C)
- Each has: randomized outfit color, idle browsing animation, pathfinding between stalls
- All tagged "CrowdNPC" for UCrowdBlendComponent
- Witches are NOT tagged CrowdNPC — they don't count toward blend threshold

**Narrative context for mechanic:**
"You've been in this market before — maybe with her. You know how to move in a crowd.
You lower your head, match the shuffle, become nobody."

---

## Lighting Blueprint Notes

- All lanterns: Point Lights (color #FF9040, radius 150cm, intensity 200 candela)
- String lights: Emissive mesh with subtle flicker Material (MF_LanternFlicker)
- Canal water: Planar Reflection Actor, update every 2 frames (perf trade-off)
- Steam from stalls: Niagara system NS_StallSteam (spawn from stall grill locations)
- Dusk progression: DayNightCycle from Level 1 continues — sun sets during the level

## Performance Targets

- 60fps at 1080p target hardware (RTX 3070)
- Zone B max NPCs: 25 (above 25, spawn budget exceeded)
- LOD distance for NPC meshes: 20m (beyond: billboard LOD)
- Canal planar reflection: only 1 (do not stack reflections)
- Lanterns: instanced static mesh where possible, not individual actors

## Asset List

See MULTI_LEVEL_ASSET_GUIDE.md → Section: Night Market Assets
Key kits: Fab.com "Asian Night Market", "Street Food Stall", Quixel stone/lantern surfaces
