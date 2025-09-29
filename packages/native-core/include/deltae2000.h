#pragma once

#include "color_types.h"

namespace ColorAssist {

class DeltaE2000 {
public:
    // Calculate CIEDE2000 color difference
    // Returns ΔE₀₀ value where:
    // < 1.0: not perceptible by human eyes
    // 1-2: perceptible through close observation
    // 2-10: perceptible at a glance
    // 11-49: colors are more similar than opposite
    // 100: colors are exactly opposite
    static float calculate(const ColorLAB& lab1, const ColorLAB& lab2);
    
    // Parametric version with custom weights (default: kL=kC=kH=1)
    static float calculate(const ColorLAB& lab1, const ColorLAB& lab2,
                          float kL, float kC, float kH);
    
private:
    static constexpr float pi = 3.14159265358979323846f;
    
    // Helper functions
    static float degrees(float radians);
    static float radians(float degrees);
    static float hpf(float x, float y);
    static float dhpf(float C1, float C2, float h1p, float h2p);
    static float ahpf(float C1, float C2, float h1p, float h2p);
};

} // namespace ColorAssist
