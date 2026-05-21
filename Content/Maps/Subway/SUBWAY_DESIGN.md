# Level 4 — Abandoned Subway (Underground)
## MAP_AbandonedSubway | 5 Witches | ADarknessManager + UAudioNavigationComponent

**Atmosphere:** Derelict station, 1970s brutalist architecture, bioluminescent moss.
**Time of day:** No time — underground, eternal near-dark.
**Difficulty shift:** Fewer witches (5) but harder to distinguish. Vision is the primary constraint.
**Core design principle:** You cannot see. You listen.

---

## Zone Layout (Station Plan, Linear)

```
[PLAYER SPAWN]                                         [REAL GIRL]
    │                                                      │
STATION A         TUNNEL 1          STATION B    TUNNEL 2  STATION C
[Entry Hall]──[250m dark tunnel]──[Main Hall]──[80m lit]──[Platform End]
    │                                  │
LOWER LEVEL                      ABANDONED
(flooded)                        CONTROL ROOM
Emergency                        [Clue 4: voice memo]
lights only
```

**Scale:** 
- Station A: 40m × 30m × 8m ceiling
- Tunnel 1: 250m × 8m × 5m (longest, darkest, 2 witches)
- Station B: 80m × 50m × 12m (grand abandoned hall — the centrepiece)
- Station B Lower: 30m × 20m (flooded basement, partial emergency lighting)
- Tunnel 2: 80m × 8m × 5m (has working emergency strip lights)
- Station C: 30m × 25m × 6m (smaller, warmer, real girl here)

---

## Zone Details

### Station A — Entry Hall (Player Spawn)
**Lighting:** 4 emergency lights (tag "EmergencyLight") — orange-red, flickering.
  Near lights: DarknessManager sets ExposureBias → EmergencyBias (-1.5)
  Between lights: ExposureBias → DarkBias (-4.5)
**Function:** Introduction to darkness and flashlight mechanics.

On spawn: flashlight auto-activates. Screen text: "The phone flashlight is your only light.
Hold [F] to use it. Battery drains over time."

First witch (W1) is in Station A, near the far wall.
At full darkness, she's invisible from 10m away.
At 5m, with flashlight: barely visible outline.
She speaks DIA_Witch_Search_01: "Where are you. I know you are near."
The voice echo is audible even without audio navigation UI.
Design intent: teach the player that sound is a cue before they know it's a mechanic.

**W1 (Station A, near ticket gates):**
- Tell: Voice echo (primary tell — the whole level's mechanic)
- Patrol: Around the ticket gate hall, 25m loop
- Speed: 200 (slower — she's hunting by sound too)

### Tunnel 1 — Dark Transit
**Lighting:** NONE. Absolute darkness unless flashlight is active.
**Length:** 250m. The longest dark space in the game.
**Design:** Psychological pressure zone. The walk takes ~45 seconds at normal pace.
**Content:**
- Bioluminescent moss (Niagara emitter: NS_BioMoss) on walls — ambient blue-green glow
  Effect: doesn't light the tunnel enough to see witches, but creates visual atmosphere
- Dripping water sounds (SFX_City_RainLoop variant — cave drips)
- Two witches (W2, W3) patrol the tunnel

**W2 (Tunnel 1, North half):**
- Tell: Voice echo — speaks DIA_Witch_Search_02 ("I can hear your heartbeat. Come out.")
- Footstep sound: SFX_Step_Concrete but with a subtle reverb delay (tunnel acoustics)
- Her footsteps echo. The player learns to track approaching footsteps.

**W3 (Tunnel 1, South half):**
- Tell: Voice echo
- She doesn't speak during search — she LISTENS. Longer silence between dialogue.
- When player's footstep volume > threshold: she turns toward the sound
  (implemented in WitchAIController: override sound perception from FNoise)
- Speed: 220

**Flashlight battery strategy zone:**
The 250m tunnel is designed so that:
- Full battery (100%) → lasts ~25 seconds of constant use
- A player who uses it constantly will have ~30% battery at tunnel exit
- A smart player uses it in bursts (on, check surroundings, off, move)
This creates the rhythm of darkness gameplay.

### Station B — Main Hall (Centrepiece)
**Lighting:** Collapsed section of roof → moonlight shaft (20m × 5m pool of light)
  This pool is the ONLY natural light in the level. By design.
  
**Function:** The game's most complex encounter space.
- Grand abandoned hall: collapsed ceiling, vegetation growing through cracks
- Piano on the platform (set piece — she and the boy used to come here)
- Train carriage: static prop, usable as hiding space (no crouch needed — enter doorway)
- Flooded lower level accessible via broken stairs (waist-high water, slows movement)

The moonlight pool:
- Creates a visible safe zone (Emergency Bias → 0.0 exposure here)
- But: standing in it makes the player visible to all witches in the hall
- Players must decide: visibility for safety, or darkness for concealment

**W4 (Station B Platform):**
- Tell: She walks through the moonlight pool without any of the expected visual effect
  (no lighting change on her — she doesn't interact with the light correctly)
- This is a deliberate visual tell for a perceptive player with flashlight off
- Speed: 230

**W5 (Station B Lower, flooded):**
- Tell: Steps through flooded water with no sound (FootstepComponent water splash = silent for her)
- Player generates loud splash in water — she moves toward sound after player enters flooded area
- This witch is optional to encounter — players who avoid the lower level never face her

### Abandoned Control Room (Clue Hub)
- Accessible off Station B main hall via locked door (key clue elsewhere)
- Safe room — no witches patrol here
- Contains: working monitor (shows security feed from tunnel), old voice memo recorder
- Voice memo recorder: plays a recording of the real girl's voice (Clue 4: Audio)
  The clean voice without echo — the anchor for the mechanic

### Tunnel 2 — Emergency Strip
**Lighting:** Working emergency strip lights (green). Dim but consistent.
  ExposureBias → EmergencyBias (-1.5) throughout this tunnel.
**Length:** 80m. Short, relatively safe.
**No witches** — this is the decompression before Station C.
**Clue 3:** A phone with a missed call notification on a bench.

### Station C — Platform End (Real Girl)
**Lighting:** A string of working lights from the old platform. Warm yellow.
  ExposureBias → NearLampBias (0.0) throughout this space.
  Effect: normal visibility. The darkness lifts completely.

**Real girl:** She's sitting on the edge of the old platform, legs dangling.
She hears the player coming before she sees them.
DIA_Girl_Prox_03: "It's me. I promise. Listen to my voice — there's no echo."
She says this unprompted. She knows this level's mechanic.
This line is the emotional core of Level 4.

---

## Audio Navigation Mechanic — Design Notes

**UAudioNavigationComponent on BP_FindHerCharacter:**
```
HearingRadius         = 1200.f  (subway acoustics amplify)
FullConfidenceListenTime = 4.0f
MarkCooldown          = 8.f
```

**UI for the mechanic:**
When a voice is detected (NotifyVoiceHeard called), show a small indicator:
- Icon: microphone / ear symbol (from Lucide: "ear" icon)
- Confidence bar (0→1, rises with listen time)
- When confidence > 0.6: "Mark as Real" (F) / "Mark as Witch" (G) prompts appear

**How NotifyVoiceHeard is called:**
In DialogueComponent::PlayLine(), after sound starts:
```cpp
// Find nearby AudioNavigationComponent
UAudioNavigationComponent* ANC = PlayerPawn->FindComponentByClass<UAudioNavigationComponent>();
if (ANC && GetOwner() && AWomanCharacter* Speaker = Cast<AWomanCharacter>(GetOwner()))
{
    const float Dist = FVector::Dist(Speaker->GetActorLocation(), PlayerPawn->GetActorLocation());
    if (Dist <= ANC->HearingRadius)
        ANC->NotifyVoiceHeard(Speaker);
}
```

**Correct identification reward:**
OnMarkResult(bCorrect=true) → ClueSubsystem records "Audio tell confirmed" clue for this woman
UEndingManager::RecordAccusation(true) is called
If bCorrect=false: UEndingManager::RecordAccusation(false)

**The echo in practice:**
Witches' DialogueComponent have the 48ms SoundCue echo built in (from VOICE_LINES.md).
When the player is near a witch and listens to her speak:
- In a tunnel with natural reverb, the echo is harder to distinguish
- But the DialogueComponent echo is artificial and consistent
- A careful player learns the difference between room reverb and the voice echo
This is the depth layer of the mechanic.

---

## 5 Level Clues

| # | Type   | Location                             | Reveals                   |
|---|--------|--------------------------------------|---------------------------|
| 1 | Object | Station A — her bracelet on a bench  | Known jewelry item        |
| 2 | Photo  | Tunnel 1 — taped to wall (old photo) | Her, here, years ago      |
| 3 | Audio  | Tunnel 2 — missed call on phone      | Voicemail (clean voice)   |
| 4 | Audio  | Control Room — voice memo recorder   | Her voice, clear, no echo |
| 5 | Memory | Station B — near piano               | Flashback_04 (the argument)|

---

## Sound Design Requirements

**Tunnel acoustics:**
Apply a dedicated `ReverbEffect` asset `REV_SubwayTunnel`:
```
Decay Time:   3.5s  (long — concrete tunnel)
Density:      0.85
Diffusion:    0.90
Gain HF:      0.50  (high frequencies absorbed by concrete)
Late Reverb Gain: 0.60
```

**Footstep audio:**
- Concrete (SurfaceType1): Normal footstep + heavy tunnel reverb (separate reverb send)
- Water (SurfaceType7): Loud splash — witches hear it (override in WitchAIController hearing)
- Platform (wood, SurfaceType4): Hollow thud — distinct from concrete

**Witch footsteps:**
Witches have tagged footstep overrides:
- No water splash (SFX_Step_Water plays for player but NOT for witch — deliberate asymmetry)
- Slightly more echoed reverb send (0.40 vs player's 0.25)

---

## Performance Notes

- No outdoor rendering — lowest GPU cost of any level
- Bioluminescent moss: Niagara with 2000 particle cap, spawn volume per section
- Moonlight shaft: single Rect Light (not volumetric) — cheap, effective
- Flooded basement water: BSP brush with translucent water material + ripple displacement
- Station B grand hall: use UE5 Lumen for indirect lighting bounce from moonlight shaft
  (single light source → Lumen handles the bounce naturally)
