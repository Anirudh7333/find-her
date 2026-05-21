# Platform Certification Checklist — Find Her

Submit for cert only after all S1/S2 bugs are resolved and internal QA is complete.

---

## Steam (Windows)

Steam does not have a formal certification process, but Valve reviews store pages and builds. Requirements:

### Steamworks Setup

- [ ] Create Steamworks partner account at partner.steamgames.com
- [ ] Create App ID for Find Her (note the AppID — needed in build config)
- [ ] Complete app info: name, short description, long description, genre tags
- [ ] Upload capsule art (header: 460×215, library: 600×900, main capsule: 616×353)
- [ ] Upload 20 screenshots (minimum 5 required for release)
- [ ] Upload trailer video (YouTube link or direct upload)
- [ ] Set age rating (likely 12+ / Teen for supernatural horror elements)
- [ ] Set system requirements (see STEAM_STORE_PAGE.md)
- [ ] Set release date (or "Coming Soon" during review)

### Steam Build Requirements

- [ ] Integrate Steamworks SDK (steamworks_sdk_158+)
  - Link `steam_api64.lib` in Build.cs
  - Add `steam_appid.txt` with your AppID to game root
- [ ] Implement `SteamAPI_Init()` at game startup (fail gracefully if Steam not running)
- [ ] Achievement API: wire to EndingManager → Steam achievements on endings
- [ ] Cloud Save: upload UFindHerSaveGame via ISteamRemoteStorage (optional but recommended)
- [ ] Steam Input: register controller glyphs for PS/Xbox prompts
- [ ] Verify game launches from Steam client (not just EXE)
- [ ] Verify VAC is NOT enabled (single-player game, no anti-cheat needed)

### PEGI / ESRB Rating

- [ ] Complete PEGI Online Rating Tool at pegi.info (EU)
- [ ] Complete ESRB Short Form at esrb.org (NA)
- [ ] Expected rating: PEGI 12 / ESRB T (Teen)
  - Violence (witch-catching, horror imagery)
  - No sexual content, no strong language

### Steam Review Process

- Submit build and store page for Valve review (typically 3–5 business days)
- Valve may request changes to store copy — monitor partner email
- Once approved, set visibility to "Public" on release day

---

## PS5 (PlayStation Certification — TRC)

PS5 requires passing all Technical Requirements Checklist (TRC) items. Full list available in PlayStation Partner portal. Key requirements for Find Her:

### Account and SDK

- [ ] Active PlayStation Partner account (devnet.playstation.net)
- [ ] PS5 development kit registered
- [ ] PS5 SDK 7.0+ installed (UE5.4 requires SDK 6.0+ minimum)
- [ ] UE5 PS5 platform plugin enabled in project

### Mandatory TRC Items (subset)

#### System
- [ ] TRC R4000 — Game starts within 60 seconds from cold boot
- [ ] TRC R4001 — Game returns to PS5 home screen when PS button held
- [ ] TRC R4011 — System overlay (notifications, friends) displays correctly during gameplay
- [ ] TRC R4014 — Game does not crash or hang for 30 minutes at idle (rest mode)
- [ ] TRC R4018 — DualSense haptic feedback responds (LandingShake, HidingComponent events)
- [ ] TRC R4019 — Adaptive triggers functional (implemented in BP_HidingComponent)

#### Save Data
- [ ] TRC R4080 — Save data writes within 5 seconds of request
- [ ] TRC R4081 — Save corruption handled gracefully (detect and offer reset)
- [ ] TRC R4082 — Save data size declared in manifest (< 100 MB for this game)

#### Online / Trophies
- [ ] TRC R4100 — Trophy set registered and syncs to PSN
- [ ] Register trophy set: 1 Platinum, 3 Gold (one per ending), 6 Silver (level clears), 5 Bronze (first clue per level)
- [ ] TRC R4111 — No trophy awarded at game start or before player input

#### Localization
- [ ] TRC R4130 — All system messages (save prompts, error dialogs) in console language
- [ ] Supported languages declared: EN, ES, JA, FR, DE, KO, PT-BR

#### Age Rating
- [ ] CERO rating obtained for Japan (submit game to CERO at cero.gr.jp, 4–8 weeks)
- [ ] Expected: CERO B (12+) for horror content
- [ ] Other regional ratings: USK 12 (Germany), ACB PG (Australia)

### Submission Process

1. Build gold master using `python Scripts/PackageGame.py --platform ps5 --config shipping`
2. Upload to PlayStation Submission System (Orbis Pub)
3. First submission: typically 2–4 week review
4. Address any TRC failures — usually 1–2 resubmissions
5. Cert approval → coordinate with Sony for launch date slot

---

## Xbox Series X (Xbox Certification — XR)

Xbox certification uses Xbox Requirements (XR). Full list in Partner Center.

### Account and SDK

- [ ] Active Microsoft Partner Center account
- [ ] Xbox Developer Program enrollment
- [ ] GDK 2023+ installed (UE5.4 requires GDK 2022+)
- [ ] Xbox Development Kit registered

### Mandatory XR Items (subset)

#### System
- [ ] XR-001 — Title must not crash or hang during normal use
- [ ] XR-004 — Game loads within 2 minutes on cold boot
- [ ] XR-012 — Xbox button menu accessible at all times (UE5 handles this)
- [ ] XR-013 — Suspension/resume works (game pauses when console suspends)
- [ ] XR-015 — VRR (Variable Refresh Rate) supported — `r.AllowVariableRefreshRate=1` set in XSX profile

#### Save Data
- [ ] XR-045 — Save game uses Xbox Storage (Connected Storage API via UE5 Xbox plugin)
- [ ] XR-046 — Save corruption handled (same as PS5 requirement)

#### Achievements
- [ ] XR-055 — Achievement set registered in Partner Center
- [ ] Register 20 achievements: mirror PS5 trophy set structure
- [ ] XR-057 — No achievement awarded before first meaningful player action

#### Age Rating
- [ ] Submit to IARC (International Age Rating Coalition) via Partner Center
- [ ] Expected: PEGI 12, USK 12, ESRB T, ACB PG

#### Localization
- [ ] All 7 languages active and correct in Xbox system language test

### Submission Process

1. Build using `python Scripts/PackageGame.py --platform xsx --config shipping`
2. Upload to Partner Center → Xbox certification
3. First review: 5–10 business days
4. Fix any XR failures and resubmit
5. Approval → set release date in Partner Center

---

## Day-One Patch Pipeline

Set up before cert submission so patching is ready on day 1.

### Windows (Steam)

- Steamworks depot diffing handles patch automatically
- Only changed .pak chunks are re-downloaded
- Version bump: update `[/Script/EngineSettings.GeneralProjectSettings] ProjectVersion=1.0.1`
- Test patch: set `SteamBeta` branch in Steamworks, upload 1.0.1 build, verify delta download

### PS5 Patches

- PS5 delta patches built by Orbis Tools, not UAT
- Increment `BUILD_VERSION` in PS5 param.sfo
- Submit patch build separately through Orbis Pub
- Patch cert is faster (1 week) if base cert already passed

### Xbox Patches

- Partner Center → Submissions → New submission (patch)
- Xbox Smart Delivery handles differential download
- Bump package version in MicrosoftGame.config

### Patch Readiness Checklist

- [ ] Version string updated in all platform configs
- [ ] Known S3/S4 bugs documented and fixed
- [ ] Patch tested on retail hardware (not dev kit)
- [ ] Save file compatibility verified (patch does not break 1.0.0 saves)
- [ ] Localization delta included (if strings changed)
