cmake_minimum_required(VERSION 3.18)

# Test sources
set(TEST_SOURCES
    test_main.cpp
    test_color_conversions.cpp
    test_deltae2000.cpp
    test_cvd_simulation.cpp
    test_daltonization.cpp
    test_color_naming.cpp
)

# Create test executable
add_executable(native_core_tests ${TEST_SOURCES})

# Link with native_core library
target_link_libraries(native_core_tests native_core)

# Add tests
enable_testing()
add_test(NAME native_core_tests COMMAND native_core_tests)

# Copy test data
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/data/deltae2000_sample.txt
               ${CMAKE_CURRENT_BINARY_DIR}/data/deltae2000_sample.txt COPYONLY)
