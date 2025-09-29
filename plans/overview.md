# Color Assist — Overview Plan

## Goal
On-device, low-latency color assistance for users with color-vision deficiency (CVD). Features: (1) real-time **color naming** at reticle, (2) **CVD simulation** (Brettel'97 default; Machado'09 with severity for anomalous), (3) optional **daltonization** with temporal smoothing, (4) HUD text on compatible smart glasses, audio TTS fallback.

## Primary user stories
- As a protan/deutan/tritan user, I want a **simple reticle** that tells me the color name reliably and stably.
- As a designer/developer/educator, I want to **simulate** how scenes look under common CVD types.
- As a user shopping/cooking/driving, I want **contrast-enhanced** overlays that reduce confusing hues without flicker.
- As any user, I want **privacy**: frames processed on-device only.

## Non-functional targets
- Latency: **≤ 150 ms** end-to-end (95th percentile) at 720p/30fps on midrange Android; similar class iPhone.
- Stability: temporal smoothing prevents visible flicker during slow pans or object holds (≈0.5–1.0 s window).
- Privacy: no frame upload by default; calibration stored locally.
- Accessibility: HUD label or concise TTS; large-text option and high-contrast UI.

## Architecture (high level)
**Pipeline (video path)**: Camera → (optional) color constancy → **RGB→XYZ→CIELAB** → nearest-name via **ΔE2000** → CVD **simulation** (Brettel/Machado) or **daltonization** (LMS-based) → HUD/Text/TTS.
- **Native core (C++)** in `packages/native-core`: 
  - Color conversions (sRGB↔XYZ↔LAB), ΔE2000, CVD sim (Brettel 1997; Machado 2009), daltonization (+ luminance preservation), temporal smoothing.
  - Optional SIMD/NEON for hot loops.
- **JSI Frame Processor** (VisionCamera) bridges frames directly to C++ for per-frame processing.
- **RN UI layer** draws reticle & overlays (Skia) and orchestrates Calibration/Settings/Diagnostics.

## Modules
- **Core color math**: sRGB↔XYZ (D65), XYZ↔LAB, ΔE2000, LAB palette lookup.
- **CVD simulation**: dichromacy (Brettel'97 matrices); anomalous trichromacy with severity (Machado'09; LMS space).
- **Daltonization**: transform to reduce confusions while preserving luminance; apply **temporal smoothing** (sliding window EMA) to avoid flicker.
- **Calibration**: short Ishihara/farnsworth-inspired routine → infer type (protan/deutan/tritan) + severity scalar → store locally to drive sim/daltonize params.
- **HUD/TTS**: If **Ray-Ban Display** (HUD) is present via Meta toolkit, render compact tag near reticle; otherwise TTS via device.

## Data flow (color naming)
1. Frame (YUV/RGB) → linear sRGB → XYZ → LAB. 
2. Compare LAB against canonical palette (≈11–16 colors) using ΔE2000.
3. If nearest ΔE difference from 1st to 2nd best < ε, show "uncertain".

## Files to implement later (authoritative)
- `packages/native-core/` (C++ engine: conversions, ΔE2000, CVD sim, daltonization, smoothing)
- `packages/app/src/vision/` (FrameProcessor bindings, buffer mgmt)
- `packages/app/src/screens/` (Camera, Calibration, Settings, SimulationEnhance, Diagnostics)
- `packages/app/src/components/Overlay/` (HUD tag, guides)
- Tests: `packages/native-core/tests/*` + basic RN E2E

## Performance plan
- Process 720p frames; avoid unnecessary copies; precompute palette in LAB.
- Batch ΔE calculations per ROI under reticle; not full-frame labeling.
- Use ring buffer for smoothing. Avoid JS allocation in per-frame path.
- Measure 95p latency (Diagnostics screen) and block merge if >150 ms.

## Risks & mitigations
- **Flicker** in naming/overlays → temporal smoothing + hysteresis thresholds.
- **Device variance** (color, camera formats) → calibrate constants conservatively; rely on XYZ/LAB transforms.
- **HUD availability** varies → graceful TTS fallback; simple on-phone overlay.
- **Battery drain** → allow 30fps cap & 720p default; background pause.

## Test strategy
- Unit: ΔE2000 known pairs; conversion round-trips; sim/daltonization golden images.
- Integration: camera→processor→overlay pipeline under load.
- UX: accessibility checks (font size, voice output), "uncertain" behavior.

## Out of scope (v1)
- Cloud inference or remote processing
- Full-screen daltonization over entire frame at 60fps on low-end devices
- Continuous recording/streaming
