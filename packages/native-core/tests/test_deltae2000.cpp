#include "deltae2000.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

using namespace ColorAssist;

extern std::vector<TestResult> g_testResults;

void runDeltaE2000Tests() {
    std::cout << "Running DeltaE2000 Tests...\n";
    
    // Test identical colors
    {
        ColorLAB color1(50.0f, 0.0f, 0.0f);
        ColorLAB color2(50.0f, 0.0f, 0.0f);
        float deltaE = DeltaE2000::calculate(color1, color2);
        
        if (std::abs(deltaE) < 0.001f) {
            g_testResults.push_back({"DeltaE2000 identical colors", true, ""});
        } else {
            g_testResults.push_back({"DeltaE2000 identical colors", false,
                "Expected 0, got " + std::to_string(deltaE)});
        }
    }
    
    // Test with known values from test data file
    std::ifstream testFile("data/deltae2000_sample.txt");
    if (testFile.is_open()) {
        std::string line;
        int testCount = 0;
        int passCount = 0;
        
        while (std::getline(testFile, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            std::istringstream iss(line);
            float L1, a1, b1, L2, a2, b2, expectedDE;
            
            if (iss >> L1 >> a1 >> b1 >> L2 >> a2 >> b2 >> expectedDE) {
                ColorLAB lab1(L1, a1, b1);
                ColorLAB lab2(L2, a2, b2);
                float calculated = DeltaE2000::calculate(lab1, lab2);
                
                testCount++;
                if (std::abs(calculated - expectedDE) < 0.01f) {
                    passCount++;
                }
            }
        }
        
        if (testCount > 0) {
            if (passCount == testCount) {
                g_testResults.push_back({"DeltaE2000 test data validation", true, ""});
            } else {
                g_testResults.push_back({"DeltaE2000 test data validation", false,
                    std::to_string(passCount) + "/" + std::to_string(testCount) + " tests passed"});
            }
        }
        testFile.close();
    } else {
        // If file not found, test with hardcoded values
        ColorLAB lab1(50.0f, 2.6772f, -79.7751f);
        ColorLAB lab2(50.0f, 0.0f, -82.7485f);
        float calculated = DeltaE2000::calculate(lab1, lab2);
        float expected = 2.0425f;
        
        if (std::abs(calculated - expected) < 0.01f) {
            g_testResults.push_back({"DeltaE2000 hardcoded test", true, ""});
        } else {
            g_testResults.push_back({"DeltaE2000 hardcoded test", false,
                "Expected " + std::to_string(expected) + ", got " + std::to_string(calculated)});
        }
    }
    
    // Test threshold meanings
    {
        // Colors that should be imperceptible (deltaE < 1)
        ColorLAB color1(50.0f, 0.0f, 0.0f);
        ColorLAB color2(50.5f, 0.2f, 0.3f);
        float deltaE = DeltaE2000::calculate(color1, color2);
        
        if (deltaE < 1.0f) {
            g_testResults.push_back({"DeltaE2000 imperceptible difference", true, ""});
        } else {
            g_testResults.push_back({"DeltaE2000 imperceptible difference", false,
                "DeltaE " + std::to_string(deltaE) + " should be < 1"});
        }
    }
}
