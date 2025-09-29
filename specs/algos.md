# Algorithms (quick reference)
- **Color space:** sRGB (D65) → linear RGB → XYZ (D65) → LAB.  
- **Difference:** **CIEDE2000** for nearest-name selection and "uncertain" gating.  
- **CVD simulation:** **Brettel'97** for dichromacy; **Machado'09** for anomalous trichromacy with severity in LMS space.  
- **Daltonization:** LMS-space correction preserving luminance; apply temporal smoothing (EMA window ~0.5–1.0 s) to avoid flicker.  
- **Calibration:** Mini Ishihara + line arrangement heuristic to infer {type, severity}.  
- **Performance:** ROI under reticle; precompute palette in LAB; avoid per-frame JS allocations.

### Minimal references (titles only; see repo wiki for links)
- *The CIEDE2000 Color-Difference Formula* — Sharma, Wu, Dalal  
- *Computerized simulation of color appearance for dichromats* — Brettel, Viénot, Mollon  
- *A Physiologically-Based Model for Simulation of Color Vision Deficiency* — Machado, Oliveira, Fernandes
