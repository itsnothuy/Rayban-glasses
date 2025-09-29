# Camera Screen — Plan

## Purpose
Real-time reticle-based color naming; optional CVD simulation overlay or daltonization; HUD/TTS output.

## UX summary
- Central reticle (small ring). 
- Tag shows: **<name>** and (optional) **ΔE to 2nd choice** or "uncertain".
- Toggle row: [Name] [Simulate] [Enhance].
- HUD (if available): small text near reticle. Otherwise on-screen tag and TTS.

## UI tree
- `Screen` 
  - `VisionCameraView` (frame processor enabled)
  - `OverlayLayer` (reticle + label)
  - `BottomBar` (toggles; capture for diagnostics)
  - (optional) HUD bridge

## State
- `mode`: 'name' | 'simulate' | 'enhance'
- `cvdProfile`: { type: 'protan'|'deutan'|'tritan'|'none', severity: 0–1 }
- `naming`: { currentName, deltaE, confidence }
- `hudAvailable`: boolean
- `ttsEnabled`: boolean

## Events
- On frame: run frame processor (ROI under reticle) → LAB → nearest color via ΔE2000 → update label.
- Toggle Simulate: apply Brettel/Machado sim full-frame preview (or limited ROI if perf-constrained).
- Toggle Enhance: apply daltonization to ROI (or full frame on capable devices).
- On long-press: snapshot into Diagnostics.

## Edge cases
- Low light/noise → debounce + "uncertain".
- HUD missing → fallback to TTS/on-screen label.

## Accessibility
- Large text option, TalkBack/VoiceOver friendly toggles, color-agnostic icons.

## Files to implement
- `packages/app/src/screens/CameraScreen.tsx`
- `packages/app/src/components/Overlay/Reticle.tsx`
- `packages/app/src/components/Overlay/LabelTag.tsx`
- `packages/app/src/vision/processor.ts` (JS wrapper that calls JSI)
- `packages/app/src/vision/hud.ts` (glasses bridge stub)

## Test checklist
- Reticle naming stable while holding on object.
- Simulate/Enhance toggles switch modes without stutter.
- TTS announces names when HUD unavailable.
- 95p latency ≤150 ms at 720p/30.
