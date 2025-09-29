#pragma once

#include "color_types.h"
#include <vector>
#include <string>

namespace ColorAssist {

class ColorNaming {
public:
    ColorNaming();
    
    // Load palette from JSON data
    void loadPalette(const std::string& jsonData);
    
    // Get color name for a given LAB color
    ColorMatch getColorName(const ColorLAB& color) const;
    
    // Get top N matches
    std::vector<ColorMatch> getTopMatches(const ColorLAB& color, size_t n = 3) const;
    
    // Set uncertainty threshold (deltaE difference between 1st and 2nd best)
    void setUncertaintyThreshold(float threshold) { uncertaintyThreshold_ = threshold; }
    
    // Get default palette
    static std::vector<PaletteEntry> getDefaultPalette();
    
private:
    std::vector<PaletteEntry> palette_;
    float uncertaintyThreshold_ = 2.0f;  // Default threshold for "uncertain" state
};

} // namespace ColorAssist
