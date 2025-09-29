#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ColorAssist {

// Color structures
struct ColorRGB {
    float r, g, b;  // 0.0-1.0 range
    ColorRGB(float r = 0, float g = 0, float b = 0) : r(r), g(g), b(b) {}
};

struct ColorXYZ {
    float x, y, z;
    ColorXYZ(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
};

struct ColorLAB {
    float L, a, b;
    ColorLAB(float L = 0, float a = 0, float b = 0) : L(L), a(a), b(b) {}
};

struct ColorLMS {
    float L, M, S;
    ColorLMS(float L = 0, float M = 0, float S = 0) : L(L), M(M), S(S) {}
};

// CVD types
enum class CVDType {
    None = 0,
    Protanopia,    // Red-blind (dichromat)
    Deuteranopia,  // Green-blind (dichromat)
    Tritanopia,    // Blue-blind (dichromat)
    Protanomaly,   // Red-weak (anomalous trichromat)
    Deuteranomaly, // Green-weak (anomalous trichromat)
    Tritanomaly    // Blue-weak (anomalous trichromat)
};

// CVD profile for simulation
struct CVDProfile {
    CVDType type = CVDType::None;
    float severity = 1.0f;  // 0.0 = normal, 1.0 = complete dichromacy
};

// Color name with confidence
struct ColorMatch {
    std::string name;
    float deltaE;
    float confidence;  // 0.0-1.0
};

// Palette entry
struct PaletteEntry {
    std::string name;
    ColorLAB lab;
};

} // namespace ColorAssist
