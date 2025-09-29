#pragma once

#include "color_types.h"
#include <array>

namespace ColorAssist {

class CVDSimulation {
public:
    // Simulate CVD on a single color
    static ColorRGB simulate(const ColorRGB& color, const CVDProfile& profile);
    
    // Process an entire frame (in-place)
    static void simulateFrame(ColorRGB* frame, size_t width, size_t height, 
                             const CVDProfile& profile);
    
private:
    // Brettel et al. 1997 dichromat simulation
    static ColorRGB simulateBrettel(const ColorRGB& color, CVDType type);
    
    // Machado et al. 2009 anomalous trichromacy simulation  
    static ColorRGB simulateMachado(const ColorRGB& color, CVDType type, float severity);
    
    // Precomputed matrices for Brettel simulation
    struct BrettelMatrices {
        std::array<float, 9> rgb2lms;
        std::array<float, 9> lms2rgb_protan;
        std::array<float, 9> lms2rgb_deutan;
        std::array<float, 9> lms2rgb_tritan_1;
        std::array<float, 9> lms2rgb_tritan_2;
    };
    
    static const BrettelMatrices& getBrettelMatrices();
    
    // Get Machado matrix for given type and severity
    static std::array<float, 9> getMachadoMatrix(CVDType type, float severity);
    
    // Matrix multiplication helpers
    static ColorLMS applyMatrix(const ColorLMS& color, const std::array<float, 9>& matrix);
    static ColorRGB applyMatrix(const ColorRGB& color, const std::array<float, 9>& matrix);
};

} // namespace ColorAssist
