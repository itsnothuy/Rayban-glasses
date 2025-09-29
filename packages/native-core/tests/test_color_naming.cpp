#include "color_naming.h"
#include "color_conversions.h"
#include <iostream>

using namespace ColorAssist;

extern std::vector<TestResult> g_testResults;

void runColorNamingTests() {
    std::cout << "Running Color Naming Tests...\n";
    
    ColorNaming naming;
    
    // Test primary colors
    {
        // Pure red
        ColorRGB red(1.0f, 0.0f, 0.0f);
        ColorLAB redLAB = ColorConversions::sRGBToLAB(red);
        ColorMatch match = naming.getColorName(redLAB);
        
        if (match.name == "red" && match.confidence > 0.8f) {
            g_testResults.push_back({"Color naming pure red", true, ""});
        } else {
            g_testResults.push_back({"Color naming pure red", false,
                "Expected 'red', got '" + match.name + "'"});
        }
    }
    
    // Test color close to palette entry
    {
        // Use a color very close to blue from palette
        ColorLAB nearBlue(32.5f, 79.0f, -107.5f);  // Very close to blue palette entry
        ColorMatch match = naming.getColorName(nearBlue);
        
        if (match.name == "blue" && match.deltaE < 1.0f) {
            g_testResults.push_back({"Color naming near match", true, ""});
        } else {
            g_testResults.push_back({"Color naming near match", false,
                "Expected 'blue' with low deltaE"});
        }
    }
    
    // Test black and white
    {
        ColorLAB black(0.0f, 0.0f, 0.0f);
        ColorLAB white(100.0f, 0.0f, 0.0f);
        
        ColorMatch blackMatch = naming.getColorName(black);
        ColorMatch whiteMatch = naming.getColorName(white);
        
        bool blackOk = blackMatch.name == "black" && blackMatch.deltaE < 1.0f;
        bool whiteOk = whiteMatch.name == "white" && whiteMatch.deltaE < 1.0f;
        
        if (blackOk && whiteOk) {
            g_testResults.push_back({"Color naming black/white", true, ""});
        } else {
            g_testResults.push_back({"Color naming black/white", false,
                "Black or white naming failed"});
        }
    }
    
    // Test grey (ambiguous color)
    {
        ColorLAB grey(53.0f, 0.0f, 0.0f);  // Exactly matches grey in palette
        ColorMatch match = naming.getColorName(grey);
        
        if (match.name == "grey" && match.deltaE < 0.1f) {
            g_testResults.push_back({"Color naming grey", true, ""});
        } else {
            g_testResults.push_back({"Color naming grey", false,
                "Expected 'grey', got '" + match.name + "'"});
        }
    }
    
    // Test uncertainty threshold
    {
        // Create a color between two palette entries
        ColorLAB ambiguous(60.0f, 10.0f, 10.0f);  // Between several colors
        auto topMatches = naming.getTopMatches(ambiguous, 2);
        
        if (topMatches.size() >= 2) {
            float diff = topMatches[1].deltaE - topMatches[0].deltaE;
            
            // Set a low threshold to trigger uncertainty
            naming.setUncertaintyThreshold(5.0f);
            auto matches2 = naming.getTopMatches(ambiguous, 2);
            
            bool hasUncertain = matches2[0].name.find("uncertain") != std::string::npos;
            
            if (diff < 5.0f && hasUncertain) {
                g_testResults.push_back({"Color naming uncertainty detection", true, ""});
            } else {
                g_testResults.push_back({"Color naming uncertainty detection", false,
                    "Should mark as uncertain when top matches are close"});
            }
        }
    }
    
    // Test confidence calculation
    {
        // Very close match should have high confidence
        ColorLAB exactRed(53.24f, 80.09f, 67.20f);  // Exact red from palette
        ColorMatch exactMatch = naming.getColorName(exactRed);
        
        // Far match should have low confidence
        ColorLAB farColor(50.0f, 20.0f, 20.0f);  // Not close to any palette color
        ColorMatch farMatch = naming.getColorName(farColor);
        
        if (exactMatch.confidence > 0.95f && farMatch.confidence < 0.5f) {
            g_testResults.push_back({"Color naming confidence scaling", true, ""});
        } else {
            g_testResults.push_back({"Color naming confidence scaling", false,
                "Confidence should scale with deltaE"});
        }
    }
    
    // Test top N matches
    {
        ColorLAB testColor(50.0f, 40.0f, 30.0f);
        auto top3 = naming.getTopMatches(testColor, 3);
        
        if (top3.size() == 3 && 
            top3[0].deltaE <= top3[1].deltaE && 
            top3[1].deltaE <= top3[2].deltaE) {
            g_testResults.push_back({"Color naming top N matches", true, ""});
        } else {
            g_testResults.push_back({"Color naming top N matches", false,
                "Top matches should be sorted by deltaE"});
        }
    }
}
