# Simulation & Enhance — Plan

## Purpose
Visualize CVD (simulate) and optionally apply daltonization (enhance).

## Modes
- **Simulate**: Brettel 1997 dichromat simulation; anomalous via Machado 2009 with severity.
- **Enhance**: LMS-based daltonization to reduce common confusions while preserving luminance; temporal smoothing to avoid flicker; optional strength slider.

## UI
- Tabs: [Simulate] [Enhance]
- Controls:
  - Type: Protan/Deutan/Tritan (from Calibration; editable)
  - Severity: 0–1 slider (Machado scale)
  - Enhance Strength: 0–1
  - Toggle "Preserve luminance" (on by default)
  - Preview: live camera

## Files
- `packages/app/src/screens/SimulationEnhanceScreen.tsx`
- `packages/app/src/vision/simulate.ts`
- `packages/app/src/vision/daltonize.ts`

## Edge cases
- High severity may reduce gamut noticeably → warn user.
- Performance fallback to ROI preview if device is slow.

## Test checklist
- Simulate matches literature examples for primary primaries.
- Enhance improves separability in red/green or blue/yellow test charts without obvious flicker.
- Smoothing window tunable; default ~0.7 s EMA.
