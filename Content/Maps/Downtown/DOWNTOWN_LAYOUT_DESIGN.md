# Find Her — Downtown District Layout Design
## Level: L_Downtown_01 | Size: ~2km × 2km playable area

---

## Zone Overview

The district is divided into 6 interlocking zones. Each zone has a distinct visual
identity but shares the same photorealistic art treatment (Megascans surfaces,
Lumen GI, VSM). The player never loads or unloads zones — World Partition handles
streaming invisibly.

```
┌──────────────────────────────────────────────────────────────┐
│                         NORTH                                │
│         ┌─────────────┬──────────────────┐                   │
│         │  ZONE C     │    ZONE D         │                   │
│         │  Back Alleys│    Night Market   │                   │
│         │  (narrow)   │    (dense/lit)    │                   │
│  WEST   ├─────────────┼──────────────────┤  EAST             │
│         │  ZONE B     │    ZONE E         │                   │
│         │  Main Street│    Financial      │                   │
│         │  (wide/neon)│    Plaza (open)   │                   │
│         ├─────────────┴──────────────────┤                   │
│         │         ZONE A                  │                   │
│         │    Transit Hub (start zone)     │                   │
│         │    (subway entrance, square)    │                   │
│         ├─────────────────────────────────┤                   │
│         │         ZONE F                  │                   │
│         │    Parking + Industrial         │                   │
│         │    (sparse, dark, rooftop)      │                   │
│                         SOUTH                                │
└──────────────────────────────────────────────────────────────┘
```

---

## Zone A — Transit Hub (Player Start Zone)

**Size**: 300m × 200m  
**Time of Day Lighting**: Always night (game starts 10pm)  
**Mood**: Busy, well-lit from above, underground entry point

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| Subway entrance (2 exits) | Center-south | Stairway down, orange lights |
| City square / plaza | Center | 60m × 60m open space, benches |
| Bus stop shelter (×3) | Perimeter | Glass + steel, neon ads |
| Information kiosk | NW corner | Digital displays |
| Bollards + planters | Street edge | 1m gaps — player can vault |
| Taxi rank | East side | 3 static taxi actors |
| Crowded pedestrian crossing | South exit | 8-lane wide, traffic lights |

### Spline Paths (Zone A)
- `SP_ZoneA_North_Sidewalk` — 180m, loops back around square
- `SP_ZoneA_East_BusRoute` — 250m, leads to Zone B junction
- `SP_ZoneA_Square_Loop` — 90m, circular around fountain

### Witch Assignments (Zone A start)
- Witch 4 (VoiceEcho): near bus shelter (dialogue range)
- Witch 7 (SilentFootsteps): crossing pedestrian area

---

## Zone B — Main Street (Primary Chase Corridor)

**Size**: 500m × 120m linear  
**Mood**: Blade Runner 2049 neon canyon — vertical LED signage, rain-reflecting pavement

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| 4-story commercial buildings (×16) | Both sides | Shops at ground level |
| LED billboard towers (×6) | Rooftop mounts | 8m × 4m animated textures |
| Neon shop signs (×40) | Facade level | Various colors/languages |
| Food stall cluster | Mid-block | 6 stalls, steam VFX |
| Fire escape (×4 buildings) | 2nd–4th floor | Climbable for player |
| Alley mouth to Zone C (×3) | Random spacing | Dark, narrow entries |
| Street lamps (×60) | Every 8m | Orange sodium arc style |
| Overhead wire canopy | Above street | Power lines + lanterns |
| Vendor cart obstacles (×12) | Sidewalk | Player-vaultable |

### Roof Access Points (Zone B)
```
Building 3 East: fire escape (2nd floor → 4th) → flat roof → connect to Zone D north
Building 7 West: parking structure ramp → roof → Zone C skybridge
Building 11 East: external staircase → water tower platform
```

### Spline Paths (Zone B)
- `SP_ZoneB_Main_East` — 480m, main sidewalk east direction
- `SP_ZoneB_Main_West` — 480m, main sidewalk west direction  
- `SP_ZoneB_FoodAlley` — 120m, weaves between stalls
- `SP_ZoneB_Road_Center` — 480m, road-level (cyclists/cars — not NPCs)

### Witch Assignments (Zone B)
- Witch 1 (EyeFlicker): in food stall cluster, facing away
- Witch 5 (HairSmoke): near alley mouth, leaning on wall
- Witch 6 (FingerElongate): window shopping, hands partially visible

---

## Zone C — Back Alleys (Evasion Zone)

**Size**: 300m × 300m labyrinthine  
**Mood**: Silent Hill alley — dark, wet, echo-heavy, wrong-feeling

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| Dumpster clusters (×18) | Mid-alley | Player can hide behind |
| Chain-link fences (×8) | Dead-end cuts | Player must go around |
| Puddle decals (×25) | Low spots | Static, fade in during rain |
| Manhole covers (×6) | Center alley | Decorative (not traversable) |
| Overhanging fire escapes (×8) | 2nd floor | Shadow/ambience only |
| Graffiti decals | All walls | Megascans graffiti overlays |
| Single flickering lamp (×4) | Junctions | 0.5Hz flicker, orange-red |
| Broken glass scatter | Near dumpsters | Decal + physics mesh |
| Alley cat spline walker (×3) | Ambient | Small animals for atmosphere |
| Door (locked, ×12) | Building sides | Opens for clue pickups only |

### Clue Cards in Zone C
- `CLUE_03` (Witch 2 / ShadowGlitch): inside cardboard box near junction 2
- `CLUE_07` (Witch 6 / FingerElongate): on door frame at dead end

### Witch Assignments (Zone C)
- Witch 2 (ShadowGlitch): wandering alley with floor lamp nearby
- Witch 3 (ReflectionGlitch): near large puddle decal cluster at junction 4

---

## Zone D — Night Market (Dense Lighting)

**Size**: 250m × 250m  
**Mood**: Crowded, festive but unsettling — too many faces

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| Market stall awnings (×30) | Grid layout | Fabric + neon edge lights |
| Food vendors (×15) | Between stalls | Steam particles |
| String light canopy | Above whole zone | 5000 bulbs — warm 2700K |
| Lanterns (×80) | At stall tops | Red/orange paper lanterns |
| Performer area | Center | Open circle, 20m |
| Crowd density | HIGH | 35-50 NPCs in this zone alone |
| Produce/goods props (×200) | Stall surfaces | Megascans food/fabric assets |
| Entry gate (2) | N+W entrances | Archway, red fabric banners |

### Witch Assignments (Zone D)
- Witch 7 (SilentFootsteps): walking through crowd (footsteps absent in noise)
- Real Girl (variant 0): walking quickly through, heading for Zone E

---

## Zone E — Financial Plaza (Open + Exposed)

**Size**: 400m × 300m  
**Mood**: Corporate cold — glass towers, white/blue lighting, empty at night

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| Glass skyscrapers (×4) | Background | Non-enterable, 40-60 stories |
| Corporate plaza fountain | Center | Off at night (dry basin) |
| Marble/concrete benches | Around fountain | Player resting spot |
| Security kiosk | South entry | Empty at night |
| CCTV poles (×8) | Perimeter | Decorative |
| Wide concrete expanse | All floor | 200m open sightlines |
| Skybridge to Zone C | North | Player traversal route |
| Underground garage entrance | East | Connects to Zone F |
| Police cordon tape | West corner | Crime scene prop |
| Helicopter spotlight | Scripted | Sweeps plaza on storm nights |

### Tactical Notes (gameplay)
Zone E is the most dangerous area — low cover, long sightlines.
Witches in Zone E trigger at full speed since they can see the player from far.
Player must cross only to reach the garage or rooftop skybridge.

### Witch Assignments (Zone E)
- Witch 1 (EyeFlicker): near fountain (exposed — player must approach carefully)

---

## Zone F — Parking Garage + Industrial Underbelly

**Size**: 300m × 150m  
**Mood**: Brutalist parking structure, flickering tubes, oil stains, empty cars

### Key Landmarks
| Asset | Position | Notes |
|-------|----------|-------|
| Parking garage (4 levels) | Main structure | 30 static car actors |
| Ramp to rooftop (level 4) | West ramp | Wide vehicle ramp |
| Rooftop level | Top floor | 360° view, open sky |
| Industrial pipes/ducts | Ceiling | Megascans metal assets |
| Yellow safety columns | Grid | Concrete pillars, 4m spacing |
| Fluorescent tube lights | Ceiling grid | 40% are flickering |
| Oil spill decals (×12) | Floor | Reflective surface |
| Sprinkler heads (×80) | Ceiling | Decorative |
| Stairwell (×2) | Corners | Player can sprint up |
| Loading dock | Ground level | Open bay, crate props |
| Graffiti (×20) | Pillars | Megascans spray decals |

### Rooftop (Zone F, Level 4)
The highest accessible point in the district. Clear sightline across the city.
- One clue card (`CLUE_08` — Witch 7 SilentFootsteps)
- Strong wind audio ambience
- Helicopter pad (decorative)
- Player can see all 6 zones from here at night (neon panorama)

### Witch Assignments (Zone F)
- Witch 4 (VoiceEcho): near stairwell, speaks on approach
- Witch 5 (HairSmoke): top of ramp, lit from below by sodium lamp

---

## Street Grid

```
Main arteries (30m wide, 2-lane + sidewalks):
  - Avenue 1 (N-S): Zones A → B → E
  - Avenue 2 (E-W): Zones B → D
  - Market Row (E-W): Zones D → C → B
  
Secondary streets (15m, 1-lane):
  - Connects Zone E → F (underground ramp)
  - Circles Zone C

Alleyways (3-6m wide):
  - 12 named alleys throughout Zone C
  - 6 service alleys between Zone B buildings
```

---

## Navigation Mesh Config

```ini
; In DefaultEngine.ini under [/Script/NavigationSystem.RecastNavMesh]
; NavMesh covers all 6 zones plus 5m margin

AgentHeight=192.0         ; player capsule height
AgentRadius=34.0          ; standard UE5 character
AgentMaxStepHeight=45.0   ; can step onto curbs
AgentMaxSlope=44.0        ; stairs OK

; Tile size for City Sample fidelity
TileSizeUU=1000.0
CellSize=10.0
CellHeight=10.0

; Generation at runtime since WorldPartition streams tiles
RuntimeGeneration=Dynamic
```

---

## World Partition Streaming Config

```
Cell size: 128m × 128m
Loading range: 512m around player
Unloading range: 640m (32m hysteresis)
Number of cells: ~16 × 16 = 256 cells
Loaded at any time: ~16 cells

Zone boundaries do NOT align with streaming cells —
zones were designed so transitions are always within a loaded area.
```

---

## Building LOD Strategy

| Distance from Player | LOD | Detail Level |
|---------------------|-----|-------------|
| 0-50m               | LOD0 | Full Nanite + VSM |
| 50-200m             | LOD1 | Nanite fallback mesh |
| 200-600m            | LOD2 | Billboard + impostor |
| 600m+               | LOD3 | Skybox card only |

All building meshes use **Nanite** — no manual LOD authoring needed.
Set `r.Nanite.MaxPixelsPerEdge=1.0` for highest quality.

---

## Audio Zones

| Zone | Ambience Asset | Key SFX |
|------|---------------|---------|
| A | `AMB_TransitHub` | Subway rumble, PA system, crowd murmur |
| B | `AMB_MainStreet` | Traffic, music bleed, rain on awnings |
| C | `AMB_BackAlley` | Dripping water, distant siren, footstep echo |
| D | `AMB_NightMarket` | Market chatter, music, sizzle sounds |
| E | `AMB_FinancialPlaza` | Wind, distant city, occasional car |
| F | `AMB_ParkingGarage` | Fluorescent hum, concrete echo, drip |

All ambient sounds use **Metasound** graphs with:
- Distance attenuation (linear, falloff start 300cm, max 3000cm)
- Reverb per zone (alley = high reverb, plaza = medium, street = low)
- Rain layer crossfades in when WeatherSystem transitions to LightRain+

---

## Clue Card Placement Summary

| Clue | Zone | Location |
|------|------|----------|
| CLUE_01 | A | On subway notice board |
| CLUE_02 | B | On food stall table near Witch 1 |
| CLUE_03 | C | In cardboard box, alley junction 2 |
| CLUE_04 | C | Next to large puddle, junction 4 |
| CLUE_05 | D | On market stall counter |
| CLUE_06 | B | On fire escape 2nd floor landing |
| CLUE_07 | C | On door frame, dead end |
| CLUE_08 | F | Parking garage rooftop |

---

## Designer Notes

**Density principles**:
- Zone A + D: crowded (50-80 NPCs) — witches blend in
- Zone B: medium (20-40 NPCs) — main gameplay zone
- Zone C: sparse (5-10 NPCs) — isolation, tension
- Zone E: very sparse (0-8 NPCs) — danger, exposure
- Zone F: empty (0-5 NPCs) — pure dread

**Chase corridor design**:
- Every street has at least 1 alley mouth within 30m
- No dead ends longer than 15m without a vaultable object
- Fire escapes are placed every 3-4 buildings on Zone B
- All alleys in Zone C eventually connect (no true dead ends for the player)

**Puddle placement**:
- 25 static puddles in Zone C (best for Witch 3 tells)
- 12 puddles in Zone B (rain runoff, curb edges)
- 8 puddles in Zone F (oil+rain mix)
- Zero puddles in Zone E (open concrete — dries fast)
