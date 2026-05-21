# Find Her — Downtown District Assembly Guide
## UE5.4 Editor Setup | Level: L_Downtown_01

---

## Step 1 — Create the Level

```
File → New Level → Open World (not empty!)
Save as: Content/Maps/Downtown/L_Downtown_01
```

Open World Partition Settings (toolbar or Shift+P → World Partition):
```
Cell Size: 12800 (128m in UU)
Loading Range: 51200 (512m)
```

---

## Step 2 — Configure Lighting

### 2a — Sky Atmosphere
```
Place → Lights → Sky Atmosphere
Transform: (0, 0, 0) — one global instance
Settings:
  Rayleigh Scattering Scale: 0.033
  Mie Scattering Scale: 0.003
  Aerial Perspective View Distance Scale: 1.0
```

### 2b — Sun (Directional Light)
```
Place → Lights → Directional Light
Actor name: BP_SunLight (converted to Blueprint)
Mobility: Movable
Settings:
  Intensity: 120000 lux (set via DayNightCycle at runtime)
  Temperature: 6500 (set via DayNightCycle at runtime)
  Use Temperature: ON
  Atmosphere Sun Light: ON (index 0)
  Cast Ray Traced Shadows: ON
  Shadow Amount: 1.0
  Dynamic Shadow Distance: 100000
```

Assign this actor to `DayNightCycle.SunLightActor`.

### 2c — Sky Light
```
Place → Lights → Sky Light
Actor name: BP_SkyLight
Mobility: Movable
Settings:
  Real Time Capture: ON (Lumen recaptures automatically)
  Intensity: 3.0 (driven by DayNightCycle)
  Recapture Sky: called by DayNightCycle each tick
```

Assign to `DayNightCycle.SkyLightActor`.

### 2d — Exponential Height Fog
```
Place → Visual Effects → Exponential Height Fog
Mobility: Movable
Settings:
  Fog Density: 0.02 (driven at runtime)
  Fog Inscattering Color: (0.6, 0.7, 0.9) day / (0.05, 0.08, 0.15) night
  Volumetric Fog: ON
  Volumetric Fog Scattering Distribution: 0.2
  Start Distance: 500
```

Assign to `DayNightCycle.FogActor`.

### 2e — HDRI Backdrop (Night Sky)
```
Place → Visual Effects → HDRI Backdrop
Asset: PH_blaubeuren_night_2k (from Assets/Downloaded/PolyHaven)
Intensity: 1.0
Size: 5000 (covers skybox)
```

Switch asset to `PH_between_bridges_2k` or `PH_belfast_sunset_2k` for
art direction tests with different sky moods.

---

## Step 3 — Weather + Day/Night Manager

Create a new Blueprint Actor:
```
Content/Blueprints/Environment/BP_EnvironmentManager
Parent: Actor
Add components:
  - UDayNightCycle (C++ component)
  - UWeatherSystem (C++ component)
  - UPuddleDecalSystem (C++ component)
```

### DayNightCycle config in BP
```
StartHour: 22.0 (10pm)
SecondsPerHour: 60.0
bAutoAdvanceTime: true
SunLightActor: → BP_SunLight reference
SkyLightActor: → BP_SkyLight reference
FogActor: → ExponentialHeightFog reference
```

### WeatherSystem config in BP
```
RainNiagaraSystem: → NS_Rain (create in step 6)
RainSplashSystem: → NS_RainSplash
MaxPuddles: 40
PuddleSpawnRadius: 1500
PuddleDecalMaterial: → M_Puddle_Distort
MinWeatherDuration: 120
MaxWeatherDuration: 480
WetMaterialCollections: → [MPC_CityWetness] (create below)
WetnessParameterName: Wetness
RainRippleParameterName: RainRippleIntensity
```

### Wire WeatherSystem → PuddleDecalSystem
In BP_EnvironmentManager's Event Graph:
```
WeatherSystem.OnWetnessChanged → PuddleDecalSystem.SetWetness
```

---

## Step 4 — Material Parameter Collection (Wetness)

```
Content Browser → Right-click → Materials → Material Parameter Collection
Name: MPC_CityWetness
Add Scalar Parameters:
  - Wetness            default: 0.0
  - RainRippleIntensity default: 0.0
```

In all ground/floor materials (M_Asphalt, M_Concrete, M_Pavement):
```
Add Collection Parameter node → MPC_CityWetness → Wetness
Feed into:
  - Roughness: lerp(base_roughness, 0.02, Wetness)   [wet = more specular]
  - Surface Normal: lerp(base_normal, wet_ripple_normal, Wetness * RainRippleIntensity)
  - Albedo: lerp(base_albedo, base_albedo * 0.85, Wetness * 0.6)  [slightly darker when wet]
```

---

## Step 5 — Crowd System Setup

### 5a — Create NPC Blueprint
```
Content/Blueprints/Crowd/BP_CrowdNPC
Parent: Character
Components:
  - UNpcSplineWalker (C++ component)
  - SkeletalMesh → City Sample mannequin or Mixamo female/male
  - CapsuleComponent: Height=180, Radius=34
Animation Blueprint: ABP_CrowdNPC (simple walk cycle blend space)
```

### 5b — Draw spline paths

For each zone, create a spline actor:
```
Content/Blueprints/Crowd/BP_SplinePath (parent: Actor)
Add USplineComponent
Tag the component with the zone name (e.g., "ZoneA_North")
```

Zone A minimum paths needed:
```
SP_ZoneA_North_Sidewalk   — 8 control points around the square
SP_ZoneA_East_BusRoute    — 6 control points along bus lane
SP_ZoneA_Square_Loop      — 6 control points, closed loop (Last = First)
```

See DOWNTOWN_LAYOUT_DESIGN.md for all path names per zone.

### 5c — Register paths

In any Level Blueprint or persistent actor's BeginPlay:
```cpp
UCrowdManager* CM = UCrowdManager::Get(this);
CM->NpcActorClass = BP_CrowdNPC::StaticClass();
CM->OutfitDataTable = DT_NpcOutfits;  // DataTable in Content/Data/
CM->TargetNpcCount = 60;
CM->ActiveRadius = 4000.f;

CM->RegisterSplinePath(SP_ZoneA_North, "ZoneA_North", /*loop=*/true);
CM->RegisterSplinePath(SP_ZoneA_East,  "ZoneA_East",  true);
// ... register all paths
```

### 5d — NPC Outfit DataTable
```
Content/Data/DT_NpcOutfits
Row type: FNpcOutfitRow
Rows (6 minimum):
  Row 0: Base_M   weight=3  (male, default outfit)
  Row 1: Business_M weight=1  (suit)
  Row 2: Casual_F weight=3  (female, casual)
  Row 3: Hoodie_M weight=2  (hoodie)
  Row 4: Coat_F   weight=2  (long coat)
  Row 5: Worker_M weight=1  (work clothes)
Material overrides: set top material on each row's SkeletalMesh slot 0
```

---

## Step 6 — Niagara Rain System (NS_Rain)

```
Content/VFX/Weather/NS_Rain
Type: GPU Sprites

Emitter: RainDrops
  Spawn Rate: driven by "SpawnRateScale" user variable × 3000
  Particle Lifetime: 0.3–0.6s
  Initial Velocity: (WindStrength × 200, 0, -1800) cm/s  [driven by "WindStrength" user]
  Sprite Size: (0.2, 1.5) cm  [thin streaks]
  Color: (0.6, 0.65, 0.75, 0.35) translucent

Emitter: SplashImpacts (child of RainDrops, on collision)
  Spawn: 2–4 per collision
  Lifetime: 0.15s
  Velocity: radial outward from impact + slight upward
  Size: 0.5–2cm
  Color: white at 0.8 alpha → 0.0

User Variables (set by WeatherSystem::TickRainVFX):
  float SpawnRateScale  0.0–1.0
  float WindStrength    0.0–1.0
```

---

## Step 7 — Place Witch Characters

Each witch requires:
```
1. Spawn point actor: BP_WitchSpawnPoint_Z{N} placed in zone
2. Witch Blueprint (BP_Witch_EyeFlicker, etc.) — set VariantIndex
3. NavMesh must cover her patrol area
4. AI Controller: assign in Blueprint defaults (AIController_WomanBase)
```

Placement per zone (see DOWNTOWN_LAYOUT_DESIGN.md Witch Assignments):
```
Zone A: Witch 4 (bus shelter), Witch 7 (crossing)
Zone B: Witch 1 (food stall), Witch 5 (alley mouth), Witch 6 (window shopping)
Zone C: Witch 2 (alley), Witch 3 (puddle cluster)
Zone D: Witch 7 second patrol / Real Girl (moving through)
Zone E: Witch 1 second patrol point (fountain)
Zone F: Witch 4 (stairwell), Witch 5 (ramp top)
```

Real Girl spawn: Zone D, near night market entry.

---

## Step 8 — Neon Lighting (200+ point lights)

### Neon sign lighting rule
Each neon sign mesh gets:
- 1 `RectLight` (or `PointLight`) inside the sign box
- Intensity: 800–2000 lux
- Attenuation Radius: 200–400cm
- Color: matches sign texture (red, blue, yellow, green, white)
- Cast Shadows: OFF (performance)
- Indirect Lighting Intensity: 2.0 (boosts Lumen bounce)

### Sodium arc street lamps
```
Every lamp post: 1 PointLight
Intensity: 400 lux
Attenuation: 600cm
Temperature: 2200K (very orange)
Cast Ray Traced Shadows: ON (only for nearest 4 to player — LOD shadow)
```

### Recommended light budget
```
Zone A: 30 lights (plaza spots + transit lights)
Zone B: 90 lights (neon signs + street lamps — densest)
Zone C: 20 lights (4 flickering lamps, spill from Zone B)
Zone D: 60 lights (market lanterns + stall strips)
Zone E: 15 lights (corporate white towers, plaza floods)
Zone F: 25 lights (parking fluorescents + ramp safety lights)
Total: ~240 dynamic lights
```

Enable Lumen Screen Space GI for indoor parking garage:
```
PostProcessVolume in Zone F:
  Lumen GI: ON
  Lumen Reflections: ON
  Final Gather Quality: 4
  Max Bounce Intensity: 2.0
```

---

## Step 9 — Post Process Volumes

### Global PostProcess (whole level)
```
Bloom: Intensity 0.35, Threshold 2.0 (neon sources bloom gently)
Lens Flare: ON, Intensity 0.1
Film Grain: Intensity 0.15 (photographic noise)
Color Grading:
  Saturation: (0.9, 0.9, 1.1, 1.0)  — boost blue channel for night
  Contrast: 1.1
  Shadows: (0.05, 0.05, 0.1)  — push shadows slightly blue
  Highlights: (1.0, 0.95, 0.9)  — warm highlights (neon)
Chromatic Aberration: Intensity 0.5, Start Offset 0.9
Vignette Intensity: 0.5
```

### Zone C PostProcess (alleys)
```
Bloom: Intensity 0.6 (faint lamps bloom harder in dark)
Contrast: 1.25
Shadows: (0.0, 0.02, 0.06)  — deeper blue-black shadows
```

### Zone F PostProcess (parking)
```
Color Grading Highlights: (0.8, 0.85, 0.6)  — fluorescent green-yellow tint
Film Grain: Intensity 0.25  — grittier
```

---

## Step 10 — Collision and Navigation Cleanup

1. Ensure all imported Megascans static meshes have:
   - Complex Collision: Use Complex As Simple (for thin walls)
   - NavMesh Obstacle: OFF (only dumpsters/kiosks should block NavMesh)

2. NavMesh modifier volumes:
   - Place NavModifierVolume over taxi rank, bus shelters, stalls (Obstacle type)
   - Place NavModifierVolume over rooftop edges (Null Area type — prevents AI from jumping off)

3. Run Build → Build Paths after placing all obstacles

4. Test: Shift+P → Nav Mesh Visualize → confirm green covers all walkable zones

---

## Step 11 — Final Checklist Before First Playtest

- [ ] DayNightCycle starts at hour 22.0 (10pm)
- [ ] WeatherSystem bAutoProgress = true (will trigger first rain after 2-8 min)
- [ ] All 8 women spawned and assigned VariantIndex 0-7
- [ ] NavMesh built and covers all 6 zones
- [ ] CrowdManager registered all spline paths
- [ ] MPC_CityWetness assigned to all ground materials
- [ ] HDRI Backdrop assigned to PolyHaven night HDRI
- [ ] PostProcess volumes placed (global + zones C and F)
- [ ] Rain Niagara system (NS_Rain) assigned in WeatherSystem
- [ ] PuddleDecalSystem: Witch3RenderTarget = RT_Witch3_512x512
- [ ] Static puddle actors tagged "StaticPuddle" and placed in Zone C
- [ ] All clue cards placed per DOWNTOWN_LAYOUT_DESIGN.md table
- [ ] PIE: verify sun moves, fog changes, stamina HUD appears on sprint
