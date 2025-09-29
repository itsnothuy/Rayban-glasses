# ADR 0001 – Use CIELAB + ΔE2000 for color naming
**Status:** Accepted  
**Context:** Color naming must reflect human perception; RGB distances are not perceptual. We need a robust, well-validated difference metric.  
**Decision:** Use CIELAB (D65) for color coordinates and **CIEDE2000 (ΔE₀₀)** for nearest-name selection.  
**Consequences:**  
- Pros: Perceptually meaningful distances; strong literature/test data; stable thresholds (e.g., <1≈invisible, ~2–3 small diff).  
- Cons: Slightly more compute vs. ΔE*ab; careful implementation required near discontinuities; precompute palette in LAB.  
**Interfaces/Invariants:** `ColorLab {L,a,b}`, `deltaE2000(labA, labB) -> float`.  
**Test:** Golden pairs from literature; thresholds drive "uncertain" label.  
**References:** Sharma/Wu/Dalal (CIEDE2000), Rochester test data.
