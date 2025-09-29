#pragma once

#include "color_types.h"

namespace ColorAssist {

class Daltonization {
public:
    struct Options {
        float strength = 1.0f;      // 0.0-1.0, how much correction to apply
        bool preserveLuminance = true;
        CVDProfile cvdProfile;
    };
    
    // Apply daltonization to enhance color separation
    static ColorRGB daltonize(const ColorRGB& color, const Options& options);
    
    // Process an entire frame (in-place)
    static void daltonizeFrame(ColorRGB* frame, size_t width, size_t height,
                              const Options& options);
    
private:
    // LMS-based daltonization algorithm
    // Projects confusing colors onto distinguishable axes while preserving luminance
    static ColorRGB daltonizeLMS(const ColorRGB& color, const Options& options);
    
    // Shift confusing colors in LMS space
    static ColorLMS shiftLMS(const ColorLMS& lms, CVDType type, float strength);
    
    // Preserve luminance after LMS manipulation
    static ColorRGB preserveLuminance(const ColorRGB& original, const ColorRGB& daltonized);
};

} // namespace ColorAssist
