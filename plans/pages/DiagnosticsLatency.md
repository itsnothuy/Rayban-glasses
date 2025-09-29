# Diagnostics & Latency — Plan

## Purpose
Give developers and power users visibility into pipeline performance and correctness.

## Widgets
- FPS/latency (mean, 95th pct)
- ΔE sample table for current ROI
- Toggle recording short clips for golden tests
- Device info (SoC, API level), resolution, frame rate

## Actions
- Snapshot: save raw frame + processed tag + timing to local dev folder
- Run microbenchmarks in native core (ΔE loop; sim; daltonize)

## Files
- `packages/app/src/screens/DiagnosticsScreen.tsx`
- `packages/native-core/tests/bench.cpp` (invoked via button)
- `packages/app/src/diagnostics/metrics.ts`

## Test checklist
- Latency metric matches debug logs within a small tolerance.
- Benchmarks run without blocking UI thread.
- Exported artifact includes timing JSON & frame.
