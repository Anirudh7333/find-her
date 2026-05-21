# Optimization Guide — Find Her

Target: 60 FPS @ 1440p (High preset + TSR) on RTX 3070 / RX 6800 XT.
Secondary targets: 40 FPS Steam Deck, 60 FPS PS5/XSX (dynamic resolution).

---

## 1. Nanite — Static Geometry

Nanite is enabled on import. Rules:

**Enable Nanite on:**
- All Megascans assets (already Nanite-ready)
- Environment props > 500 polys
- Building shells, floor geometry, wall panels
- Any static mesh visible in > 3 levels

**Do NOT enable Nanite on:**
- Skeletal meshes (not supported)
- Runtime-spawned procedural meshes
- Decal projection planes
- Any mesh used as a collision primitive only

**Bulk enable in editor:**
1. Content Browser → filter by Static Mesh
2. Select all, right-click → Asset Actions → Bulk Edit via Property Matrix
3. Set NaniteSettings.bEnabled = true
4. Save all

**CVar tuning:**
```
r.Nanite.MaxPixelsPerEdge=1.0    ; High (shipping default)
r.Nanite.MaxPixelsPerEdge=2.0    ; Medium
r.Nanite.MaxPixelsPerEdge=4.0    ; Low / Steam Deck
```

---

## 2. LOD Setup — Skeletal Meshes

MetaHuman characters come with 4 LODs. Custom characters need:

| LOD | Distance | Max Triangles | Notes |
|-----|----------|--------------|-------|
| 0   | 0–5 m    | Full          | Cloth sim enabled |
| 1   | 5–15 m   | 50%           | Cloth sim disabled |
| 2   | 15–30 m  | 25%           | No morph targets |
| 3   | 30 m+    | 10%           | Merge to single material |

**Generate LODs:**
- Select skeletal mesh → LOD Settings tab
- Use Auto LOD with reduction percentages above
- Or import pre-reduced FBX LODs (preferred for protagonist/real girl)

**LOD bias CVars (applied by LODManager.cpp):**
```
r.SkeletalMeshLODBias=0    ; High — use authored LOD distances
r.SkeletalMeshLODBias=1    ; Medium — shift all LODs one step closer
r.SkeletalMeshLODBias=2    ; Low/Steam Deck — aggressive
r.SkeletalMeshLODBias=-1   ; Ultra — extend LOD0 slightly farther
```

---

## 3. Texture Streaming

All textures must be in the texture streaming pool.

**Pool sizes (set in DefaultDeviceProfiles.ini):**
```
PC High:     r.Streaming.PoolSize=3072    ; 3 GB
PC Low:      r.Streaming.PoolSize=1024    ; 1 GB
Steam Deck:  r.Streaming.PoolSize=768     ; 768 MB
PS5:         r.Streaming.PoolSize=6144    ; 6 GB
XSX:         r.Streaming.PoolSize=6144    ; 6 GB
```

**Rules:**
- Max texture size: 4096×4096 for hero assets, 2048 for environmental repeats
- Use texture groups (World, Character, UI) for streaming priority
- Set `LODBias=1` on textures > 2048 that are background-only
- Never set `NeverStream=true` on large textures

**Audit command:**
```
stat streaming
r.Streaming.FullyLoadUsedTextures 1    ; force all used textures in (for profiling)
```

---

## 4. Lumen Configuration

Lumen is enabled by default on High/Ultra. Disabled on Low/Steam Deck.

**High preset (shipping):**
```
r.Lumen.GlobalIllumination=1
r.Lumen.Reflections=1
r.Lumen.HardwareRayTracing=0    ; software Lumen unless on very high end
r.LumenScene.SurfaceCacheResolution=1.0
```

**Medium preset:**
```
r.Lumen.GlobalIllumination=1
r.Lumen.Reflections=0           ; screen-space reflections instead
```

**Low / Steam Deck:**
```
r.Lumen.GlobalIllumination=0
r.Lumen.Reflections=0
; Baked lighting fallback: use Static / Stationary lights with Lightmass
```

**PS5 hardware raytracing:**
```
r.RayTracing.Shadows=1          ; PS5 only — hardware shadows
```

---

## 5. Particle / Niagara Budgets

`fx.ParticlePerfBudget.MaxConcurrentFX` caps total live particles across all systems.

| Preset    | MaxConcurrentFX |
|-----------|----------------|
| Ultra     | 512            |
| High      | 256            |
| Medium    | 128            |
| Low       | 64             |
| Steam Deck| 32             |

**Niagara LOD setup:**
- Add Scalability Group to each system: Group 0 = Low, Group 1 = High
- In low group: reduce SpawnRate by 50%, reduce particle lifetime by 30%
- Crowd NPC ambient particles: spawn rate cap 5/sec per NPC at High, 2/sec at Low

---

## 6. Unreal Insights Profiling

**Setup:**
1. Package a Development build: `python Scripts/PackageGame.py --platform win64 --config development`
2. Launch Unreal Insights standalone: `Engine/Binaries/Win64/UnrealInsights.exe`
3. Launch the game with: `-trace=cpu,gpu,frame,log,bookmark`
4. Connect Insights to the running session

**Key traces to watch:**
- `GameThread` > 12ms → gameplay code bottleneck
- `RenderThread` > 14ms → GPU-bound (reduce shadow res, Lumen quality)
- `RHIThread` > 5ms → draw call count too high (merge meshes, use GPU instancing)

**Common bottlenecks in this project:**
- Crowd NPC tick (Night Market): use Significant Handler to suppress tick when > 30m
- WitchAIController BehaviorTree: set `MaxDesiredThinkTimePerFrame=5ms` in BT asset
- SphereOverlap calls in CrowdBlendComponent: already throttled to 0.25s interval — verify
- FogManager density recalc: already per-tick only when bQueenNearby=true

---

## 7. Draw Call Reduction

Target: < 2000 draw calls in any scene.

**Strategies:**
- Enable GPU instancing on all foliage (ISM / HISM components)
- Merge static prop clusters using Merge Actors tool (Window → Developer Tools → Merge Actors)
- Enable `r.MeshDrawCommands.DynamicInstancing=1` (default in UE5)
- Use Material Layers for variation instead of separate material assets
- Night Market props: use 3–4 master materials with instanced parameters, not 50+ unique materials

**Check draw calls:** `stat scenerendering` in Play mode

---

## 8. Memory Budget

| Category          | PC High   | PS5/XSX   | Steam Deck |
|-------------------|-----------|-----------|------------|
| Texture pool      | 3 GB      | 6 GB      | 768 MB     |
| Audio cache       | 32 MB     | 64 MB     | 16 MB      |
| Total RAM target  | 8 GB      | 14 GB     | 5.5 GB     |
| VRAM target       | 8 GB      | 10 GB     | 1 GB (iGPU)|

Run `stat memory` and `stat texturegroup` to audit in-game.

---

## 9. Shipping Build Flags

In `DefaultEngine.ini` (add under [/Script/Engine.RendererSettings]):
```ini
r.DefaultFeature.AutoExposure=1
r.DefaultFeature.MotionBlur=1
r.SupportStationarySkylight=True
r.SupportLowQualityLightmaps=True
r.SupportPointLightWholeSceneShadows=False
```

In `DefaultGame.ini`:
```ini
[/Script/EngineSettings.GeneralProjectSettings]
ProjectVersion=1.0.0
bShouldWindowsBuildUseDistribution=True
```
