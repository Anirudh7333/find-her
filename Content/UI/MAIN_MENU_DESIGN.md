# Find Her — Main Menu & UI Design Specification
## Board F: Dark Thriller — Complete UI System

---

## Color Palette (all hex values)

| Token | Hex | Usage |
|-------|-----|-------|
| Background | #0D0B10 | Base fill, overlays |
| Card | #1A1820 | Panel/card surfaces |
| Card Hover | #221F2A | Hovered panel state |
| Amber | #E8943A | Active, selected, interactive |
| Amber Dim | #8A5520 | Inactive accent |
| Cream | #EDE8E0 | Primary text |
| Text Dim | #9A96A0 | Secondary/hint text |
| Danger | #E83A3A | Detection/danger states |
| Caught | #FF0000 | Full detection bar |
| Overlay | #0D0B10 at 80% | Modal overlays |

---

## Typography

| Usage | Font | Weight | Size | Tracking |
|-------|------|--------|------|----------|
| Game title | Cormorant Garamond | Light | 72–96pt | +0.05em |
| Cinematic text | Cormorant Garamond | Italic | 24–36pt | +0.02em |
| Menu labels | Bebas Neue | Regular | 18–24pt | +0.08em |
| Body / description | Inter | Light (300) | 13–16pt | 0 |
| Captions / hints | Inter | Regular (400) | 10–12pt | +0.04em |
| HUD numbers | Bebas Neue | Regular | 14–18pt | 0 |

**Google Fonts download URLs (embed in UMG via font import):**
```
Inter:         https://fonts.google.com/specimen/Inter
Bebas Neue:    https://fonts.google.com/specimen/Bebas+Neue
Cormorant G.:  https://fonts.google.com/specimen/Cormorant+Garamond
```
Import as .ttf into `Content/UI/Fonts/`

---

## Main Menu Layout

```
┌─────────────────────────────────────────────────────────────────┐  1920×1080
│                                                                 │
│  ┌──── CINEMATIC BACKGROUND (full bleed) ────────────────────┐  │
│  │ Level Sequence: LS_MenuCinematic (looping, 30s)           │  │
│  │ Camera drifts slowly through empty downtown alley         │  │
│  │ Rain, wet reflections, neon lights                        │  │
│  │ Post process: desaturate 40%, vignette 0.8                │  │
│  └───────────────────────────────────────────────────────────┘  │
│                                                                 │
│  ┌─── LEFT GLASS CARD (680×680px, left 5% margin) ──────────┐  │
│  │  Background: #0D0B10 at 82% opacity + Fresnel edge        │  │
│  │  Border: 1px solid #E8943A at 15% opacity                 │  │
│  │  Padding: 60px all sides                                  │  │
│  │                                                           │  │
│  │  FIND HER                                                 │  │
│  │  Cormorant Garamond Light, 72pt, #EDE8E0                  │  │
│  │                                                           │  │
│  │  ── amber rule ────────────────── (2px, #E8943A, 120px)   │  │
│  │                                                           │  │
│  │  A woman is lost.                                         │  │
│  │  Find her before they do.                                 │  │
│  │  Inter Light 16pt, #E8943A, line-height 1.6               │  │
│  │                                                           │  │
│  │  [  NEW GAME      ]  ← Bebas Neue 20pt, #EDE8E0           │  │
│  │  [  CONTINUE      ]    Hover: #E8943A + 3px left border   │  │
│  │  [  SETTINGS      ]    Press: slight translate X+4px      │  │
│  │  [  QUIT          ]    Transition: 0.12s ease-out         │  │
│  │                                                           │  │
│  │  v0.1.0 · © 2026 Find Her                                 │  │
│  │  Inter Regular 10pt, #5A5560                              │  │
│  └───────────────────────────────────────────────────────────┘  │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

### Cinematic Background — LS_MenuCinematic

```
Level Sequence, 30s loop, in L_MainMenu (separate level from gameplay)

Camera: CineCameraActor "Cam_MenuDrift"
  Focal Length: 50mm → 35mm (slow zoom out over 30s)
  Aperture: f/1.4 (deep bokeh background)
  Focus: Street puddle in midground (~6m)

Keyframes:
  0:00  — Position: alley entrance (wide)
  15:00 — Position: moved forward 120cm (slow drift)
  30:00 — Loop back to 0:00 (seamless: match position)

Post Process (on CineCameraActor):
  Vignette: 0.75
  Saturation: 0.6
  Film Grain: 0.2
  Ambient Occlusion: On

Rain: NS_Rain at full intensity
Crowd NPCs: hidden (menu world has no gameplay actors)
```

### Button Animation (in WBP_MainMenu)

```
Hover state (Blueprint OnHovered → Animation):
  Timeline_BtnHover (0.12s):
    TextColor: #EDE8E0 → #E8943A
    BorderLeftThickness: 0 → 3px (amber)
    TranslateX: 0 → 8px

Unhover (reverse timeline):
  0.12s ease-in back to default

Click:
  TranslateX: 8 → 14px (0.06s) → spring back 0.1s
  Play SFX_UI_MenuClick at -14db
```

---

## Pause Menu Layout

```
Full-screen overlay (not its own level — overlaid on paused game)

RetainerBox (full screen, Blur Material M_UIBlur):
  Blur Radius: 12px
  Tint: #0D0B10 at 45% opacity

Centered card (360×480px):
┌──────────────────────────────────────────┐
│  PAUSED                                  │ Bebas Neue 32pt, #EDE8E0
│  ──────────────────────                  │ 1px amber rule
│                                          │
│  [ RESUME          ]                     │
│  [ SETTINGS        ]                     │
│  [ QUIT TO MENU    ]                     │
│                                          │
│  "ESC or START to resume"               │ Inter Light 11pt, #5A5560
└──────────────────────────────────────────┘
```

---

## Settings Panel Layout (WBP_Settings)

```
Full-screen dark modal (#0D0B10 at 95%):

Top bar (80px): tab row
  [ AUDIO ]  [ GAMEPLAY ]  [ DISPLAY ]  [ ACCESSIBILITY ]
  Active tab: amber underline + amber text

Content area (below tabs, scrollable):

─── AUDIO ──────────────────────────────────────────
  MASTER VOLUME     [───●────────────────] 60%
  MUSIC             [──────●─────────────] 80%
  SFX               [────────────●───────] 100%

─── GAMEPLAY ────────────────────────────────────────
  CHASE DIFFICULTY  [ Easy ▼ ]   ← ComboBox
  "Easy: Witches move slower and give up sooner."
  "Hard: Witches are relentless. Detection builds faster."

─── DISPLAY ─────────────────────────────────────────
  MOTION BLUR       [ ON / OFF ]  ← CheckBox toggle style

─── ACCESSIBILITY ───────────────────────────────────
  SUBTITLES         [ ON / OFF ]
  SUBTITLE SIZE     [───────●──] 16pt
  COLOR BLIND MODE  [ None ▼ ]   ← ComboBox
    None / Deuteranopia / Protanopia / Tritanopia
  CAMERA SHAKE      [ ON / OFF ]
  HIGH CONTRAST UI  [ OFF / ON ]

[ ← BACK ]  bottom-left, amber, Bebas Neue 18pt
```

### High Contrast UI mode

When `bHighContrastUI = true`:
```
Blueprint event OnSettingsChanged:
  Set all UTextBlock colors to pure white (#FFFFFF)
  Set all background panels to pure black (#000000)
  Set accent color to bright yellow (#FFFF00)
  Increase border thickness from 1px → 3px
  Increase font weight where possible
```

---

## Game Over Screen Layout (WBP_GameOver)

```
Full-screen, fades in from black over 1.5s:

─── Vertical stack, center-aligned ───────────────────

SHE CAUGHT YOU
Cormorant Garamond Italic 80pt, #EDE8E0
(letter-spacing +0.05em)

Fade in delay: 0.8s after black

────────────────────────────────────────────

You survived for 3:47
Inter Light 20pt, #E8943A

2 of 5 clues found
Inter Light 14pt, #9A96A0

Fade in delay: 1.5s

────────────────────────────────────────────

[ TRY AGAIN ]        [ MAIN MENU ]
Buttons: glass card style, 240×60px each
Fade in delay: 2.0s

────────────────────────────────────────────

Ambient sound: SFX_CaughtAmbient (low hum, reverb)
Music: Mus_GameOver (melancholic 8-bar phrase)
```

---

## Accusation Screen Layout (WBP_Accusation)

```
Centered modal (720×680px) + dark overlay:

┌──────────────────────────────────────────────────────┐
│  ACCUSE?                                             │ Bebas Neue 36pt, #E8943A
│  ─────────────────────────────────────────────────── │
│                                                      │
│  [CHARACTER PORTRAIT - 160×200px, left-aligned]      │
│  Name: "Woman #4" or "Unknown"                       │
│  Inter Medium 14pt, cream                            │
│                                                      │
│  EVIDENCE COMPARISON                                 │ Bebas Neue 16pt, amber
│  ─────────────────────────────────────────────────── │
│  ✓  Silver crescent pendant    [VISIBLE on accused]  │ green / red
│  ✓  No voice echo              [SILENT]              │
│  ?  Jasmine scent              [NOT COLLECTED]       │ grey (locked)
│  ?  Left cheek mole            [NOT COLLECTED]       │
│  ?  Warmer skin tone           [NOT COLLECTED]       │
│                                                      │
│  "This is your only accusation. Choose carefully."   │ Inter Light 12pt, dim
│                                                      │
│  [ CONFIRM ACCUSATION ]     [ CANCEL ]              │
└──────────────────────────────────────────────────────┘

Trait row colors:
  Clue not collected: #5A5560 grey, ? icon
  Clue collected + matches: #40D970 green, ✓ icon
  Clue collected + doesn't match: #E83A3A red, ✗ icon
```

---

## Free Asset References

### Figma UI Kits
- **"Dark Game UI Kit"** — search Figma Community: `game UI kit dark`
- **Untitled UI** (free tier) — dark component library, good for settings panels
- **Epic Games CommonUI** — exact UE5 CommonUI component reference

### Itch.io Free UI Packs
- search: `game UI kit free itch.io`
- Good packs: "Sci-Fi HUD Pack", "Dark RPG UI Kit", "Minimal HUD Elements"
- Export as PNG, import as UMG textures

### Icon Sets (CC0 / CC-BY)
```
Lucide Icons:     https://lucide.dev  (MIT, SVG)
Game-Icons.net:   https://game-icons.net  (CC BY 3.0)
Heroicons:        https://heroicons.com  (MIT, SVG)

Needed icons (search term → target filename):
  "eye-closed"   → T_Icon_Eye_Hidden
  "eye"          → T_Icon_Eye_Open
  "camera"       → T_Icon_Camera (clues tab)
  "map"          → T_Icon_Map
  "film"         → T_Icon_Film (memories)
  "list"         → T_Icon_List (traits)
  "heart"        → T_Icon_Heartbeat
  "volume-2"     → T_Icon_Volume
  "clock"        → T_Icon_Clock
  "check-circle" → T_Icon_CheckCircle
  "x-circle"     → T_Icon_XCircle
  "help-circle"  → T_Icon_HelpCircle (locked clue)
```

**SVG → UE5 import process:**
```
1. Open SVG in browser, screenshot at 256×256 or 512×512
   OR use Inkscape: File → Export PNG → 512×512
2. Import PNG into UE5 as Texture 2D
3. Set Compression: UserInterface2D (no mip maps, no compression artifacts)
4. Use as UImage brush in UMG
```

### UE5 Marketplace Free Assets
- **"Stylized UI Elements"** — search marketplace.unrealengine.com
- **"Simple UI Pack"** — clean dark theme buttons
- **CommonUI Plugin** (built-in UE5.4) — already added to Build.cs
  Provides: UCommonButton, UCommonTabListWidget (better than raw UButton for menus)

---

## UMG Widget Hierarchy — Complete

```
WBP_FindHerHUD_Root (canvas, always on viewport)
├── WBP_HUD          (Z=10, game visible only)
│   ├── StaminaPanel (Overlay, bottom-left)
│   │   └── StaminaBar (ProgressBar)
│   ├── IntuitionPanel (Overlay, top-right)
│   │   ├── IntuitionArcImage (Image — M_IntuitionArc material)
│   │   └── IntuitionKeyLabel ("Q", TextBlock)
│   └── DetectionMeter (WBP_DetectionMeter, bottom-right)
├── WBP_Subtitle     (Z=20, SelfHitTestInvisible)
│   └── SubtitleText (TextBlock, center-bottom)
├── WBP_Phone        (Z=30, hidden by default)
│   └── [phone hierarchy from PHONE_UI_DESIGN.md]
├── WBP_MainMenu     (Z=50)
├── WBP_PauseMenu    (Z=60)
├── WBP_Accusation   (Z=60)
├── WBP_Settings     (Z=70)
└── WBP_GameOver     (Z=80)
```

---

## Blueprint Implementation Checklist

```
[ ] L_MainMenu level created with LS_MenuCinematic and BP_FindHerHUD
[ ] WBP_MainMenu: buttons bound, hover animation, fade-in on construct
[ ] WBP_PauseMenu: blur background via RetainerBox + M_UIBlur
[ ] WBP_Settings: all controls created, LoadFromSettings() populates them
[ ] WBP_GameOver: survival time + clue count populated at Construct
[ ] WBP_Accusation: 5 trait rows created via OnAddTraitRow event
[ ] WBP_HUD: stamina bar hides when full, intuition arc drives CooldownPercent
[ ] WBP_Subtitle: fade-in/out animation driven by NativeTick opacity
[ ] WBP_Phone: tab bar active indicator (amber underline), new clue badge
[ ] Fonts imported: Inter.ttf, BebasNeue.ttf, CormorantGaramond-Light.ttf
[ ] All icons imported as 512×512 PNG, Compression=UserInterface2D
[ ] Sound: SFX_UI_MenuClick, SFX_UI_TabClick wired to button click handlers
[ ] BP_FindHerHUD: all widget class slots assigned
[ ] BP_FindHerPlayerController: HUD Class = BP_FindHerHUD
[ ] GameMode_MainMenu: HUD Class = BP_FindHerHUD (or separate BP_MenuHUD)
```
