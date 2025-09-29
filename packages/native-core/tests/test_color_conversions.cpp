#include "color_conversions.h"
#include <iostream>
#include <cmath>

using namespace ColorAssist;

extern std::vector<TestResult> g_testResults;

static bool nearEqual(float a, float b, float tolerance = 0.001f) {
    return std::abs(a - b) < tolerance;
}

static bool nearEqual(const ColorRGB& a, const ColorRGB& b, float tolerance = 0.001f) {
    return nearEqual(a.r, b.r, tolerance) && 
           nearEqual(a.g, b.g, tolerance) && 
           nearEqual(a.b, b.b, tolerance);
}

static bool nearEqual(const ColorLAB& a, const ColorLAB& b, float tolerance = 0.1f) {
    return nearEqual(a.L, b.L, tolerance) && 
           nearEqual(a.a, b.a, tolerance) && 
           nearEqual(a.b, b.b, tolerance);
}

void runColorConversionTests() {
    std::cout << "Running Color Conversion Tests...\n";
    
    // Test sRGB to Linear and back
    {
        ColorRGB srgb(0.5f, 0.5f, 0.5f);
        ColorRGB linear = ColorConversions::sRGBToLinear(srgb);
        ColorRGB back = ColorConversions::linearToSRGB(linear);
        
        if (nearEqual(srgb, back)) {
            g_testResults.push_back({"sRGB<->Linear round trip", true, ""});
        } else {
            g_testResults.push_back({"sRGB<->Linear round trip", false, "Round trip failed"});
        }
    }
    
    // Test known sRGB to LAB conversions
    {
        // White
        ColorRGB white(1.0f, 1.0f, 1.0f);
        ColorLAB whiteLAB = ColorConversions::sRGBToLAB(white);
        if (nearEqual(whiteLAB.L, 100.0f, 0.5f)) {
            g_testResults.push_back({"White LAB conversion", true, ""});
        } else {
            g_testResults.push_back({"White LAB conversion", false, 
                "Expected L=100, got L=" + std::to_string(whiteLAB.L)});
        }
        
        // Black
        ColorRGB black(0.0f, 0.0f, 0.0f);
        ColorLAB blackLAB = ColorConversions::sRGBToLAB(black);
        if (nearEqual(blackLAB.L, 0.0f, 0.5f)) {
            g_testResults.push_back({"Black LAB conversion", true, ""});
        } else {
            g_testResults.push_back({"Black LAB conversion", false,
                "Expected L=0, got L=" + std::to_string(blackLAB.L)});
        }
    }
    
    // Test RGB to XYZ to LAB round trip
    {
        ColorRGB rgb(0.7f, 0.3f, 0.2f);
        ColorLAB lab = ColorConversions::sRGBToLAB(rgb);
        ColorRGB back = ColorConversions::labToSRGB(lab);
        
        if (nearEqual(rgb, back, 0.01f)) {
            g_testResults.push_back({"RGB<->LAB round trip", true, ""});
        } else {
            g_testResults.push_back({"RGB<->LAB round trip", false, "Round trip failed"});
        }
    }
    
    // Test RGB clamping
    {
        ColorRGB outOfRange(1.5f, -0.5f, 0.5f);
        ColorRGB clamped = ColorConversions::clampRGB(outOfRange);
        
        if (clamped.r == 1.0f && clamped.g == 0.0f && clamped.b == 0.5f) {
            g_testResults.push_back({"RGB clamping", true, ""});
        } else {
            g_testResults.push_back({"RGB clamping", false, "Clamping failed"});
        }
    }
}
