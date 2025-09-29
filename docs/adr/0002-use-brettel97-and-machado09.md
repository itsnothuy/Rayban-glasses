# ADR 0002 – Use Brettel'97 and Machado'09 for CVD simulation
**Status:** Accepted  
**Context:** We need realistic simulation for dichromacy and tunable severity for anomalous trichromacy.  
**Decision:**  
- **Brettel et al., 1997** for dichromat simulation (protan/deutan/tritan) in device-independent space.  
- **Machado et al., 2009** for anomalous trichromacy with a severity parameter in LMS space.  
**Consequences:**  
- Unified coverage of dichromacy and anomalous trichromacy; severity slider supported.  
- Requires careful color-space transforms and gamut handling.  
**Interfaces/Invariants:** `simulateCVD(frame, profile)` where `profile = {type, severity}`; severity ∈ [0,1].  
**Test:** Visual checks on primaries; golden images for regression.  
**References:** Brettel'97 (JOSA A), Machado'09 (VIS).
