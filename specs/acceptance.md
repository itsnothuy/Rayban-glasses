# Acceptance Criteria

## Latency
- ≤150 ms end-to-end on Pixel 7a / Galaxy A-series (95th percentile) at 720p, 30 fps.

## Accuracy
- Color naming ≥95% agreement on labeled patches dataset; ΔE thresholds: <1 invisible, 2–3 small difference.

## Stability
- Temporal smoothing prevents visible flicker on slow pans and object holds (~0.5–1.0 s windows).

## Privacy
- All processing on-device; no frames leave device by default; calibration stored locally.

## UX
- Ray-Ban Display: minimal HUD tag near reticle (name + ΔE). Camera-only glasses: TTS announces color.
- "Uncertain" state when ΔE between nearest colors is within tolerance.

## Calibration
- Ishihara mini-test to infer protan/deutan/tritan, severity; updates simulation/daltonization params.

## Code Quality
- C++ engine unit tests passing; RN E2E happy path; basic goldens for recolor masks.
