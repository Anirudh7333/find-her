# Find Her — Three Endings
## SEQ_Ending_Good | SEQ_Ending_Bittersweet | SEQ_Ending_Dark

**Triggered from:** Level 5 final accusation in Zone F.
**Selected by:** UEndingManager::CalculateEnding() → UCinematicManager plays matching sequence.

**Criteria recap:**
| Ending       | Accuracy  | Clues Found | Times Caught | Other              |
|--------------|-----------|-------------|--------------|---------------------|
| Good         | ≥ 80%     | ≥ 80%       | ≤ 2          | Commanding phase not expired |
| Bittersweet  | ≥ 50%     | Any         | ≤ 5          | Real girl found     |
| Dark         | < 50%     | Any         | ≥ 6 OR phase expired | —          |

---

# GOOD ENDING — "Found"

**Duration:** ~45 seconds
**Post-process grade:** Reunion
**Music:** MUS_Reunion_Emotional — full orchestration (add choir layer if available)

```
SHOT 01  |  0:00 – 0:05  |  5 seconds
Camera:    CLOSE. Zone F. Her face as she recognizes him.
           She's been right here. She's been waiting.
           She didn't hope anymore — and then there he was.
Action:    She says nothing for a moment. Just looks.
           Then: she smiles. A real smile. It reaches her eyes.
Audio:     Music begins. Very quiet.
```

```
SHOT 02  |  0:05 – 0:12  |  7 seconds
Camera:    The embrace (same as reunion cutscene — but longer hold).
           Camera holds on the two of them for 7 full seconds.
           No rush. The game has earned this stillness.
Action:    She pulls back slightly. She holds his face in both hands.
           She says: "You found me." 
           Lip-read only — no audio on the words. Just hers.
Audio:     Music swells. The choir note.
```

```
SHOT 03  |  0:12 – 0:22  |  10 seconds — THE ESCAPE
Camera:    WIDE. They run. Together. The fog parts for them — physically.
           As they run through Zone E, the circle of witches is gone.
           The Queen is gone. Just the fog, and it's moving aside.
           The fog was the city's grief. The city lets them go.
Action:    They reach the edge of the level. A stairwell down to street level.
           She goes first. He follows.
           Camera stays at street level, looking up — watches them descend.
Audio:     Music peaks. The city ambience returns — but it sounds warm now.
           The same neon hum from Level 1. The city remembers how to be itself.
```

```
SHOT 04  |  0:22 – 0:35  |  13 seconds — EPILOGUE
Camera:    EXTREME CLOSE-UP. Their hands, intertwined.
           The same shot as the OPENING CINEMATIC (Shot 01).
           The circle is complete.
Action:    They walk. Just like before. But now it's real. Now she's there.
Audio:     Music resolves to a single piano note — then silence.
           City sounds. Normal. Beautiful.
```

```
SHOT 05  |  0:35 – 0:45  |  10 seconds — TITLE CARD
           Fade to black.
           Text over black:
           "She was real."
           Hold. 5 seconds.
           Then: Credits.
```

**Good Ending Message (subtext):**
You paid attention. You listened. You didn't give up.
The world still contains what is real — you just have to find it.

---

# BITTERSWEET ENDING — "Almost"

**Duration:** ~40 seconds
**Post-process grade:** Begins Reunion → shifts toward Nostalgic (warm but faded)
**Music:** MUS_Reunion_Emotional — but the piano note bends flat halfway through

```
SHOT 01  |  0:00 – 0:05
Camera:    Zone F. Her face. She looks at him.
           There's relief — but something else.
           She doesn't look quite right. Not wrong like a witch.
           Just... diminished. She's been in the fog too long.
Action:    She reaches for him. Her hands are slightly unsteady.
Audio:     Music begins. Something is off in it — a single note mistuned.
```

```
SHOT 02  |  0:05 – 0:15
Camera:    The embrace. Shorter than Good Ending. She holds on too tight.
           The music note bends flat. Not much — just enough.
Action:    She whispers something into his shoulder.
           Cut to her face — she's crying. But her eyes are unfocused.
           Not at him. Through him. At something behind him.
           He doesn't notice. He holds tighter.
Audio:     Her cry is slightly wrong — the wrong intervals of breath.
           The player notices. Not an echo — something else. Something the fog did.
```

```
SHOT 03  |  0:15 – 0:28
Camera:    WIDE. They walk. She follows him.
           She's one step behind instead of beside him.
           The camera holds them in frame. He reaches back for her hand.
           She gives it — but she's looking behind them at where she was.
Action:    She looks back once. At Zone F. At where she stood all that time.
           He doesn't see her look back. He's already facing forward.
Audio:     City ambience returns. But muted. Not warm. Cautious.
```

```
SHOT 04  |  0:28 – 0:40
Camera:    EXTREME CLOSE-UP. Their hands.
           Like Good Ending — but her grip is lighter. Like she might let go.
           Fade to black.
           Text over black:
           "He found her.
            She is trying to remember how to be found."
           Hold. 6 seconds. Credits.
```

**Bittersweet Ending Message:**
You found her — but the fog took something.
You were close enough to matter. Not perfect enough to prevent all loss.
She's here. But the city changed her, just a little.
That's what happens when someone is lost too long.

**Mechanical reason for this ending:**
Too many wrong accusations (you doubted too much).
Or you missed too many clues (you didn't pay full attention).
She was rescued but she felt the uncertainty — the hesitation.
She sensed being mistaken for them. Even once is enough to leave a mark.

---

# DARK ENDING — "Too Late"

**Three variants within Dark Ending (same gameplay trigger, different story):**

### Dark Variant A — "Wrong Girl" (final accusation was wrong in Level 5)
```
Duration: ~20 seconds
Grade: Horror → immediate black

SHOT 01: He reaches her in Zone F. She turns.
         She smiles — the smile from the Wrong Girl cutscene (SEQ_WrongGirlReveal).
         The face begins to crack.
         But this time it's slower. More deliberate.
         She looks at him as it happens.
         She says: "You chose."
         (The only line in the Dark Ending. No echo. Totally clean.)
         Cut to black.

Text: "He found the wrong one.
       The real girl watches from the fog."

This is the cruellest Dark Ending.
The real girl was there. He was close. But the queen stepped into her place.
```

### Dark Variant B — "Commanding Phase Expired" (timer ran out)
```
Duration: ~25 seconds
Grade: Horror, full

SHOT 01: Zone E. The circle of witches.
         He can't find a gap. They've closed.
         He looks through them — in the fog beyond, a figure.
         Too far to reach.
         
SHOT 02: CLOSE on his face. He's looking at her — the real girl.
         She's looking at him. She's right there. But the circle is complete.
         
SHOT 03: She raises her hand. A small wave.
         The fog moves and swallows her.
         She's gone.
         
SHOT 04: He's alone in the circle of 8 women. They don't move.
         They just look at him.
         Cut to black.

Text: "He was close.
       Time runs out for everyone."
```

### Dark Variant C — "Too Many Mistakes" (accuracy < 50%, caught 6+ times)
```
Duration: ~15 seconds
Grade: Horror, snap

SHOT 01: Zone F. Empty.
         He's here. But she isn't.
         
SHOT 02: He turns — the 8 women are behind him.
         They've been following him this whole time.
         None of them is her.
         
SHOT 03: CLOSE on his face. He realizes.
         He was following the wrong ones.
         She was somewhere else entirely.
         The camera pulls back, slow.
         He gets smaller.
         
Text: "He was looking for her.
       He found everyone else."
```

**Dark Ending Message (across all variants):**
The game is about attention. About listening. About the will to find what is real.
The Dark Ending is not a punishment. It's a mirror.
What did you do wrong? You can answer that. You have evidence.
Go back. Find her properly.

---

## Ending Delivery System

**Blueprint flow (in Level 5 GameMode):**

```
AccusationWidget::OnAccusationResult(bCorrect)
  ↓
if bCorrect:
  UEndingManager::Get()->RecordAccusation(true)
  EGameEnding Ending = UEndingManager::Get()->CalculateEnding()
  switch Ending:
    Good         → UCinematicManager::PlayReunion(RealGirl) → OnCinematicEnded → PlayGoodEnding()
    Bittersweet  → same → PlayBittersweetEnding()  
    Dark         → determine DarkVariant → PlayDarkEnding(Variant)
else:
  UEndingManager::Get()->RecordAccusation(false)
  UCinematicManager::PlayWrongGirlReveal(AccusedCharacter)
  → OnCinematicEnded → Dark Variant A
```

**Ending selector function (add to EndingManager):**

```cpp
UENUM(BlueprintType)
enum class EDarkEndingVariant : uint8 { WrongGirl, TimedOut, TooManyMistakes };

EDarkEndingVariant GetDarkVariant() const
{
    if (bCommandingExpired) return EDarkEndingVariant::TimedOut;
    if (GetAccuracyRate() < 0.3f && TimesCaught >= 6) return EDarkEndingVariant::TooManyMistakes;
    return EDarkEndingVariant::WrongGirl;  // default dark: wrong accusation
}
```

---

## Credits Design (All Endings)

After the title card, credits roll over:
- Background: their hands, the same shot from Shot 01 of opening cinematic
- Music: final piano note sustains, then fades to city ambience
- Font: Cormorant Garamond, tracking +100, white on dark

Credits order:
1. "A game by [Your Name]"
2. "Made with Unreal Engine 5"
3. "Voice Acting: [ElevenLabs / Actors]"
4. "Music: [Source]"
5. "Assets: Megascans, Fab.com, Sketchfab Contributors"

Final card (all endings, last thing the player sees):
```
"If you're looking for someone,
don't stop looking."
```
