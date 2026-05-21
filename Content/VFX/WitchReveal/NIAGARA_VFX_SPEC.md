# Witch Reveal — Niagara VFX Specification
## Location: Content/VFX/WitchReveal/Niagara/

---

## NS_RevealCrack — Face Crack Light System

**Purpose**: Cracks of supernatural light appear across the witch's face during reveal.
**Attachment**: head socket on WomanCharacter mesh.

### Emitter Settings
```
Emitter Name:    CrackLines
Loop:            Once (3.5s total, driven by CrackAlpha float parameter)
Spawn Rate:      0 (use Burst)
Burst Count:     8 initial cracks, +4 every 0.5s for 3s

Particle System:
  Renderer:      Ribbon renderer (for crack lines)
  Material:      M_CrackLight (Additive blend, emissive #39FF14 → #FFFFFF)
  Width:         0.3cm → 0.1cm over lifetime
  Lifetime:      0.8–1.2s per segment
  Velocity:      Outward from face normal, 5–15cm/s
  Color:         Start #39FF14 (neon green), End #FFFFFF
  Emissive:      8.0 → 0.0 over lifetime
```

### Material Parameters Driven by CrackAlpha (0→1)
```
CrackProgress → M_Woman_Base parameter
  0.0:  Normal face
  0.3:  First hairline cracks appear (opacity 20%)  
  0.6:  Cracks deepen, glow begins (opacity 60%)
  0.8:  Face fragmenting, bright glow (opacity 85%)
  1.0:  Full reveal — cracks at maximum, eye sockets glowing
```

### Material Node Graph — M_Woman_Base Crack Layer
```
Crack Texture (T_FaceCrack_Normal):
  → Lerp(BaseColor, EmissiveGreen, CrackProgress * CrackMask)
  → CrackMask: T_CrackPattern_01 (procedural Voronoi noise, scale 2.0)
  → EmissiveGreen: LinearColor(0.22, 1.0, 0.08) * 12.0 intensity
  → Add to Emissive output

Eye Glow Layer:
  → EyeBlackAlpha parameter (-1 = black, 0 = normal, 1 = glowing)
  → if EyeBlackAlpha < 0: override iris with pure black
  → if EyeBlackAlpha > 0: lerp iris → #39FF14 emissive glow
```

---

## NS_RevealSmoke — Black Body Smoke

**Purpose**: Dark smoke rises from the witch's body during reveal.

### Emitter Settings
```
Emitter Name:     BodySmoke
Loop:             Once (4.0s)
Spawn Rate:       0 (start) → 40/s (at t=0.5s) → 0 (at t=3.5s) via curve

Particle:
  Renderer:       Sprite renderer
  Material:       M_BlackSmoke (Translucent, Sort: BLENDABLEORDER)
  Size:           6cm → 40cm over lifetime (expand as they rise)
  Lifetime:       1.5–2.5s
  Velocity:       Z: +15 to +40 cm/s (upward drift)
                  XY: -5 to +5 cm/s (slight turbulence)
  Color:          #0A0A0A → transparent (Alpha: 0.8 → 0.0)
  SubUV:          4x4 smoke sheet animation, random start frame

Turbulence:
  Curl Noise:     Frequency 0.8, Strength 20
```

---

## NS_HairTipSmoke — Witch 5 Hair Smoke

**Purpose**: Subtle wisps of smoke from hair tips.

### Emitter Settings
```
Emitter:   HairTipSmoke
SpawnRate: Driven by SpawnRate float parameter (set by Tell_HairSmoke.cpp)
           Range: 0 → 15 particles/second

Spawn Location:   4 point locations (hair tip positions, manually placed in editor)
                  Left: (-5, 8, 18)cm from head socket
                  Right: (5, 8, 18)cm from head socket
                  Left: (-3, 5, 16)cm
                  Right: (3, 5, 16)cm

Particle:
  Size:      1–3cm
  Lifetime:  0.6–1.0s
  Velocity:  Z: +8 to +20cm/s  XY: -3 to +3cm/s
  Color:     #1A1A1A, opacity 0.0 → 0.4 → 0.0
  Material:  M_BlackSmoke (reuse from RevealSmoke, smaller scale)
```

---

## NS_EyeGlow — Eye Light Effect

**Attachment**: head socket, offset to each eye center.

```
Emitter:   EyeGlow
Type:      GPU Sprite (simple)
SpawnRate: 80/s when active
Size:      0.5–2cm
Lifetime:  0.1–0.2s
Velocity:  Radial outward from eye center, 1–4cm/s
Color:     #39FF14 (neon green), emissive 15.0
Intensity: Driven by Intensity float parameter (0–1 from C++)

Also:
  Point Light: attached at each eye, color #39FF14, radius 60cm
  Driven by:   Intensity * 400 lux
```

---

## Free Marketplace Packs to Download

Search these in Unreal Marketplace (filter: free):

| Pack Name | Use For |
|-----------|---------|
| "Advanced Smoke System" | Base material for NS_RevealSmoke |
| "Supernatural VFX Pack" | Inspiration for crack lines |
| "Niagara Magic Effects Free" | Eye glow base emitters |
| "Free VFX Pack" by Kenney | Smoke sprite sheets |

Manual download: marketplace.unrealengine.com → search above names.
