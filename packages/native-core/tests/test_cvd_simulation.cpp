#include "cvd_simulation.h"
#include <iostream>
#include <cmath>

using namespace ColorAssist;

extern std::vector<TestResult> g_testResults;

static bool nearEqual(const ColorRGB& a, const ColorRGB& b, float tolerance = 0.01f) {
    return std::abs(a.r - b.r) < tolerance && 
           std::abs(a.g - b.g) < tolerance && 
           std::abs(a.b - b.b) < tolerance;
}

void runCVDSimulationTests() {
    std::cout << "Running CVD Simulation Tests...\n";
    
    // Test normal vision (no change)
    {
        ColorRGB red(1.0f, 0.0f, 0.0f);
        CVDProfile normal{CVDType::None, 1.0f};
        ColorRGB simulated = CVDSimulation::simulate(red, normal);
        
        if (nearEqual(red, simulated)) {
            g_testResults.push_back({"CVD normal vision passthrough", true, ""});
        } else {
            g_testResults.push_back({"CVD normal vision passthrough", false,
                "Color should not change for normal vision"});
        }
    }
    
    // Test protanopia (red-blind) - red should shift
    {
        ColorRGB red(1.0f, 0.0f, 0.0f);
        CVDProfile protan{CVDType::Protanopia, 1.0f};
        ColorRGB simulated = CVDSimulation::simulate(red, protan);
        
        // Red should be significantly different for protanopes
        if (!nearEqual(red, simulated) && simulated.r < 0.9f) {
            g_testResults.push_back({"CVD protanopia red shift", true, ""});
        } else {
            g_testResults.push_back({"CVD protanopia red shift", false,
                "Red should be significantly altered for protanopes"});
        }
    }
    
    // Test deuteranopia (green-blind) - green should shift
    {
        ColorRGB green(0.0f, 1.0f, 0.0f);
        CVDProfile deutan{CVDType::Deuteranopia, 1.0f};
        ColorRGB simulated = CVDSimulation::simulate(green, deutan);
        
        // Green should be significantly different for deuteranopes
        if (!nearEqual(green, simulated) && simulated.g < 0.9f) {
            g_testResults.push_back({"CVD deuteranopia green shift", true, ""});
        } else {
            g_testResults.push_back({"CVD deuteranopia green shift", false,
                "Green should be significantly altered for deuteranopes"});
        }
    }
    
    // Test tritanopia (blue-blind) - blue should shift
    {
        ColorRGB blue(0.0f, 0.0f, 1.0f);
        CVDProfile tritan{CVDType::Tritanopia, 1.0f};
        ColorRGB simulated = CVDSimulation::simulate(blue, tritan);
        
        // Blue should be significantly different for tritanopes
        if (!nearEqual(blue, simulated) && simulated.b < 0.9f) {
            g_testResults.push_back({"CVD tritanopia blue shift", true, ""});
        } else {
            g_testResults.push_back({"CVD tritanopia blue shift", false,
                "Blue should be significantly altered for tritanopes"});
        }
    }
    
    // Test anomalous trichromacy with severity
    {
        ColorRGB red(1.0f, 0.0f, 0.0f);
        CVDProfile mild{CVDType::Protanomaly, 0.3f};
        CVDProfile severe{CVDType::Protanomaly, 0.9f};
        
        ColorRGB mildSim = CVDSimulation::simulate(red, mild);
        ColorRGB severeSim = CVDSimulation::simulate(red, severe);
        
        // Mild should be less affected than severe
        float mildDiff = std::abs(red.r - mildSim.r) + 
                        std::abs(red.g - mildSim.g) + 
                        std::abs(red.b - mildSim.b);
        float severeDiff = std::abs(red.r - severeSim.r) + 
                          std::abs(red.g - severeSim.g) + 
                          std::abs(red.b - severeSim.b);
        
        if (mildDiff < severeDiff) {
            g_testResults.push_back({"CVD severity scaling", true, ""});
        } else {
            g_testResults.push_back({"CVD severity scaling", false,
                "Higher severity should cause more color shift"});
        }
    }
    
    // Test that grey remains grey (achromatic colors)
    {
        ColorRGB grey(0.5f, 0.5f, 0.5f);
        CVDProfile protan{CVDType::Protanopia, 1.0f};
        ColorRGB simulated = CVDSimulation::simulate(grey, protan);
        
        // Grey should remain grey (or very close)
        if (nearEqual(grey, simulated, 0.05f)) {
            g_testResults.push_back({"CVD grey preservation", true, ""});
        } else {
            g_testResults.push_back({"CVD grey preservation", false,
                "Achromatic colors should be preserved"});
        }
    }
}
