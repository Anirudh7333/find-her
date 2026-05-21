# Find Her

> *A young man wanders a photorealistic city in search of a real girl — but he is hunted by beautiful women who are not what they seem.*

<p align="center">
  <img src="References/04_Concept_Art_NeoNoir/D_01.jpg" width="100%" alt="Find Her — Concept Art"/>
</p>

---

## The Story

You play as a young man searching for a real girl lost somewhere in a dark, rain-soaked city. Around every corner, a woman could be her — or a **witch in disguise**. They look human. They move through the crowd. They smile at you.

But they are hunting you.

Gather clues, study behaviour, trust your intuition — and when you are certain, **make the accusation**. One wrong accusation and the witches close in. Get caught and the game is over.

The city breathes around you: crowds shift, rain falls, neon bleeds across wet concrete. The real girl is out there. Find her before they find you.

---

## Screenshots

<table>
  <tr>
    <td align="center"><b>The City</b></td>
    <td align="center"><b>Neo-Noir Atmosphere</b></td>
  </tr>
  <tr>
    <td><img src="References/01_City_Environment/A_01.jpg" width="400" alt="City Environment"/></td>
    <td><img src="References/04_Concept_Art_NeoNoir/D_03.jpg" width="400" alt="Neo-Noir Atmosphere"/></td>
  </tr>
  <tr>
    <td align="center"><b>Your Character</b></td>
    <td align="center"><b>The Real Girl</b></td>
  </tr>
  <tr>
    <td><img src="References/03_Character_Player/B_01.jpg" width="400" alt="Player Character"/></td>
    <td><img src="References/02_Character_Women/C_01.jpg" width="400" alt="The Real Girl"/></td>
  </tr>
  <tr>
    <td align="center"><b>Lighting &amp; Mood</b></td>
    <td align="center"><b>Concept Art</b></td>
  </tr>
  <tr>
    <td><img src="References/05_Lighting_Mood/E_01.jpg" width="400" alt="Lighting Mood"/></td>
    <td><img src="References/04_Concept_Art_NeoNoir/D_07.jpg" width="400" alt="Concept Art"/></td>
  </tr>
</table>

---

## Features

### Gameplay
- **Crowd infiltration** — blend into NPC crowds to lose pursuing witches
- **Clue system** — collect physical clues and observe character behaviour to build a case
- **Accusation mechanic** — point at a woman and accuse; right answer progresses the game, wrong answer escalates the hunt
- **Intuition mode** — brief pulse that highlights supernatural tells in the crowd
- **Stamina system** — manage sprint/jog/walk energy; exhaustion slows you

### Movement
- Full parkour: **vaulting**, **mantling**, **wall-running**, **climbing**
- **Slide** to slip under obstacles at sprint speed
- **Cover system** — press against walls and peek around corners
- **Hiding** — enter dumpsters, alcoves, and shadow zones

### AI
- **Witch AI** with coordinated flanking via Environment Query System (EQS)
- **Detection meter** — witches build suspicion over time; break line of sight to drain it
- **Witch Queen** — elite pursuer with unique climbing and coordination behaviour
- **Witch tells** — supernatural glitches visible in peripheral vision: eye flicker, shadow glitch, silent footsteps, hair smoke, voice echo, finger elongation, reflection glitch

### Atmosphere
- **Day/night cycle** with dynamic weather (rain, fog, puddle decals)
- **Adaptive music** — tension score reacts to detection level in real time
- **Flashback system** — memory volumes trigger cinematic clue reveals
- **Volumetric fog and Lumen GI** for photorealistic lighting

### UI
- Full HUD with detection meter, stamina bar, clue count
- **Phone interface** — browse collected clues and trait board
- **Subtitles** for all voiced dialogue
- **Settings** — master/music/SFX/dialogue volume, difficulty, colour-blind modes (Deuteranopia, Protanopia, Tritanopia)
- Main menu, pause menu, game-over screen, accusation screen

---

## System Requirements

| | Minimum | Recommended |
|---|---|---|
| **OS** | Windows 10 64-bit | Windows 11 64-bit |
| **CPU** | Intel Core i7-8700 / AMD Ryzen 5 3600 | Intel Core i9-12900K / AMD Ryzen 9 5900X |
| **RAM** | 16 GB | 32 GB |
| **GPU** | NVIDIA GTX 1080 / AMD RX 5700 (DX12, SM6) | NVIDIA RTX 3080 / AMD RX 6800 XT |
| **VRAM** | 8 GB | 12 GB |
| **Storage** | 20 GB SSD | 40 GB NVMe SSD |
| **DirectX** | DX12 (Feature Level 12.0) | DX12 (Feature Level 12.1+) |

> **Note:** Hardware Ray Tracing is disabled by default; the game uses **Software Lumen** (SDF-based GI) which runs on any DX12 GPU. For Ray Tracing, enable `r.RayTracing=1` in `Config/DefaultEngine.ini` and ensure your GPU has DXR support.

---

## How to Build & Run

### Prerequisites

1. **Unreal Engine 5.7** — download from the [Epic Games Launcher](https://www.unrealengine.com/en-US/download)
2. **Visual Studio 2022** with workloads:
   - Desktop development with C++
   - Game development with C++
3. **Windows SDK 10.0.18362** or newer

### Build Steps

```bash
# 1. Clone the repository
git clone https://github.com/YOUR_USERNAME/find-her.git
cd find-her

# 2. Right-click FindHer.uproject → "Generate Visual Studio project files"
#    OR run from PowerShell:
& "C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" `
    -projectfiles -project="$PWD\FindHer.uproject" -game -rocket -progress

# 3. Open FindHer.sln in Visual Studio 2022
#    Configuration: Development Editor | Win64
#    Build → Build Solution  (Ctrl+Shift+B)

# 4. Launch the Unreal Editor
& "C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe" "$PWD\FindHer.uproject"
```

### First-Time Level Setup

Before pressing Play for the first time, run the level setup script from the Unreal Editor Python console:

```
Tools → Execute Python Script → select fix_level_lighting.py
```

This script sets all lights to Movable, adds sky atmosphere, and configures the game mode. Only needs to be run once — it saves the level automatically.

### Press Play

Once the editor is open and the level is saved, press **Alt+P** to start the game in the viewport.

---

## Controls

| Action | Key |
|---|---|
| Move | `W` `A` `S` `D` |
| Look | Mouse |
| Sprint | Hold `Shift` |
| Crouch | `C` |
| Slide | `C` while sprinting |
| Jump / Vault | `Space` |
| Interact / Collect Clue | `E` |
| Hide | `H` |
| View Clues (Phone) | `Tab` |
| Accuse | `F` |
| Pause | `Esc` |

---

## Project Structure

```
FindHer/
├── Config/                      # Engine and game configuration
│   ├── DefaultEngine.ini        # Lumen, VSM, rendering settings
│   └── DefaultGame.ini          # Game mode, maps
├── Content/                     # UE assets (blueprints, materials, maps)
│   └── Maps/TestLevel           # Main playable level
├── References/                  # Concept art and character reference images
│   ├── 01_City_Environment/     # City and street reference
│   ├── 02_Character_Women/      # Women character references
│   ├── 03_Character_Player/     # Player character references
│   ├── 04_Concept_Art_NeoNoir/  # Mood and concept art
│   └── 05_Lighting_Mood/        # Lighting references
├── Source/FindHer/
│   ├── AI/                      # Witch AI controllers, BT tasks, EQS
│   ├── Audio/                   # Audio manager, adaptive music, dialogue
│   ├── Camera/                  # Custom camera manager
│   ├── Cinematics/              # Flashback system, cinematic post-process
│   ├── Clues/                   # Clue types, collectibles, subsystem
│   ├── Crowd/                   # NPC spline walkers, crowd manager
│   ├── Environment/             # Day/night cycle, weather, puddle decals
│   ├── Game/                    # Ending manager
│   ├── Intuition/               # Intuition mode component
│   ├── Mechanics/               # Crowd blend, darkness, fog, wetness
│   ├── Movement/                # Parkour, wall-run, mantle, cover, hiding
│   ├── Performance/             # LOD manager, rendering scalability
│   ├── Settings/                # Save game settings (volume, difficulty, a11y)
│   ├── UI/                      # All HUD and menu widgets
│   └── Women/                   # Woman/RealGirl characters + witch tells
├── fix_level_lighting.py        # One-time editor setup script
└── FindHer.uproject
```

---

## Plugins Used

| Plugin | Purpose |
|---|---|
| MetaHuman + RigLogic | Photorealistic character faces |
| Niagara + NiagaraFluids | Rain, smoke, fog particle effects |
| EnhancedInput | Input mapping and context handling |
| MotionWarping + AnimationWarping | Vault / mantle root motion correction |
| GameplayAbilities | Stamina and ability framework |
| StateTree | NPC behaviour state machines |
| CommonUI | Menu and HUD widget framework |
| Metasound | Procedural adaptive music |
| Quixel Bridge | Megascans city environment assets |

---

## Art Direction

<p align="center">
  <img src="References/04_Concept_Art_NeoNoir/D_05.jpg" width="49%" alt="Concept Art"/>
  <img src="References/04_Concept_Art_NeoNoir/D_09.jpg" width="49%" alt="Concept Art"/>
</p>
<p align="center">
  <img src="References/01_City_Environment/A_05.jpg" width="49%" alt="City"/>
  <img src="References/05_Lighting_Mood/E_03.jpg" width="49%" alt="Lighting"/>
</p>

The visual language draws from **neo-noir cinema**: wet streets reflecting neon, deep shadows with hard rim lighting, colour palettes built around amber, cyan, and near-black. The city feels alive and hostile at the same time.

---

## License

This project is for portfolio and educational purposes. All reference images are used for internal art direction only and are not redistributed.

---

<p align="center">
  <i>Built with Unreal Engine 5.7 &nbsp;·&nbsp; C++ &nbsp;·&nbsp; Lumen &nbsp;·&nbsp; MetaHuman</i>
</p>
