# Mixamo Animation Download Checklist
## URL: https://www.mixamo.com  (free with Adobe account)

> **Download settings for ALL animations:**
> - Format: FBX for Unity  ← (works better for UE5 retargeting)
> - Skin: Without Skin  ← (skeleton only — faster import)
> - Frames per Second: 30
> - Keyframe Reduction: none

---

## LOCOMOTION PACK

| # | Mixamo Search Term | File Name to Save As | Notes |
|---|-------------------|----------------------|-------|
| 1 | `Idle`            | idle.fbx             | Standard idle, no fidget |
| 2 | `Walking`         | walk_fwd.fbx         | Natural walk |
| 3 | `Running`         | jog_fwd.fbx          | Standard run |
| 4 | `Fast Run`        | sprint.fbx           | Arms pump forward |
| 5 | `Walk Backwards`  | walk_back.fbx        | |
| 6 | `Run Backward`    | jog_back.fbx         | |
| 7 | `Strafe Right`    | jog_right.fbx        | |
| 8 | `Strafe Left`     | jog_left.fbx         | |

---

## ACTION PACK

| # | Mixamo Search Term              | File Name         | Slot Used     |
|---|--------------------------------|-------------------|---------------|
| 9  | `Sliding`                     | slide.fbx         | UpperBodySlot |
| 10 | `Vault`                       | vault.fbx         | FullBodySlot  |
| 11 | `Jump Over`                   | jump_over.fbx     | FullBodySlot  |
| 12 | `Climbing Up`                 | climb_up.fbx      | FullBodySlot  |
| 13 | `Looking Behind While Running`| look_behind.fbx   | UpperBodySlot |
| 14 | `Hard Landing`                | land_heavy.fbx    | DefaultSlot   |
| 15 | `Soft Landing`                | land_soft.fbx     | DefaultSlot   |
| 16 | `Stumble`                     | stumble.fbx       | FullBodySlot  |
| 17 | `Crouch Walk`                 | crouch_walk.fbx   | SM_Locomotion |
| 18 | `Crouching Idle`              | crouch_idle.fbx   | SM_Locomotion |
| 19 | `Jump`                        | jump_start.fbx    | SM_Actions    |
| 20 | `Falling Idle`                | fall_loop.fbx     | SM_Actions    |

---

## REFERENCE ANIMATIONS (optional, for blendspace quality)

| # | Mixamo Search Term | File Name         | Purpose |
|---|-------------------|-------------------|---------|
| 21 | `Walk Right`     | walk_right.fbx    | Better blendspace diagonal |
| 22 | `Walk Left`      | walk_left.fbx     | Better blendspace diagonal |
| 23 | `Sprint Diagonal`| sprint_right.fbx  | Sprint strafe |
| 24 | `Panting`        | pant_idle.fbx     | Stamina depleted idle |
| 25 | `Catching Breath`| recover_idle.fbx  | After sprint recovery |

---

## Import Steps in UE5

```
1. Copy all .fbx files to:
   Content/Characters/Player/Animations/Locomotion/  (walk, jog, sprint, idle)
   Content/Characters/Player/Animations/Actions/     (vault, slide, climb, land)

2. In Content Browser: right-click folder → Import to /Game/Characters/Player/Animations/
   - Select all .fbx files at once
   - In import dialog:
     ✅ Import Animations = ON
     ✅ Import Mesh = OFF (skeleton only)
     Skeleton: select MetaHuman skeleton (mh_mannequin)

3. Create IK Retargeter:
   - Content Browser → Animation → IK Retargeter
   - Source: RTG_Mixamo   (you create this from the Mixamo skeleton)
   - Target: RTG_MetaHuman (provided with MetaHuman plugin)

4. Batch retarget:
   - Open the IK Retargeter
   - Asset Browser → select all Mixamo animations
   - Export Selected → destination: same animation folders above
   - UE5 creates new copies named: (original)_retargeted
```

---

## IK Rig Setup — RTG_Mixamo (one-time)

```
1. Open any retargeted Mixamo .fbx in UE5 Skeleton editor
2. Content Browser → Animation → IK Rig → select Mixamo skeleton
3. Add Chains:
   - Spine: Hips → Spine → Spine1 → Spine2
   - Head:  Neck → Head
   - Left Arm:  LeftShoulder → LeftArm → LeftForeArm → LeftHand
   - Right Arm: RightShoulder → RightArm → RightForeArm → RightHand  
   - Left Leg:  LeftUpLeg → LeftLeg → LeftFoot → LeftToeBase
   - Right Leg: RightUpLeg → RightLeg → RightFoot → RightToeBase
4. Add IK Goals: LeftFoot, RightFoot (for foot IK)
5. Save as RTG_Mixamo
```
