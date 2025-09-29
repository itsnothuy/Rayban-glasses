# Color Assist – CLAUDE.md (authoritative working rules)

## Mission (non-negotiable)
- Build a privacy-preserving, on-device **color-vision assistance** app.
- Must meet: ≤150 ms end-to-end latency (95th pct) at 720p/30, robust color naming using **CIELAB + ΔE2000**, and optional **daltonization** with temporal smoothing. HUD on Ray-Ban Display; audio fallback on camera-only glasses.

## Workstyle
- ALWAYS: Explore codebase, then PLAN, then CODE, then open a PR. Use "think harder" during planning. Avoid writing code before plan exists.
- Keep changes minimal and testable. If plan seems off, update `plans/overview.md` first, then implement.
- Use **C++** in `packages/native-core` for LAB/ΔE2000 + simulation + daltonization; expose via JSI frame processor to React Native.

## Tech stack
- App: React Native 0.73+ with **VisionCamera** frame processors; overlays via React Native Skia.
- Native engine: C++ (SIMD/NEON where possible), compiled via CMake for iOS/Android.
- Glasses: Meta Wearables Device Access Toolkit (camera/HUD); audio via phone TTS when HUD not available.

## Algorithms (minimum)
- Color difference: **ΔE2000** in CIELAB for naming/thresholds.
- Simulation: **Brettel 1997** (dichromats); **Machado 2009** (anomalous trichromacy, severity) using LMS space.
- Daltonization: contrast-/luminance-preserving method; reduce flicker with sliding-window EMA smoothing.
- Calibration: short Ishihara-style plates + line arrangement to infer protan/deutan/tritan + severity; store locally.

## File conventions
- Plans in `plans/` are authoritative. Never implement features not recorded there.
- All user-facing text strings go through a single module for future i18n.

## Quality gates
- Unit tests for ΔE, conversions, simulation; latency perf test; simple goldens for "input frame → recolor mask".
- Block merges if 95th percentile latency >150 ms on mid-range Android.

## Git
- Conventional commits. One PR per feature.
