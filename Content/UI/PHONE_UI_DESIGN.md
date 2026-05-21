# Find Her — Phone UI Design Specification
## Widget: WBP_Phone | Parent class: UPhoneWidget (C++)

---

## Design Language

Inspired by Mood Board F (Dark thriller UI). Key principles:
- **Dark glass** aesthetic — near-black background (#0D0B10), frosted panel effect
- **Warm amber** accents (#E8943A) — interactive elements, selected states
- **Muted cream** text (#EDE8E0) — primary readability on dark background
- **No harsh whites** — reduces visual noise against the neon city environment
- Phone frame color: deep charcoal (#1A1820) with subtle blue rim light
- Font: Bebas Neue (free Google Font) for labels / Inter Light for body text

---

## Phone Frame Dimensions

```
Widget resolution: 390 × 760 pixels (matches iPhone 13 Pro — familiar form factor)
Safe area (content): 354 × 680px (18px margins)
Phone aspect ratio: lock to 390:760 in canvas panel anchor

Phone chassis texture: T_PhoneFrame (PNG with pre-lit notch, corners, buttons)
Background material: M_PhoneScreen — DarkGlass material with fake frosted blur:
  - Base color: #0D0B10 at 95% opacity
  - Fresnel edge highlight: 0.08 intensity, blue-white
```

---

## Tab Bar

Position: 390px wide × 60px tall, anchored bottom of phone safe area

```
Layout: Horizontal Box, 4 equal children (97.5px each)

Tab icons (use free icon sets: Lucide Icons or Heroicons SVG):
  CLUES:    camera-icon SVG → T_Icon_Camera
  MAP:      map-icon SVG → T_Icon_Map
  MEMORIES: film-icon SVG → T_Icon_Film
  TRAITS:   list-icon SVG → T_Icon_List

Active tab: icon tint #E8943A, 3px amber underline border
Inactive tab: icon tint #5A5560, no underline

Tab button click sound: SFX_UI_TabClick (short click, -12db, pitch +0.1 random)
```

---

## Screen Layout

```
┌──────────────────────────────────────────┐ 760px
│                                          │
│  STATUS BAR (20px): battery, signal dots │
│                                          │
│  PAGE TITLE (40px): "CLUES" / "MAP" etc  │
│  Bebas Neue, 24pt, cream, left-aligned   │
│                                          │
│  ┌────────────────────────────────────┐  │
│  │                                    │  │
│  │   CONTENT AREA  (560px tall)       │  │
│  │   WidgetSwitcher → 4 tab contents  │  │
│  │                                    │  │
│  └────────────────────────────────────┘  │
│                                          │
│  [CAMERA] [MAP] [FILM] [LIST]  (60px)    │
│  ═══      ─────  ─────  ─────            │
└──────────────────────────────────────────┘
```

---

## Tab 0: Clues Tab (WBP_CluesTab)

```
Layout: Vertical Box inside Scroll Box

Header row:
  "EVIDENCE" (label, Bebas Neue 18pt)    [3 / 5 FOUND] (amber badge, right-aligned)

Clue entries: WBP_ClueEntry (see ClueEntryWidget.h)
  Height per entry: 100px
  Margin between: 8px
  Background: #1E1B26 rounded 8px

Each WBP_ClueEntry layout:
  ┌──────────────────────────────────────┐ 100px
  │[IMG]│ [TITLE]           [TYPE BADGE] │
  │128px│ Inter Medium 13pt              │
  │     │ [DESCRIPTION excerpt 2 lines]  │
  │     │ Inter Light 11pt, #9A96A0      │
  │     │ [TRAIT badge if revealed]      │
  └──────────────────────────────────────┘

  IMG: 80×80px, center-cropped, rounded 4px
  TYPE BADGE: color-coded pill (see ClueEntryWidget.h TypeToColor())
    Photo = #3080FF, Audio = #40D970, Object = #FFB820, Memory = #CC44FF
  NEW dot: 6px amber circle, top-right of IMG, visible for 10min after collect

Locked entry (not yet found):
  All same layout but:
  - IMG replaced with question mark icon
  - Title: "???" in grey
  - Description: "Find this evidence to unlock"
  - TYPE BADGE: grey #3A3840
```

---

## Tab 1: Map Tab (WBP_MapTab)

```
Map area: 354 × 450px, centered in content area

Map base: T_DowntownMap (overhead texture, generated from editor or hand-drawn)
  - Art style: noir city map, dark streets, amber zone labels
  - Export: 1024×1024 PNG from UE5 overhead view or draw in Figma

Player position dot:
  - 12px circle, amber #E8943A, pulsing scale animation (1.0 → 1.3, 1.0s loop)
  - Position calculated from WorldToMapUV() in FindHerClueTypes.h
  - Update every 0.5s in WBP_MapTab NativeTick

Clue markers:
  Collected: camera icon (12px), full amber
  Uncollected: camera icon (12px), dim grey (optional reveal — designer choice)
  Current zone highlight: semi-transparent amber overlay on active zone

Legend (below map):
  [amber dot] YOU  [camera] CLUE  [eye] LAST SEEN
```

**Populating the map from Blueprint:**
```blueprint
NativeTick (every 0.5s):
  Player = GetPlayerCharacter(0)
  UV = MapConfig::WorldToMapUV(Player.Location)
  PlayerDot.SetPosition(UV * MapSize)

  For each DA_Clue:
    If ClueSubsystem.HasClue(ClueID):
      Show ClueDot at clueLoc UV, full alpha
```

---

## Tab 2: Memories Tab (WBP_MemoriesTab)

```
Layout: Vertical Box in Scroll Box

Unlocked memory entry:
  ┌──────────────────────────────────────┐ 80px
  │ [MEMORY ICON — purple]               │
  │ "You Remember Her Face"              │
  │ "Triggered at Subway Entrance"       │
  │ [REPLAY button if sequence exists]   │
  └──────────────────────────────────────┘

Locked entry:
  Semi-transparent, greyed out, "?" icon
  "Something waits for you in [zone hint]"

Replay behavior:
  Button click → play LS_Memory_* sequence from camera only (no movement freeze)
```

---

## Tab 3: Traits Tab (WBP_TraitsTab / WBP_TraitBoard)

```
Layout: Vertical Box, 5 trait rows

Each row (WBP_TraitRow): 80px tall
  Unlocked:
  ┌──────────────────────────────────────┐
  │ [ICON 40px] [TITLE]        [FOUND ✓]│
  │             [Trait description text] │
  │             Inter Light 11pt, cream  │
  └──────────────────────────────────────┘
  
  Locked:
  ┌──────────────────────────────────────┐
  │ [? ICON]    [???]          [LOCKED]  │
  │             [cryptic hint text]      │
  │             grey #5A5560            │
  └──────────────────────────────────────┘

Separating line between rows: 1px, #2A2830

Progress bar at bottom:
  "IDENTIFIED: 2 / 5"
  Amber fill bar, height 4px, width = progress / 5 * 354px
```

---

## Notifications

### New Clue Badge
When a clue is collected and phone is closed:
```
HUD overlay: Small amber card slides in from top-right
  Content: [PHOTO icon] "New Clue Found: A Face in the Window"
  Animation: slide in 0.3s → hold 3s → fade out 0.5s
  Blueprint: WBP_PlayerHUD → PlayAnimation "Anim_NewClueBadge"
```

### Intuition Mode Cooldown Arc
```
Position: top-right of HUD (NOT on phone — always visible)
Shape: Arc image, 48×48px
  Full arc = ready (amber)
  Partial arc = on cooldown (dim grey)
  Tracks IntuitionModeComponent.GetCooldownPercent()
  Label below arc: "Q" key hint
```

---

## Phone Open/Close Animation

```
Open (PlayAnimation "Anim_PhoneOpen"):
  Duration: 0.25s
  Position: start Y=+200px (below screen), end Y=0
  Opacity: 0 → 1
  Scale: 0.95 → 1.0
  Ease: EaseOutCubic

Close (PlayAnimation "Anim_PhoneClose"):
  Duration: 0.2s  
  Position: Y=0 → Y+150
  Opacity: 1 → 0
  Ease: EaseInQuad
```

---

## UMG Widget Hierarchy (create in Blueprint editor)

```
WBP_Phone (parent: UPhoneWidget)
└── Canvas Panel
    ├── Image "PhoneChassisFrame"      — T_PhoneFrame texture
    └── Canvas Panel "PhoneContent"   — 354x680, safe area
        ├── TextBlock "StatusBar"      — "10:00 PM  ●●●"
        ├── TextBlock "PageTitle"      — changes per tab
        ├── WidgetSwitcher "ContentSwitcher"  ← bind to C++ property
        │   ├── [0] WBP_CluesTab
        │   ├── [1] WBP_MapTab
        │   ├── [2] WBP_MemoriesTab
        │   └── [3] WBP_TraitsTab
        ├── HorizontalBox "TabBar"
        │   ├── Button "BtnClues"      ← bind to C++ property
        │   ├── Button "BtnMap"        ← bind
        │   ├── Button "BtnMemories"   ← bind
        │   └── Button "BtnTraits"     ← bind
        └── Image "NewClueNotificationBadge"  ← bind, hidden by default
```

---

## Figma Reference

Search: **"game phone UI kit Figma free"**

Recommended free Figma kits:
1. **"Phone Game UI"** by UI8 — dark theme, game-ready components
2. **"Mobile Game HUD"** on Figma Community — scifi/dark style
3. Epic Games **CommonUI Figma** export (from UE5 CommonUI plugin source)

Or design from scratch in Figma using this spec:
- Frame: 390×760, fill #0D0B10
- Fonts: Bebas Neue (Google Fonts) + Inter (Google Fonts)
- Color palette: export from Art Bible PDF (ColorPalette sheet, column FindHer Dark UI)
- Export each tab as PNG → import into UE5 as reference texture while building UMG
