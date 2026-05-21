# Stamina HUD Widget Specification
## File to create: WBP_StaminaBar

---

## Visual Design

```
┌─────────────────────────────────────────────────────┐
│  (bottom-center of screen, 40px from bottom edge)   │
│                                                     │
│           ████████████░░░░  68%                     │
│           [==stamina bar==]                         │
│                                                     │
│  Bar dimensions: 240px × 12px                       │
│  Corner radius:  6px (fully rounded ends)           │
│  Background:     #1A1A2E at 60% opacity             │
│  Fill color:     animated gradient (see below)      │
│  Visibility:     HIDDEN when stamina ≥ 70%          │
│                  VISIBLE (fade in 0.3s) below 70%   │
└─────────────────────────────────────────────────────┘
```

## Color States

| Stamina % | Fill Color | Pulse? |
|-----------|-----------|--------|
| 70 → 35%  | #F5A623 (amber) | No |
| 35 → 15%  | #E94560 (red)   | No |
| < 15%     | #E94560 (red)   | Yes — 1Hz pulse opacity 60%→100% |
| 0%        | #888888 (gray)  | Flash white on restore |

---

## Widget Blueprint Setup

### Create WBP_StaminaBar

1. Content Browser → UI/Stamina → New Widget Blueprint
2. Designer canvas:
   - Root: Canvas Panel
   - Add: Image (dark background, 252×20, rounded)
   - Add: Progress Bar (240×12, child of background)
   - Add: TextBlock (optional % display, 8pt, right-aligned)

3. Bind Progress Bar → Percent:
```
Function: GetStaminaPercent
  Get Player Pawn → Cast to BP_FindHerCharacter
  → GetStaminaComponent → GetStaminaPercent
  Return float
```

4. Bind Fill Color:
```
Function: GetBarColor
  StaminaPct = GetStaminaPercent
  if StaminaPct > 0.35 → return LinearColor #F5A623
  else → return LinearColor #E94560
```

5. Visibility binding:
```
Function: GetBarVisibility
  StaminaPct = GetStaminaPercent
  if StaminaPct >= 0.70 → return Collapsed
  else → return Visible
```

6. Pulse effect (Event Tick):
```
if StaminaPct < 0.15:
  PulseAlpha = Sin(Time * 6.28) * 0.2 + 0.8
  SetRenderOpacity(PulseAlpha)
else:
  SetRenderOpacity(1.0)
```

### Add to Player HUD

1. Create WBP_PlayerHUD (root HUD widget)
2. Add WBP_StaminaBar as a child (anchored: bottom-center)
3. In BP_FindHerCharacter → BeginPlay:
   ```
   Create Widget → WBP_PlayerHUD
   Add to Viewport
   ```

---

## Stamina Component → HUD Event Flow

```
StaminaComponent::OnStaminaChanged  →  WBP_StaminaBar (auto via bindings)
StaminaComponent::OnStaminaDepleted →  Play camera shake (light)
                                    →  Play audio cue (panting breath)
StaminaComponent::OnStaminaRestored →  Flash bar white briefly
StaminaComponent::OnSprintAvailabilityChanged → 
    if CanSprint==false: show small "EXHAUSTED" text label (0.5s then fade)
    if CanSprint==true:  hide label
```
