# Settings — Plan

## Purpose
Control global behavior, accessibility, privacy.

## Sections
- **Output**: Prefer HUD if available; else TTS; toggle both.
- **Performance**: Resolution cap (720p default), frame rate (30fps default).
- **Color naming**: palette size (11–16 colors), "uncertain" ε, show ΔE toggle.
- **Privacy**: processing on-device, no uploads; permission review.
- **Accessibility**: text size, haptic on lock, high-contrast UI.
- **About**: version, licenses.

## Files
- `packages/app/src/screens/SettingsScreen.tsx`
- `packages/app/src/config/appConfig.ts`
- `packages/app/src/state/settings.ts`

## Test checklist
- Toggling HUD/TTS changes Camera behavior live.
- Changing ε alters "uncertain" frequency as expected.
- Performance caps reduce CPU/Battery usage.
