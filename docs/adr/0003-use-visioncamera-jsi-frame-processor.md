# ADR 0003 – Use VisionCamera JSI Frame Processor + C++ core
**Status:** Accepted  
**Context:** Per-frame work must hit ≤150 ms end-to-end at 720p/30fps. JS thread work is too slow; we need native, zero-copy pathways.  
**Decision:** Use **VisionCamera frame processor plugins** via **JSI/C++** to run LAB/ΔE, simulation, and daltonization entirely in native code, exposing minimal data back to JS.  
**Consequences:**  
- Pros: Real-time performance; control over memory; cross-platform C++.  
- Cons: More build tooling (CMake/Gradle/Xcode); JNI/JSI bindings to maintain.  
**Interfaces/Invariants:** `processROI(yuvBuffer, roiRect) -> {name, deltaE, confidence}`.  
**Test:** Micro-benchmarks; diagnostics screen shows 95p latency.  
**References:** VisionCamera frame processors & plugin API.
