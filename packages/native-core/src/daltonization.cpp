#include "daltonization.h"
#include "color_conversions.h"
#include "cvd_simulation.h"
#include <cmath>
#include <algorithm>

namespace ColorAssist {

ColorLMS Daltonization::shiftLMS(const ColorLMS& lms, CVDType type, float strength) {
    ColorLMS shifted = lms;
    
    // Apply shifts based on CVD type to enhance distinguishability
    switch (type) {
        case CVDType::Protanopia:
        case CVDType::Protanomaly:
            // Shift reds by modifying M and S based on missing L information
            shifted.M = lms.M + strength * 0.7f * (lms.L - lms.M);
            shifted.S = lms.S + strength * 0.3f * (lms.L - lms.S);
            break;
            
        case CVDType::Deuteranopia:
        case CVDType::Deuteranomaly:
            // Shift greens by modifying L and S based on missing M information
            shifted.L = lms.L + strength * 0.7f * (lms.M - lms.L);
            shifted.S = lms.S + strength * 0.3f * (lms.M - lms.S);
            break;
            
        case CVDType::Tritanopia:
        case CVDType::Tritanomaly:
            // Shift blues by modifying L and M based on missing S information
            shifted.L = lms.L + strength * 0.5f * (lms.S - lms.L);
            shifted.M = lms.M + strength * 0.5f * (lms.S - lms.M);
            break;
            
        default:
            break;
    }
    
    return shifted;
}

ColorRGB Daltonization::preserveLuminance(const ColorRGB& original, const ColorRGB& daltonized) {
    // Calculate relative luminance using Rec. 709 coefficients
    float origLum = 0.2126f * original.r + 0.7152f * original.g + 0.0722f * original.b;
    float daltLum = 0.2126f * daltonized.r + 0.7152f * daltonized.g + 0.0722f * daltonized.b;
    
    // Avoid division by zero
    if (daltLum < 0.001f) {
        return original;
    }
    
    // Scale to preserve luminance
    float scale = origLum / daltLum;
    
    return ColorRGB(
        daltonized.r * scale,
        daltonized.g * scale,
        daltonized.b * scale
    );
}

ColorRGB Daltonization::daltonizeLMS(const ColorRGB& color, const Options& options) {
    // Simulate what the CVD user would see
    ColorRGB simulated = CVDSimulation::simulate(color, options.cvdProfile);
    
    // Calculate error between original and simulated
    ColorRGB error(
        color.r - simulated.r,
        color.g - simulated.g,
        color.b - simulated.b
    );
    
    // Convert error to LMS space
    ColorLMS errorLMS = ColorConversions::rgbToLMS(error);
    
    // Shift the error to make it visible
    ColorLMS shiftedLMS = shiftLMS(errorLMS, options.cvdProfile.type, options.strength);
    
    // Convert back to RGB
    ColorRGB shiftedError = ColorConversions::lmsToRGB(shiftedLMS);
    
    // Add shifted error to original color
    ColorRGB daltonized(
        color.r + shiftedError.r,
        color.g + shiftedError.g,
        color.b + shiftedError.b
    );
    
    // Preserve luminance if requested
    if (options.preserveLuminance) {
        daltonized = preserveLuminance(color, daltonized);
    }
    
    // Clamp to valid range
    return ColorConversions::clampRGB(daltonized);
}

ColorRGB Daltonization::daltonize(const ColorRGB& color, const Options& options) {
    // Skip if no CVD profile or zero strength
    if (options.cvdProfile.type == CVDType::None || options.strength <= 0.0f) {
        return color;
    }
    
    return daltonizeLMS(color, options);
}

void Daltonization::daltonizeFrame(ColorRGB* frame, size_t width, size_t height,
                                  const Options& options) {
    // Process each pixel
    size_t pixelCount = width * height;
    for (size_t i = 0; i < pixelCount; ++i) {
        frame[i] = daltonize(frame[i], options);
    }
}

} // namespace ColorAssist
