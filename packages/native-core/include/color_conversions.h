#pragma once

#include "color_types.h"

namespace ColorAssist {

class ColorConversions {
public:
    // sRGB (gamma-corrected) ↔ Linear RGB
    static ColorRGB sRGBToLinear(const ColorRGB& srgb);
    static ColorRGB linearToSRGB(const ColorRGB& linear);
    
    // Linear RGB ↔ XYZ (D65 illuminant)
    static ColorXYZ rgbToXYZ(const ColorRGB& rgb);
    static ColorRGB xyzToRGB(const ColorXYZ& xyz);
    
    // XYZ ↔ LAB (D65 illuminant)
    static ColorLAB xyzToLAB(const ColorXYZ& xyz);
    static ColorXYZ labToXYZ(const ColorLAB& lab);
    
    // Linear RGB ↔ LMS (Hunt-Pointer-Estevez matrix)
    static ColorLMS rgbToLMS(const ColorRGB& rgb);
    static ColorRGB lmsToRGB(const ColorLMS& lms);
    
    // Convenience functions
    static ColorLAB sRGBToLAB(const ColorRGB& srgb);
    static ColorRGB labToSRGB(const ColorLAB& lab);
    
    // Clamp to valid sRGB range
    static ColorRGB clampRGB(const ColorRGB& rgb);
    
private:
    // D65 white point
    static constexpr float Xn = 0.95047f;
    static constexpr float Yn = 1.00000f;
    static constexpr float Zn = 1.08883f;
    
    // LAB conversion constants
    static constexpr float epsilon = 216.0f / 24389.0f;
    static constexpr float kappa = 24389.0f / 27.0f;
    
    // Helper functions for LAB conversion
    static float f(float t);
    static float f_inv(float t);
};

} // namespace ColorAssist
