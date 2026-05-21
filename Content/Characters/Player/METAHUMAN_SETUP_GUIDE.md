# MetaHuman Creator — "The Boy" Character Guide
## Login: quixel.com/metahuman  (Epic Games account required)

---

## Step 1 — Reference Images to Load

Open `References/03_Character_Player/` and pin these to a second monitor:
- B_01.jpg → B_05.jpg: hoodie silhouettes and posture reference
- B_06.jpg → B_08.jpg: runner stance and proportions
- B_09.jpg → B_11.jpg: face shape (young, approachable, not too angular)

Specifically guide these MetaHuman sliders by:

| Feature          | Reference file | Target look |
|------------------|---------------|-------------|
| Face shape       | B_01, B_09    | Oval-ish, not superhero-sharp |
| Eye shape        | B_03, B_10    | Slightly deep-set, alert |
| Nose             | B_02, B_11    | Neutral, slightly broad tip |
| Jaw              | B_01, B_04    | Soft jaw, 22-year-old, not defined |
| Skin tone        | B_03, B_07    | Medium tan — ethnically ambiguous |
| Hair             | B_05          | Short dark brown, slightly tousled |
| Stubble          | any           | 3-4 days, light, jawline only |

---

## Step 2 — MetaHuman Creator Settings

**Base preset to start from:** Nik (provided in MetaHuman Creator presets)
- Close to target: 22yo, medium skin, dark hair, athletic proportions

**Face adjustments (drag sliders):**

```
Age:             22 ← (preset is older, drag younger)
Ethnicity blend: Moderate mix of East Asian + Southern European
                 (avoids any single ethnicity reading)
Skin tone:       4th swatch from left in "Tan" row
Skin detail:     Subtle (no heavy pores — he's young)
```

**Hair:**
```
Style:   Short crop, slight texture (preset: "Buzz + Texture" or "Short Tousled")
Color:   Dark brown (#2C1810) — NOT pure black
Stubble: On, light density, color matches hair
```

**Eyes:**
```
Color:    Dark brown (#3B2314)
Shape:    Default → adjust corners -0.1 (slightly less almond)
```

**Body (after face — in the Body tab):**
```
Height:    180cm
Build:     Athletic → lean toward Lean-Athletic (not muscular)
```

---

## Step 3 — Export from MetaHuman Creator

1. Click **Export** (top right)
2. Set **Quality Level**: Cinematic
3. Download the `.mhb` bundle file
4. In UE5: **Quixel Bridge** window → My MetaHumans → click **Download**
   - Level of Detail: All LODs
   - This places the MetaHuman in `/Game/MetaHumans/[Name]/`

---

## Step 4 — Create BP_FindHerCharacter

1. Content Browser → Characters/Player/Blueprints
2. Create Blueprint → parent: `FindHerCharacter` (our C++ class)
3. In the Blueprint's Mesh component:
   - Set Skeletal Mesh → MetaHuman body mesh (m_tal_nrw or similar)
   - Set AnimClass → `ABP_FindHerPlayer` (once created)
4. Add a second Skeletal Mesh component for the **head**:
   - Attach to: body mesh, socket: `head`
   - Mesh: MetaHuman head mesh
   - AnimClass: MetaHuman's `ABP_[Name]_Head`
5. Set Input Mapping Context → `IMC_Default` (create in Input/ folder)

---

## Step 5 — Outfit / Clothing

Since MetaHuman does not include clothing, attach outfit pieces as separate
skeletal mesh components driven by the same body skeleton.

**Option A — Quixel Bridge (Recommended)**
1. In-engine: Window → Quixel Bridge
2. Search: "hoodie", "jeans", "sneakers"
3. Export to project → UE5 auto-creates material instances

**Option B — Sketchfab Import**
Run `Scripts/SearchClothingAssets.py` to find free downloadable clothing models.
Results saved to `References/_DOWNLOADS/AssetLinks.md`.
Import FBX → must re-skin to MetaHuman skeleton:
1. Open mesh in Blender → Armature → Transfer Weights from MetaHuman body
2. Export as FBX → re-import into UE5
3. Set skeleton: MetaHuman skeleton (mh_mannequin)

**Target Outfit:**
```
Top:     Gray hoodie, slightly oversized (#9EA0A3 base color)
Bottom:  Dark indigo jeans, slim fit (#1A2333)
Shoes:   White low-top sneakers (#F0F0F0 + #E8E8E8 subtle detail)
```

---

## Step 6 — Physics Asset

MetaHuman ships with its own physics asset. For clothing simulation:
1. On the hoodie skeletal mesh → Details → Physics Asset → `PA_FindHer_Hoodie`
2. Create PA_FindHer_Hoodie:
   - Physics Asset Tool → auto-create from skeleton
   - Adjust capsules for chest area
   - Enable cloth simulation on the lower hoodie section

---

## Step 7 — Verify in Test Level

1. Open `Content/Maps/TestLevel/L_PlayerTestLevel`
2. Place `BP_FindHerCharacter` in the level
3. Set GameMode Override → `BP_FindHerGameMode`
4. Play in Editor — verify:
   - [ ] Character moves with WASD
   - [ ] Sprint drains stamina (Shift)
   - [ ] Stamina bar appears below 70%
   - [ ] Crouch works (Ctrl)
   - [ ] Jump works (Space)
   - [ ] Camera follows with lag
