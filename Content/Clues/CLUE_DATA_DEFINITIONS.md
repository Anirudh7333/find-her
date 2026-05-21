# Find Her — Clue Data Asset Definitions
## Create 5x UClueDataAsset instances in Content/Clues/Data/

---

## How to Create a Clue Data Asset

```
Content Browser → Right-click → Miscellaneous → Data Asset
Select class: ClueDataAsset
Name: DA_Clue_01_SilverPendant
```

---

## CLUE 01 — Silver Pendant Photo

**Asset name**: `DA_Clue_01_SilverPendant`

| Field | Value |
|-------|-------|
| ClueID | `CLUE_01_SilverPendant` |
| ClueType | Photo |
| ClueTitle | "A Face in the Window" |
| ClueDescription | "A polaroid slipped under your door. It's her — or someone like her. But there, at her collarbone: a small silver pendant shaped like a crescent moon." |
| JournalImage | T_Clue01_Portrait (512×512 warm-toned portrait) |
| PickupMesh | SM_Polaroid (flat 10×12cm quad mesh) |
| PickupSound | SFX_PaperRustle |
| PickupVFX | (none — photo clue is understated) |
| RevealedTrait | SilverPendant |
| TraitRevealText | "She wears a silver crescent pendant. Look for it near the collarbone — always there, even at night." |
| TraitIcon | T_Icon_Pendant (64×64) |
| TraitRevealEventName | (none) |

**In-world placement**: Zone B, Building 3 East — pinned to apartment door at street level, eye height. Small overlap sphere radius = 180cm.

---

## CLUE 02 — Voice Memo (Audio Log)

**Asset name**: `DA_Clue_02_VoiceMemo`

| Field | Value |
|-------|-------|
| ClueID | `CLUE_02_VoiceMemo` |
| ClueType | AudioLog |
| ClueTitle | "Abandoned Phone" |
| ClueDescription | "A cracked phone lying face-down in the alley. The screen lights up when you approach. A voice memo is playing on loop." |
| JournalImage | T_Clue02_Phone (cracked phone screen texture) |
| PickupMesh | SM_CrackedPhone (Sketchfab free model — see CLUE_PLACEMENT_GUIDE.md) |
| PickupSound | SFX_Glimmer_Mystery |
| RevealedTrait | VoiceNoEcho |
| TraitRevealText | "Her voice is clean. Singular. The others speak twice — one voice lagging behind the real one by 50 milliseconds. She doesn't." |
| TraitIcon | T_Icon_SoundWave (64×64) |
| VoiceMemoAudio | SFX_VoiceMemo_02 (generated via ElevenLabs — see DownloadClueAssets.py) |
| VoiceMemoTranscript | "Hey... if you're hearing this... I'm still out there. Don't trust the others. Their voices carry something wrong, something extra that shouldn't be there. Mine doesn't. That's how you'll know. Just listen." |

**In-world placement**: Zone C, alley junction 2 — face-down on wet concrete near dumpster. Ambient glow material applied to phone screen mesh (emissive pulse).

---

## CLUE 03 — Jasmine Object (Physical Prop)

**Asset name**: `DA_Clue_03_JasminePerfume`

| Field | Value |
|-------|-------|
| ClueID | `CLUE_03_JasminePerfume` |
| ClueType | Object |
| ClueTitle | "A Silver Hair Tie" |
| ClueDescription | "It's ordinary — a small silver hair tie, the kind that leaves no mark. But when you pick it up, something unexpected: the faint, unmistakable scent of jasmine. She was just here." |
| JournalImage | T_Clue03_HairTie (macro photo of hair tie on wet stone) |
| PickupMesh | SM_HairTie (Sketchfab: search 'hair tie elastic band free') |
| PickupSound | SFX_Glimmer_Soft |
| PickupVFX | NS_JasmineParticle (small golden petal burst, 0.5s) |
| RevealedTrait | JasminePerfume |
| TraitRevealText | "She wears jasmine perfume. In Intuition Mode, look for a soft golden shimmer near the real girl — her scent made visible by your focus." |
| TraitIcon | T_Icon_Flower (64×64) |
| TraitRevealEventName | `OnJasmineTraitUnlocked` |

**In-world placement**: Zone C, alley dead-end — on a stone ledge at knee height, catching a shaft of light from above. Add a Niagara idle system NS_ClueIdleShimmer to make it glow faintly.

---

## CLUE 04 — Memory Flashback

**Asset name**: `DA_Clue_04_MoleMemory`

| Field | Value |
|-------|-------|
| ClueID | `CLUE_04_MoleMemory` |
| ClueType | MemoryFlash |
| ClueTitle | "You Remember Her Face" |
| ClueDescription | "Standing here, under the same rain, you remember. The way she looked at you. A small detail you'd forgotten. Left cheek. Three millimeters. A mole." |
| JournalImage | T_Clue04_Memory (desaturated portrait, face close-up, sepia) |
| PickupMesh | (none — volume trigger, no mesh) |
| PickupSound | SFX_MemoryWhoosh |
| RevealedTrait | MoleLeftCheek |
| TraitRevealText | "A small mole on her left cheek — 3mm, slightly raised. Get within 2 meters and look at her face directly to see it." |
| TraitIcon | T_Icon_Cheek (64×64) |
| MemorySequence | LS_Memory_MoleFlashback (Level Sequence asset) |
| FlashbackFadeDuration | 1.5 |

**Level Sequence**: `Content/Cinematics/LS_Memory_MoleFlashback`
```
Duration: 4.0 seconds
Camera: First-person (CineCameraActor attached to player camera)
Shot 1 (0-1s):  Fade from white, blurry room interior
Shot 2 (1-2.5s): Close-up pan to a woman's face (MetaHuman RealGirl actor, static pose)
Shot 3 (2.5-3.5s): Extreme close-up — her left cheek, mole clearly visible
Shot 4 (3.5-4s): Blur out to white
```

**In-world placement**: Zone A, subway entrance — on the platform below the street, near the south pillar. Mark with `AMemoryFlashbackVolume`, extent = 300×300×200cm.

---

## CLUE 05 — Warmer Skin Photo

**Asset name**: `DA_Clue_05_SkinTone`

| Field | Value |
|-------|-------|
| ClueID | `CLUE_05_SkinTone` |
| ClueType | Photo |
| ClueTitle | "Two Photos, Different Light" |
| ClueDescription | "Two photos torn from a contact sheet. One woman looks warm — golden, almost luminous. The other is slightly grey, cooler. They're the same person. But which one is real?" |
| JournalImage | T_Clue05_SkinComparison (side-by-side 512×512 with warm/cool split) |
| PickupMesh | SM_PhotoStrip (horizontal strip mesh, 20×8cm) |
| PickupSound | SFX_PaperRustle |
| RevealedTrait | WarmerSkinTone |
| TraitRevealText | "Her skin is warmer — a golden undertone not present in the witches. In direct light, her face has more color. The witches look slightly grey by comparison." |
| TraitIcon | T_Icon_SkinSwatch (64×64 — warm vs cool gradient swatch) |

**In-world placement**: Zone D, night market entrance — tucked under a lantern string, catching the warm light. Leaning against the archway post.

---

## Clue Progression Summary

| # | Clue | Zone | Type | Trait Revealed | AI Effect |
|---|------|------|------|----------------|-----------|
| 1 | Silver Pendant | B | Photo | SilverPendant | RealGirl.NotifyPlayerHasClues(false) |
| 2 | Voice Memo | C | Audio | VoiceNoEcho | Intuition Mode shows Witch 4 in red |
| 3 | Jasmine Hair Tie | C | Object | JasminePerfume | Jasmine VFX in Intuition Mode |
| 4 | Memory Flashback | A | Memory | MoleLeftCheek | RealGirl.NotifyPlayerHasClues(true) [threshold=3] |
| 5 | Skin Comparison | D | Photo | WarmerSkinTone | All clues found → gold outline always in Intuition |

After clue 4: `RecognitionThreshold` (=3) is reached → `RealGirlAIController.NotifyPlayerHasClues(true)` → Real Girl can now trigger Recognize state.

After clue 5: All 5 clues → `OnAllCluesCollected` fires → optional bonus: Intuition Mode shows permanent soft gold aura (no Q needed).

---

## Creating the UE5 Data Assets — Step by Step

```
1. Content Browser → Content/Clues/Data/
2. Right-click → Miscellaneous → Data Asset → ClueDataAsset
3. Name: DA_Clue_01_SilverPendant (repeat for all 5)
4. Open each asset and fill fields from the table above
5. For Textures: import photos from Assets/Clues/Photos/ as Texture 2D
6. For Audio: import MP3 as Sound Wave, set compression = ADPCM
7. For PickupMesh: import FBX from Sketchfab downloads, collision = auto
8. For MemorySequence: see CLUE_PLACEMENT_GUIDE.md → Level Sequence setup
```
