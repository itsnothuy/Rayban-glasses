#include <iostream>
#include <vector>
#include <string>
#include <functional>

// Simple test framework
struct TestResult {
    std::string name;
    bool passed;
    std::string message;
};

std::vector<TestResult> g_testResults;
std::vector<std::function<void()>> g_tests;

#define TEST(name) \
    void test_##name(); \
    struct test_##name##_registrar { \
        test_##name##_registrar() { \
            g_tests.push_back(test_##name); \
        } \
    } test_##name##_instance; \
    void test_##name()

#define ASSERT_TRUE(condition) \
    if (!(condition)) { \
        g_testResults.push_back({__FUNCTION__, false, "Assertion failed: " #condition}); \
        return; \
    }

#define ASSERT_NEAR(actual, expected, tolerance) \
    if (std::abs((actual) - (expected)) > (tolerance)) { \
        g_testResults.push_back({__FUNCTION__, false, \
            "Expected " + std::to_string(expected) + " but got " + std::to_string(actual)}); \
        return; \
    }

#define ASSERT_EQ(actual, expected) \
    if ((actual) != (expected)) { \
        g_testResults.push_back({__FUNCTION__, false, \
            "Expected " + std::to_string(expected) + " but got " + std::to_string(actual)}); \
        return; \
    }

// Declare test functions
extern void runColorConversionTests();
extern void runDeltaE2000Tests();
extern void runCVDSimulationTests();
extern void runDaltonizationTests();
extern void runColorNamingTests();

int main() {
    std::cout << "Running ColorAssist Native Core Tests...\n\n";
    
    // Run all test suites
    runColorConversionTests();
    runDeltaE2000Tests();
    runCVDSimulationTests();
    runDaltonizationTests();
    runColorNamingTests();
    
    // Run registered tests
    for (const auto& test : g_tests) {
        test();
    }
    
    // Summary
    int passed = 0;
    int failed = 0;
    
    for (const auto& result : g_testResults) {
        if (result.passed) {
            passed++;
            std::cout << "[PASS] " << result.name << "\n";
        } else {
            failed++;
            std::cout << "[FAIL] " << result.name << " - " << result.message << "\n";
        }
    }
    
    std::cout << "\n========================================\n";
    std::cout << "Tests passed: " << passed << "\n";
    std::cout << "Tests failed: " << failed << "\n";
    std::cout << "Total tests: " << (passed + failed) << "\n";
    std::cout << "========================================\n";
    
    return failed > 0 ? 1 : 0;
}
