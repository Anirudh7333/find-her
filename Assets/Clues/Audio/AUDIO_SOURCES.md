# Clue Audio Sources

## Voice Memos — ElevenLabs (Free Tier)

Use ElevenLabs free tier to generate the voice memo for CLUE_02:

1. Go to: https://elevenlabs.io/ (free, no credit card)
2. Select voice: 'Bella' or 'Elli' (soft female voice)
3. Generate lines for CLUE_02 voice transcript:

```
Voice memo transcript for CLUE_02_VoiceMemo.mp3:
[light static, sounds like a phone recording]
"Hey... if you're hearing this... I'm still out there.
 Don't trust the others. Their voices carry something wrong,
 something extra that shouldn't be there. Mine doesn't.
 That's how you'll know. Just listen."
[static fades]
```

4. Download as MP3
5. Import into UE5 as Sound Wave asset
6. Assign to ClueDataAsset_02.VoiceMemoAudio

## SFX Sources

| ID | Freesound Search | Use | License |
|----|-----------------|-----|--------|
| ambience_phone_static | [phone static recording voice memo](https://freesound.org/search/?q=phone%20static%20recording%20voice%20memo) | Mix under voice memo audio in CLUE_02 | CC0 preferred |
| ambience_alley_night | [city alley night rain ambience](https://freesound.org/search/?q=city%20alley%20night%20rain%20ambience) | Play during Zone C clue discovery | CC0 preferred |
| sfx_paper_rustle | [paper rustle crinkle photograph](https://freesound.org/search/?q=paper%20rustle%20crinkle%20photograph) | PickupSound for CLUE_01, CLUE_05 (photo type) | CC0 preferred |
| sfx_glimmer_mystery | [glimmer sparkle mystery discovery](https://freesound.org/search/?q=glimmer%20sparkle%20mystery%20discovery) | PickupSound for CLUE_03 (jasmine object) | CC0 preferred |
| memory_whoosh | [whoosh transition memory dream](https://freesound.org/search/?q=whoosh%20transition%20memory%20dream) | MemoryFlashbackVolume fade-in audio | CC0 preferred |

## UE5 Import
Content Browser -> Import -> select MP3 -> import as Sound Wave
Assign to ClueDataAsset -> PickupSound or VoiceMemoAudio
