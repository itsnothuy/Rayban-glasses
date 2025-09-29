# ADR 0004 – On-device processing & privacy by default
**Status:** Accepted  
**Context:** Users want privacy; wearable bandwidth is limited; latency must be predictable.  
**Decision:** All processing on-device. No frames leave device by default. Calibration stored locally. HUD on glasses when available; else TTS on phone.  
**Consequences:**  
- Pros: Privacy, offline reliability, lower latency.  
- Cons: Device perf variance; must offer ROI fallbacks and resolution caps.  
**Interfaces/Invariants:** No network calls in per-frame pipeline; clear user toggles for any future cloud features.  
**Test:** Static analysis / grep blocks net calls in vision codepaths.  
**References:** Internal privacy policy; platform guidance.
