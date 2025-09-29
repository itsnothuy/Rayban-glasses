#include "color_naming.h"
#include "deltae2000.h"
#include <algorithm>
#include <limits>
#include <sstream>

namespace ColorAssist {

ColorNaming::ColorNaming() {
    // Initialize with default palette
    palette_ = getDefaultPalette();
}

std::vector<PaletteEntry> ColorNaming::getDefaultPalette() {
    return {
        {"red", ColorLAB(53.24f, 80.09f, 67.20f)},
        {"green", ColorLAB(46.23f, -51.70f, 49.90f)},
        {"blue", ColorLAB(32.30f, 79.20f, -107.86f)},
        {"yellow", ColorLAB(97.14f, -21.55f, 94.48f)},
        {"orange", ColorLAB(70.00f, 43.00f, 73.00f)},
        {"brown", ColorLAB(37.00f, 18.00f, 20.00f)},
        {"pink", ColorLAB(75.00f, 50.00f, -2.00f)},
        {"purple", ColorLAB(50.00f, 75.00f, -50.00f)},
        {"black", ColorLAB(0.00f, 0.00f, 0.00f)},
        {"grey", ColorLAB(53.00f, 0.00f, 0.00f)},
        {"white", ColorLAB(100.00f, 0.00f, 0.00f)},
        {"teal", ColorLAB(60.00f, -35.00f, -10.00f)},
        {"lime", ColorLAB(90.00f, -70.00f, 80.00f)},
        {"navy", ColorLAB(20.00f, 40.00f, -60.00f)},
        {"maroon", ColorLAB(25.00f, 48.00f, 20.00f)},
        {"gold", ColorLAB(85.00f, 5.00f, 80.00f)}
    };
}

void ColorNaming::loadPalette(const std::string& jsonData) {
    // Simple JSON parsing - in production, use a proper JSON library
    palette_.clear();
    
    // This is a simplified parser - just extract the data we need
    std::stringstream ss(jsonData);
    std::string line;
    
    while (std::getline(ss, line)) {
        // Look for name, L, a, b values
        size_t namePos = line.find("\"name\":\"");
        size_t LPos = line.find("\"L\":");
        size_t aPos = line.find("\"a\":");
        size_t bPos = line.find("\"b\":");
        
        if (namePos != std::string::npos && LPos != std::string::npos &&
            aPos != std::string::npos && bPos != std::string::npos) {
            
            // Extract name
            namePos += 8;  // Skip "name":"
            size_t nameEnd = line.find("\"", namePos);
            std::string name = line.substr(namePos, nameEnd - namePos);
            
            // Extract L, a, b values
            float L = std::stof(line.substr(LPos + 4));
            float a = std::stof(line.substr(aPos + 4));
            float b = std::stof(line.substr(bPos + 4));
            
            palette_.push_back({name, ColorLAB(L, a, b)});
        }
    }
    
    // If parsing failed, restore default palette
    if (palette_.empty()) {
        palette_ = getDefaultPalette();
    }
}

ColorMatch ColorNaming::getColorName(const ColorLAB& color) const {
    if (palette_.empty()) {
        return {"unknown", std::numeric_limits<float>::max(), 0.0f};
    }
    
    // Find closest match
    float minDeltaE = std::numeric_limits<float>::max();
    std::string bestName = "unknown";
    
    for (const auto& entry : palette_) {
        float deltaE = DeltaE2000::calculate(color, entry.lab);
        if (deltaE < minDeltaE) {
            minDeltaE = deltaE;
            bestName = entry.name;
        }
    }
    
    // Calculate confidence based on deltaE
    float confidence;
    if (minDeltaE < 1.0f) {
        confidence = 1.0f;  // Perfect match
    } else if (minDeltaE < 5.0f) {
        confidence = 1.0f - (minDeltaE - 1.0f) / 4.0f;  // Linear falloff
    } else {
        confidence = 0.0f;  // Low confidence
    }
    
    return {bestName, minDeltaE, confidence};
}

std::vector<ColorMatch> ColorNaming::getTopMatches(const ColorLAB& color, size_t n) const {
    std::vector<ColorMatch> matches;
    
    // Calculate deltaE for all palette entries
    for (const auto& entry : palette_) {
        float deltaE = DeltaE2000::calculate(color, entry.lab);
        float confidence = deltaE < 5.0f ? (5.0f - deltaE) / 5.0f : 0.0f;
        matches.push_back({entry.name, deltaE, confidence});
    }
    
    // Sort by deltaE (ascending)
    std::sort(matches.begin(), matches.end(), 
              [](const ColorMatch& a, const ColorMatch& b) {
                  return a.deltaE < b.deltaE;
              });
    
    // Return top n matches
    if (matches.size() > n) {
        matches.resize(n);
    }
    
    // Check for uncertainty (if top 2 are very close)
    if (matches.size() >= 2) {
        float diff = matches[1].deltaE - matches[0].deltaE;
        if (diff < uncertaintyThreshold_) {
            // Mark as uncertain
            matches[0].name = matches[0].name + " (uncertain)";
            matches[0].confidence *= 0.5f;
        }
    }
    
    return matches;
}

} // namespace ColorAssist
