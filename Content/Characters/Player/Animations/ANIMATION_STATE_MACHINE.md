# Find Her — Player Animation Blueprint Design
## File: ABP_FindHerPlayer (Blueprint subclass of UFindHerAnimInstance)

---

## State Machine: SM_Locomotion

```
┌─────────────────────────────────────────────────────────────────────┐
│                        SM_LOCOMOTION                                │
│                                                                     │
│  ┌──────────┐    Speed > 10     ┌──────────────┐                   │
│  │  IDLE    │ ─────────────────▶│  LOCOMOTION  │                   │
│  │          │ ◀───────────────── │  (BlendSpace)│                   │
│  └──────────┘    Speed < 5      └──────┬───────┘                   │
│       │                               │                             │
│       │ IsJumping                     │ IsJumping                  │
│       ▼                               ▼                             │
│  ┌─────────────────────────────────────────┐                        │
│  │              IN_AIR                     │                        │
│  │  (fall loop with land trigger)          │                        │
│  └─────────────────────────────────────────┘                        │
│                                                                     │
│  ┌──────────┐                   ┌──────────────┐                   │
│  │  CROUCH  │◀── bIsCrouching ──│  LOCOMOTION  │                   │
│  │  IDLE    │                   │              │                   │
│  └──────────┘                   └──────────────┘                   │
└─────────────────────────────────────────────────────────────────────┘
```

## State Machine: SM_Actions (overlay / full-body override)

```
┌─────────────────────────────────────────────────────────────────────┐
│                       SM_ACTIONS                                    │
│                                                                     │
│  DEFAULT ──▶ SLIDING  (bIsSliding == true, plays slide montage)    │
│          ──▶ VAULTING (bIsVaulting == true, plays vault montage)   │
│          ──▶ CLIMBING (bIsClimbing == true, plays climb montage)   │
│                                                                     │
│  Each action state plays a single-shot montage, then auto-exits.   │
└─────────────────────────────────────────────────────────────────────┘
```

---

## Blend Space: BS_Locomotion

**Type**: 2D Blend Space
**X-axis**: Speed  (0 → 800)
**Y-axis**: Direction (-180 → 180)

| Speed | Direction | Animation |
|-------|-----------|-----------|
| 0     | 0         | Idle      |
| 200   | 0         | Walk_Fwd  |
| 450   | 0         | Jog_Fwd   |
| 800   | 0         | Sprint    |
| 450   | 45        | Jog_Right |
| 450   | -45       | Jog_Left  |
| 450   | 135       | Jog_Back  |
| 450   | -135      | Jog_Back  |

---

## AnimGraph Node Layout

```
OutputPose
    └── Layered Blend Per Bone (Upper/Lower body split at spine_01)
            ├── [Base] State Machine: SM_Locomotion
            └── [Overlay] Slot: FullBodySlot
                    └── State Machine: SM_Actions

    ┌── Aim Offset: AO_Player (AimPitch × AimYaw)
    │     drives: head, neck, spine lean while idle/walking
    └── Applied to: SM_Locomotion output before Layered Blend
```

---

## Animation Slots

| Slot Name       | Used By                                    |
|-----------------|--------------------------------------------|
| `FullBodySlot`  | Vault, Climb montages (full body override) |
| `UpperBodySlot` | Slide (lower body continues running)       |
| `DefaultSlot`   | Land impact, stumble reactions             |

---

## Required Montages

| Montage Name       | Source Animation (Mixamo)         | Slot         |
|--------------------|-----------------------------------|--------------|
| M_Slide            | "Sliding"                         | UpperBodySlot|
| M_Vault            | "Vault" / "Jump Over"             | FullBodySlot |
| M_ClimbUp          | "Climbing Up"                     | FullBodySlot |
| M_LandHeavy        | "Hard Landing"                    | DefaultSlot  |
| M_LandSoft         | "Soft Landing"                    | DefaultSlot  |
| M_LookBehind       | "Looking Behind While Running"    | UpperBodySlot|
| M_Stumble          | "Stumble"                         | FullBodySlot |

---

## Setup Steps in UE5 Editor

1. **Create ABP_FindHerPlayer**
   - Content Browser → Characters/Player/Blueprints
   - Right-click → Animation → Animation Blueprint
   - Parent class: `FindHerAnimInstance` (C++ class we wrote)
   - Skeleton: MetaHuman skeleton (mh_mannequin)

2. **Build SM_Locomotion**
   - AnimGraph → Add State Machine node → name `SM_Locomotion`
   - Add states: Idle, Locomotion, InAir, CrouchIdle
   - Locomotion state: drag in BS_Locomotion blend space
   - Wire transitions per the diagram above using AnimBP variables

3. **Build SM_Actions**
   - Add second State Machine → `SM_Actions`
   - Each action state plays its montage slot
   - Each transition: `bIsVaulting`, `bIsSliding`, `bIsClimbing`
   - Set exit condition: `IsSlotActive(FullBodySlot) == false`

4. **Wire Aim Offset**
   - Add AO_Player asset (create in step 5)
   - Input: AimPitch, AimYaw from AnimInstance
   - Connect between SM_Locomotion and the Layered Blend node

5. **Create Aim Offset AO_Player**
   - Right-click in Content Browser → Animation → Aim Offset
   - H-axis: AimYaw (-180 to 180), V-axis: AimPitch (-90 to 90)
   - Add poses: Center, Left, Right, Up, Down
   - Source from retargeted Mixamo "Aim" poses or use UE5 template AO

6. **Retarget Mixamo → MetaHuman**
   - Create IK Rig for Mixamo skeleton (RTG_Mixamo)
   - Create IK Rig for MetaHuman skeleton (RTG_MetaHuman)
   - Create IK Retargeter: RTG_Mixamo → RTG_MetaHuman
   - Batch retarget all animations from MIXAMO_DOWNLOADS folder

---

## IK Rig Bone Chain Mappings (Mixamo → MetaHuman)

| Mixamo Bone    | MetaHuman Bone          |
|----------------|-------------------------|
| mixamorig:Hips | pelvis                  |
| mixamorig:Spine| spine_01                |
| mixamorig:Spine1| spine_02               |
| mixamorig:Spine2| spine_03               |
| mixamorig:Neck | neck_01                 |
| mixamorig:Head | head                    |
| mixamorig:LeftUpLeg | thigh_l          |
| mixamorig:LeftLeg   | calf_l           |
| mixamorig:LeftFoot  | foot_l           |
| mixamorig:RightUpLeg | thigh_r         |
| mixamorig:RightLeg  | calf_r           |
| mixamorig:RightFoot | foot_r           |
| mixamorig:LeftArm   | upperarm_l      |
| mixamorig:LeftForeArm | lowerarm_l    |
| mixamorig:LeftHand   | hand_l         |
| mixamorig:RightArm   | upperarm_r     |
| mixamorig:RightForeArm | lowerarm_r   |
| mixamorig:RightHand  | hand_r         |
