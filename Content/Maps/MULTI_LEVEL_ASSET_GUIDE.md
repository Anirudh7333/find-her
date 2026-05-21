# Find Her — Multi-Level Asset Sourcing Guide
## Levels 2–5 | Megascans, Sketchfab, UE5 Marketplace, Free Sources

---

## How to Access Megascans in UE5

**Fab.com** (replaced Quixel Bridge as of late 2024):
1. Install Fab plugin: UE5 Editor → Edit → Plugins → "Fab" → Enable
2. Browse at fab.com or in-editor via Fab panel
3. Megascans assets: filter by "Megascans" tag
4. Free with Unreal license: all Megascans surfaces, most props

Bridge Legacy (still works for downloaded assets):
- Quixel Bridge app → Connect to UE5 project → Download → Auto-imports to Content/Megascans/

---

## LEVEL 2 — Night Market Assets

### Megascans / Fab.com
```
Search terms → Asset type:
"asian tile" → MI_AsianTile_* (floor surfaces)
"wet stone" → MI_WetStone_* (night market ground)
"bamboo" → SM_BambooLattice (screens, dividers)
"wicker" → SM_WickerBasket (vendor props)
"fabric awning" → SM_FabricAwning (stall covers)
"paper lantern" → SM_PaperLantern (use with instanced static mesh)
"stone wall asian" → MI_StoneWall_Asian
```

Specific Fab packs (search by name):
- "Asian Street Props" — vendor carts, food containers, signs
- "Night Market Food Stall Kit" — includes grills, steamers, carts
- "Street Food Pack" — loose props (bowls, chopsticks, sauce bottles)

### Sketchfab (Free Download with Attribution)
Filter: Creative Commons (CC-BY or CC0)
```
Search: "night market stall" → download .fbx → import to UE5
Search: "chinese lantern" → SM_Lantern_Chinese
Search: "food cart" → SM_FoodCart_Street
Search: "wok fire" → combine with NS_WokFire Niagara
Search: "neon sign chinese" → SM_NeonSign_Chinese (emissive material)
```

### UE5 Marketplace
- "Asian Architecture Pack" (free/paid) — building facades, temple gate, stone wall
- "Crowd AI Pack" — pre-built NPC crowd system (integrates with existing CrowdManager)
- "Food Props Pack" — high-poly food items for stall hero props

### Unsplash Photo References (30 images — search terms)
```
Taipei night market
Bangkok street food night
Asian lantern festival street
Night market crowd
Street food stall grill
Paper lantern alley
Hong Kong night market
Shilin night market Taiwan
Raohe night market
Night market vendor light
Chinese temple gate night
Asian market lantern bokeh
Street food smoke steam
Night market rain reflections
Asia food stall outdoor
Festival lighting string lights
Food cart neon sign asia
Night market crowd blur
Temple incense smoke
Vendor alley lantern glow
```

---

## LEVEL 3 — Rainy Rooftops Assets

### Megascans / Fab.com
```
"rooftop gravel" → MI_RoofGravel (AC unit surrounds)
"metal grating" → MI_MetalGrating (walkways — enable wet parameter)
"rusted metal" → MI_RustedMetal (water tanks, old equipment)
"concrete urban" → MI_ConcreteUrban_Wet (already has wet variant)
"asphalt wet" → MI_Asphalt_Wet (large flat roof sections)
"tarred roof" → MI_RoofTar
"metal roof" → MI_MetalRoof_Corrugated
```

Key prop assets (Fab.com search):
- "HVAC Unit" — large AC props for cover
- "Water Tower" — cylindrical water tank, mantleable top
- "Rooftop Communication Tower" — antenna (lightning rod)
- "Urban Rooftop Props" — satellite dishes, vents, pipes

Weather VFX from Fab:
- "Rain VFX Pack" — Niagara rain system (better than engine default)
- "Puddle Deformation" — dynamic puddle ripples responding to rain

### Sketchfab
```
Search: "Hong Kong rooftop" → reference only (not downloadable for use)
Search: "rooftop AC unit" → SM_ACUnit_Rooftop
Search: "laundry line roof" → SM_LaundryLine
Search: "antenna tower" → SM_Antenna_Urban
Search: "fire escape ladder" → SM_FireEscape
```

### Unsplash Photo References (30 images)
```
Hong Kong rooftop rain
Urban rooftop night
Rooftop city night storm
Neon rain city night
Hong Kong skyline storm
Rooftop water tank
City lights rain puddle
Fire escape rain night
Urban ladder rooftop
City aerial night fog
Rooftop garden city
Metal walkway rain
Storm city night electricity
Lightning urban night
Wet metal grating
Hong Kong density aerial
City rooftop bokeh rain
Typhoon city building
AC unit rooftop urban
Antenna tower night sky
```

---

## LEVEL 4 — Abandoned Subway Assets

### Megascans / Fab.com
```
"concrete brutalist" → MI_ConcreteBrutalist (station walls)
"subway tile" → MI_SubwayTile_White (platform walls — age/dirt layered)
"rust surface" → MI_Rust_Heavy (gate hinges, ticket barriers)
"dirty concrete floor" → MI_ConcreteFloor_Dirty
"mold growth" → MI_Mold_Surface (damp walls)
"cave stone wet" → MI_CaveStone_Wet (tunnel walls)
```

Props (Fab.com):
- "Abandoned Subway Pack" — if available; search "subway station props"
- "Urban Decay Props" — broken tiles, debris, fallen ceiling pieces
- "Industrial Lighting" — emergency light strips, broken fixtures
- "Metro Seat" — old passenger benches

Lighting:
- "Emergency Light Strip" — SM_EmergencyStrip (baked, tagged "EmergencyLight")
- Bioluminescent moss: custom Niagara + emissive material (no Fab source — make it)
  Material: M_BioMoss = Base Color (dark) + Emissive (#40FF80 × 2.0 intensity, Perlin noise mask)

### Sketchfab
```
Search: "abandoned subway station" — multiple detailed models
Search: "metro ticket gate" → SM_TicketGate_Old
Search: "subway train car" → SM_SubwayCar_Abandoned
Search: "concrete pillar" → SM_ConcreteColumn
Search: "old piano" → SM_Piano_Upright (Station B setpiece)
```
Note: Many abandoned subway references are from real locations (Berlin U-Bahn, Detroit, Rochester).
Use as photographic reference for material/decal work.

### UE5 Marketplace
- "Underground Dungeon / Cave Pack" — stone tunnel geometry (repurpose for tunnel sections)
- "Decal Pack: Urban Decay" — graffiti, water stains, cracks

### Unsplash Photo References (30 images)
```
Abandoned subway station
Underground tunnel dark
Old metro station decay
Subway bioluminescence art
Abandoned train platform
Underground concrete brutalist
Metro station 1970s vintage
Abandoned train car interior
Dark tunnel light end
Subway tile decay
Emergency light red underground
Flooded basement dark
Graffiti tunnel underground
Underground moss growth
Metro station ghost station
Piano abandoned building
Concrete pillars underground
Dark corridor institutional
Abandoned station sunbeam
Underground water drip
```

---

## LEVEL 5 — Fog District Assets

### Megascans / Fab.com
The Fog District is the Level 1 Downtown reassembled wrongly.
Import the same assets from Level 1, apply a desaturated/damaged variant.

New assets needed:
```
"ash ground" → MI_Ash_Surface (Zone C — burned district)
"charred wood" → MI_Charred_Wood
"broken glass" → SM_BrokenGlass (scatter as debris in burned zone)
"foggy glass" → MI_Frosted_Glass (storefront windows — zero visibility through)
"peeling paint" → MI_PaintPeel (walls — city decay)
```

Fog atmosphere props (from Fab):
- "Fog Machine VFX" — local volumetric fog emitters placed at ground level
- "Street Detritus" — scattered paper, abandoned items (city-emptied-overnight feel)

### Sketchfab
```
Search: "abandoned city street" → environmental reference
Search: "fog forest" → concept ref for fog density visual target
Search: "ruined building facade" → SM_RuinedFacade
Search: "empty plaza" → Plaza geometry for Zone E
```

### UE5 Exponential Height Fog Settings (Level 5)
```
Fog Density:          0.025 (base) → runtime by AFogManager
Fog Falloff:          1.2
Second Fog Density:   0.01
Fog Height:           200.0 (ground fog)
Directional Scatter:  0.85 (anisotropic — fog is directional, not uniform)
Volumetric Fog:       ON (UE5 feature)
  Scattering:         0.1
  Extinction:         0.4
  Albedo:             Grey-white (color #C8C8C8)
  Emissive:           Zero
```

### Unsplash Photo References (30 images)
```
City fog night street
Silent Hill game aesthetic
Fog city building
Night street empty fog
Abandoned city street
Fog urban night light
City at night desaturated
Fog alley dark
Silent street night
Empty plaza fog
Fog light cone street
City light fog bokeh
Pre-dawn street fog
Industrial fog city
Dark fog building outline
Foggy empty road
Abandoned shop front fog
Pre-dawn empty city
Night fog lamp post
Eerie city atmospheric
```

---

## Shared Assets (All Levels)

### Character Assets
- **MetaHuman Creator** (Epic): All women share one MetaHuman base (from Stage 5)
  Level-specific cosmetic variation: outfit material instances per level
  Night Market: warm-tone clothing. Rooftop: practical outerwear.
  Subway: dark neutral clothing. Fog: pale, slightly translucent appearance.

### Environment Tools
- **Procedural Content Generation (PCG)** — UE5.4 built-in
  Use for: scattering props along streets (bottles, paper, debris)
  Create PCG graph: Input=Spline → Output=ScatterProps(SM_*, random rotate/scale)

- **Lumen** (enabled globally): handles dynamic lighting for all levels
  Subway: single light sources + bioluminescent emissives → Lumen handles bounce
  Fog: Lumen works with Volumetric Fog natively (ensure in Project Settings)

- **Nanite** (enable on all Megascans imports): automatic LOD, no manual setup needed

### Sound Assets (cross-level)
Already in SFX_LIBRARY.md. Additional for new levels:
```
SFX_City_MarketBuzz.wav    — Night Market crowd murmur loop
SFX_Storm_Thunder.wav      — Rooftop thunder (SFX_City_DistantSiren replaced)
SFX_Subway_Drip.wav        — Subway dripping water loop
SFX_Subway_PA.wav          — Old PA system crackle (one-shot ambient event)
SFX_Fog_Wind.wav           — Level 5 wind loop (different from Level 3 — lower, slower)
```

---

## Asset Import Checklist (Per Level)

- [ ] All Megascans surfaces: Nanite=ON, Virtual Texture=ON
- [ ] Prop static meshes: LOD Group = "SmallProp" or "MediumProp"
- [ ] All surfaces: assign correct Physical Material (for FootstepComponent)
  Metal grating → PhysMat_Metal (SurfaceType3)
  Stone tile → PhysMat_Concrete (SurfaceType1)
  Rooftop gravel → PhysMat_Gravel (SurfaceType2)
  Puddle areas → PhysMat_Water (SurfaceType7)
- [ ] NPC meshes: tag "CrowdNPC" on all Level 2 non-witch characters
- [ ] Emergency lights: tag "EmergencyLight" on all Level 4 emergency light actors
- [ ] Subway lamp props: tag "SubwayLamp" on all working lamp actors
- [ ] Level 3 surfaces: assign MPC_Weather "RainWetness" = 1.0 at level start
- [ ] Level 5 fog: assign MPC_Fog to AFogManager::MPC_Fog reference in level
