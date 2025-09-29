# Calibration — Plan

## Purpose
Infer CVD type (protan/deutan/tritan/none) + rough severity (0–1) quickly.

## Flow
1) Intro → consent → instructions.
2) Mini Ishihara-style items (3–5 plates) and a quick line arrangement check (2–3 items).
3) Compute heuristic: pick type with maximum confusability; severity from error rate.
4) Save locally; preview sim & enhance with current camera frame; allow retest.

## UI tree
- `Screen`
  - `Carousel` of items (SVG/PNG plates & line tests)
  - `PreviewPane` (live camera sim)
  - `Save/Retest` buttons

## Data
- `cvdProfile`: { type, severity, calibratedAt }
- Store in secure local storage.

## Files to implement
- `packages/app/src/screens/CalibrationScreen.tsx`
- `packages/app/src/calibration/items.ts` (bundled data)
- `packages/app/src/state/cvdProfile.ts`

## Edge cases
- User skips items → set low-confidence severity.
- Poor lighting → advise retake.

## Test checklist
- Correct persistence and retrieval of profile.
- Preview matches selected type/severity.
- Calibration affects Camera/Simulation/Enhance modes.
