# Native Module Integration Guide

This document explains how to integrate the C++ native-core with React Native using VisionCamera's JSI Frame Processor plugin system.

## Overview

The integration requires:
1. C++ plugin implementing VisionCamera's frame processor interface
2. iOS/Android build configuration to link native-core
3. JavaScript/TypeScript bindings (already in `src/vision/frameProcessor.ts`)

## Architecture

```
frameProcessor.ts (JS)
       ↓ (JSI - zero copy)
ColorAssistPlugin.cpp (C++ wrapper)
       ↓ (direct calls)
native-core library (algorithms)
```

## Implementation Steps

### 1. Create VisionCamera Plugin (C++)

Create `packages/app/cpp/ColorAssistPlugin.cpp`:

```cpp
#include <VisionCamera/FrameProcessorPlugin.h>
#include <VisionCamera/Frame.h>
#include "color_naming.h"
#include "color_conversions.h"
#include "cvd_simulation.h"
#include "daltonization.h"

using namespace vision;
using namespace ColorAssist;

class ColorAssistPlugin : public FrameProcessorPlugin {
private:
    ColorNaming naming_;
    
public:
    ColorAssistPlugin() {
        // Initialize with default palette
    }
    
    // Process ROI for color naming
    jobject processROI(jsi::Runtime& runtime, 
                      const std::shared_ptr<Frame>& frame,
                      int x, int y, int width, int height) {
        // 1. Extract ROI pixels from frame buffer
        auto pixels = extractROI(frame, x, y, width, height);
        
        // 2. Average pixels to get representative color
        ColorRGB avgColor = averagePixels(pixels);
        
        // 3. Convert to LAB
        ColorLAB lab = ColorConversions::sRGBToLAB(avgColor);
        
        // 4. Get color name
        ColorMatch match = naming_.getColorName(lab);
        
        // 5. Return JSI object
        auto result = jsi::Object(runtime);
        result.setProperty(runtime, "name", jsi::String::createFromUtf8(runtime, match.name));
        result.setProperty(runtime, "deltaE", jsi::Value(match.deltaE));
        result.setProperty(runtime, "confidence", jsi::Value(match.confidence));
        result.setProperty(runtime, "labL", jsi::Value(lab.L));
        result.setProperty(runtime, "labA", jsi::Value(lab.a));
        result.setProperty(runtime, "labB", jsi::Value(lab.b));
        
        return result;
    }
    
    // Simulate CVD on entire frame
    void simulateFrame(const std::shared_ptr<Frame>& frame,
                      const std::string& cvdType,
                      float severity) {
        // 1. Get frame buffer
        auto buffer = frame->getBuffer();
        
        // 2. Convert to RGB array
        std::vector<ColorRGB> pixels = bufferToRGB(buffer);
        
        // 3. Create CVD profile
        CVDProfile profile{parseCVDType(cvdType), severity};
        
        // 4. Apply simulation
        CVDSimulation::simulateFrame(pixels.data(), 
                                    frame->getWidth(), 
                                    frame->getHeight(), 
                                    profile);
        
        // 5. Write back to buffer
        rgbToBuffer(pixels, buffer);
    }
    
    // Apply daltonization
    void daltonizeFrame(const std::shared_ptr<Frame>& frame,
                       const std::string& cvdType,
                       float severity,
                       float strength) {
        auto buffer = frame->getBuffer();
        std::vector<ColorRGB> pixels = bufferToRGB(buffer);
        
        Daltonization::Options opts;
        opts.cvdProfile = {parseCVDType(cvdType), severity};
        opts.strength = strength;
        opts.preserveLuminance = true;
        
        Daltonization::daltonizeFrame(pixels.data(),
                                     frame->getWidth(),
                                     frame->getHeight(),
                                     opts);
        
        rgbToBuffer(pixels, buffer);
    }
    
private:
    CVDType parseCVDType(const std::string& type) {
        if (type == "protanopia") return CVDType::Protanopia;
        if (type == "deuteranopia") return CVDType::Deuteranopia;
        if (type == "tritanopia") return CVDType::Tritanopia;
        if (type == "protanomaly") return CVDType::Protanomaly;
        if (type == "deuteranomaly") return CVDType::Deuteranomaly;
        if (type == "tritanomaly") return CVDType::Tritanomaly;
        return CVDType::None;
    }
    
    // Helper to extract ROI from frame buffer
    std::vector<ColorRGB> extractROI(const std::shared_ptr<Frame>& frame,
                                     int x, int y, int width, int height) {
        // Implementation depends on frame format (YUV, RGB, etc.)
        // Convert to RGB if necessary
        std::vector<ColorRGB> pixels;
        // ... implementation
        return pixels;
    }
    
    ColorRGB averagePixels(const std::vector<ColorRGB>& pixels) {
        float r = 0, g = 0, b = 0;
        for (const auto& p : pixels) {
            r += p.r;
            g += p.g;
            b += p.b;
        }
        size_t n = pixels.size();
        return ColorRGB(r / n, g / n, b / n);
    }
    
    std::vector<ColorRGB> bufferToRGB(const FrameBuffer& buffer) {
        // Convert frame buffer to RGB array
        // Handle different formats (YUV420, NV21, etc.)
        std::vector<ColorRGB> pixels;
        // ... implementation
        return pixels;
    }
    
    void rgbToBuffer(const std::vector<ColorRGB>& pixels, FrameBuffer& buffer) {
        // Write RGB array back to frame buffer
        // ... implementation
    }
};

VISION_EXPORT_FRAME_PROCESSOR(ColorAssist, ColorAssistPlugin)
```

### 2. iOS Configuration

Create `packages/app/ios/ColorAssist-Bridging-Header.h`:

```objc
#import <VisionCamera/FrameProcessorPlugin.h>
#import <VisionCamera/Frame.h>
```

Update `packages/app/ios/Podfile`:

```ruby
require_relative '../node_modules/react-native/scripts/react_native_pods'
require_relative '../node_modules/@react-native-community/cli-platform-ios/native_modules'

platform :ios, '13.0'

target 'ColorAssist' do
  config = use_native_modules!

  use_react_native!(
    :path => config[:reactNativePath],
    :hermes_enabled => true
  )

  # VisionCamera
  pod 'VisionCamera', :path => '../node_modules/react-native-vision-camera'
  
  # Link native-core as static library
  pod 'ColorAssistCore', :path => '../../native-core'

  post_install do |installer|
    react_native_post_install(installer)
  end
end
```

Create `packages/native-core/ColorAssistCore.podspec`:

```ruby
Pod::Spec.new do |s|
  s.name         = "ColorAssistCore"
  s.version      = "0.1.0"
  s.summary      = "Color vision assistance core algorithms"
  s.homepage     = "https://github.com/yourusername/color-assist"
  s.license      = "MIT"
  s.author       = { "Your Name" => "your@email.com" }
  s.platform     = :ios, "13.0"
  s.source       = { :path => "." }
  
  s.source_files  = "src/**/*.{cpp,h}", "include/**/*.h"
  s.header_dir    = "ColorAssistCore"
  s.public_header_files = "include/**/*.h"
  
  s.requires_arc = true
  s.compiler_flags = "-std=c++17 -O3"
end
```

### 3. Android Configuration

Create `packages/app/android/app/src/main/cpp/CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.18)
project(ColorAssistPlugin)

set(CMAKE_CXX_STANDARD 17)

# Find native-core
add_subdirectory(../../../../native-core native-core)

# Plugin source
add_library(
  ColorAssistPlugin
  SHARED
  ColorAssistPlugin.cpp
  cpp-adapter.cpp
)

# Link libraries
target_link_libraries(
  ColorAssistPlugin
  native_core
  log
  android
)

# VisionCamera includes
target_include_directories(
  ColorAssistPlugin
  PRIVATE
  ${CMAKE_SOURCE_DIR}/../../../../../node_modules/react-native-vision-camera/cpp
)
```

Update `packages/app/android/app/build.gradle`:

```gradle
android {
    ...
    
    externalNativeBuild {
        cmake {
            path "src/main/cpp/CMakeLists.txt"
            version "3.18.1"
        }
    }
    
    defaultConfig {
        ...
        
        externalNativeBuild {
            cmake {
                cppFlags "-std=c++17 -O3 -frtti -fexceptions"
                arguments "-DANDROID_STL=c++_shared"
            }
        }
        
        ndk {
            abiFilters "arm64-v8a", "armeabi-v7a", "x86", "x86_64"
        }
    }
}
```

### 4. JavaScript Bindings

Already implemented in `src/vision/frameProcessor.ts` - this uses the VisionCamera plugin API to call the native methods.

## Testing the Integration

1. **Build native-core**:
   ```bash
   cmake -S packages/native-core -B packages/native-core/build -G Ninja
   cmake --build packages/native-core/build --config Release
   ```

2. **iOS**:
   ```bash
   cd packages/app/ios
   pod install
   cd ..
   yarn ios
   ```

3. **Android**:
   ```bash
   cd packages/app
   yarn android
   ```

4. **Verify in Diagnostics screen** that latency is ≤150ms at 95th percentile.

## Troubleshooting

### "Plugin not found" error
- Ensure the plugin is properly exported with `VISION_EXPORT_FRAME_PROCESSOR`
- Check that the plugin is linked in native build

### High latency
- Profile with Android Studio / Xcode Instruments
- Check if SIMD optimizations are enabled
- Reduce ROI size or frame processing frequency

### Build errors
- Verify CMake version ≥3.18
- Check NDK version (25+ recommended)
- Ensure all include paths are correct

## Performance Tips

1. **Use SIMD**: Enable NEON (ARM) or SSE (x86) for color conversions
2. **Minimize copies**: Work directly with frame buffers when possible
3. **Batch operations**: Process multiple pixels in tight loops
4. **Cache palette**: Precompute LAB values for color naming
5. **Profile**: Use platform profiling tools to find bottlenecks

## Next Steps

After integration:
1. Run `./scripts/verify.sh` to test native-core
2. Test frame processor in Diagnostics screen
3. Measure latency (target: ≤150ms @ 720p/30fps)
4. Optimize hot paths if needed
5. Add E2E tests for camera → naming pipeline

## References

- [VisionCamera Frame Processor Plugins](https://react-native-vision-camera.com/docs/guides/frame-processors-plugins-overview)
- [JSI (JavaScript Interface)](https://reactnative.dev/docs/the-new-architecture/pillars-turbomodules)
- [React Native C++ Integration](https://reactnative.dev/docs/native-modules-android#c-java-integration)
