#include "daltonization.h"
#include "cvd_simulation.h"
#include <iostream>
#include <cmath>

using namespace ColorAssist;

extern std::vector<TestResult> g_testResults;

static float colorDistance(const ColorRGB& a, const ColorRGB& b) {
    float dr = a.r - b.r;
    float dg = a.g - b.g;
    float db = a.b - b.b;
    return std::sqrt(dr * dr + dg * dg + db * db);
}

static float getLuminance(const ColorRGB& color) {
    return 0.2126f * color.r + 0.7152f * color.g + 0.0722f * color.b;
}

void runDaltonizationTests() {
    std::cout << "Running Daltonization Tests...\n";
    
    // Test no daltonization for normal vision
    {
        ColorRGB red(1.0f, 0.0f, 0.0f);
        Daltonization::Options opts;
        opts.cvdProfile = {CVDType::None, 1.0f};
        opts.strength = 1.0f;
        
        ColorRGB daltonized = Daltonization::daltonize(red, opts);
        
        if (colorDistance(red, daltonized) < 0.01f) {
            g_testResults.push_back({"Daltonization normal vision passthrough", true, ""});
        } else {
            g_testResults.push_back({"Daltonization normal vision passthrough", false,
                "Color should not change for normal vision"});
        }
    }
    
    // Test daltonization improves distinguishability
    {
        ColorRGB red(1.0f, 0.0f, 0.0f);
        ColorRGB green(0.0f, 1.0f, 0.0f);
        
        CVDProfile protan{CVDType::Protanopia, 1.0f};
        Daltonization::Options opts;
        opts.cvdProfile = protan;
        opts.strength = 1.0f;
        opts.preserveLuminance = false;
        
        // Simulate what protanope sees
        ColorRGB redSim = CVDSimulation::simulate(red, protan);
        ColorRGB greenSim = CVDSimulation::simulate(green, protan);
        float confusedDist = colorDistance(redSim, greenSim);
        
        // Apply daltonization
        ColorRGB redDalt = Daltonization::daltonize(red, opts);
        ColorRGB greenDalt = Daltonization::daltonize(green, opts);
        
        // Simulate what protanope sees after daltonization
        ColorRGB redDaltSim = CVDSimulation::simulate(redDalt, protan);
        ColorRGB greenDaltSim = CVDSimulation::simulate(greenDalt, protan);
        float improvedDist = colorDistance(redDaltSim, greenDaltSim);
        
        if (improvedDist > confusedDist * 1.2f) {  // At least 20% improvement
            g_testResults.push_back({"Daltonization improves separation", true, ""});
        } else {
            g_testResults.push_back({"Daltonization improves separation", false,
                "Daltonization should increase color separation"});
        }
    }
    
    // Test luminance preservation
    {
        ColorRGB color(0.7f, 0.3f, 0.2f);
        Daltonization::Options opts;
        opts.cvdProfile = {CVDType::Deuteranopia, 1.0f};
        opts.strength = 1.0f;
        opts.preserveLuminance = true;
        
        float origLum = getLuminance(color);
        ColorRGB daltonized = Daltonization::daltonize(color, opts);
        float daltLum = getLuminance(daltonized);
        
        if (std::abs(origLum - daltLum) < 0.05f) {
            g_testResults.push_back({"Daltonization luminance preservation", true, ""});
        } else {
            g_testResults.push_back({"Daltonization luminance preservation", false,
                "Luminance should be preserved when option is enabled"});
        }
    }
    
    // Test strength parameter
    {
        ColorRGB color(1.0f, 0.5f, 0.0f);
        Daltonization::Options optsWeak;
        optsWeak.cvdProfile = {CVDType::Protanomaly, 0.7f};
        optsWeak.strength = 0.3f;
        
        Daltonization::Options optsStrong;
        optsStrong.cvdProfile = {CVDType::Protanomaly, 0.7f};
        optsStrong.strength = 1.0f;
        
        ColorRGB weakDalt = Daltonization::daltonize(color, optsWeak);
        ColorRGB strongDalt = Daltonization::daltonize(color, optsStrong);
        
        float weakChange = colorDistance(color, weakDalt);
        float strongChange = colorDistance(color, strongDalt);
        
        if (strongChange > weakChange * 2.0f) {
            g_testResults.push_back({"Daltonization strength scaling", true, ""});
        } else {
            g_testResults.push_back({"Daltonization strength scaling", false,
                "Higher strength should cause more change"});
        }
    }
    
    // Test zero strength (no change)
    {
        ColorRGB color(0.5f, 0.7f, 0.3f);
        Daltonization::Options opts;
        opts.cvdProfile = {CVDType::Deuteranopia, 1.0f};
        opts.strength = 0.0f;
        
        ColorRGB daltonized = Daltonization::daltonize(color, opts);
        
        if (colorDistance(color, daltonized) < 0.01f) {
            g_testResults.push_back({"Daltonization zero strength", true, ""});
        } else {
            g_testResults.push_back({"Daltonization zero strength", false,
                "Zero strength should not change color"});
        }
    }
}
