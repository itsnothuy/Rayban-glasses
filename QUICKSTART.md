# Quick Start Guide

Get Color Assist up and running in 5 minutes!

## Prerequisites

- **Node.js** 18+ ([Download](https://nodejs.org/))
- **Yarn** or npm
- **CMake** 3.18+ ([Download](https://cmake.org/download/))
- **Ninja** build system
- **iOS**: macOS with Xcode 14+
- **Android**: Android Studio with NDK 25+

## 5-Minute Setup

### 1. Clone & Install

```bash
git clone https://github.com/yourusername/color-assist.git
cd color-assist/packages/app
yarn install
```

### 2. Build Native Core

```bash
# Navigate to native-core
cd ../native-core

# Configure with CMake
cmake -S . -B build -G Ninja

# Build (Release mode for best performance)
cmake --build build --config Release

# Run tests to verify
build/tests/native_core_tests
```

Expected output:
```
Running ColorAssist Native Core Tests...
[PASS] sRGB<->Linear round trip
[PASS] White LAB conversion
...
Tests passed: 25
Tests failed: 0
```

### 3. Run the App

#### iOS

```bash
cd ../app/ios
pod install
cd ..
yarn ios
```

#### Android

```bash
cd ../app
yarn android
```

## First Launch

1. **Grant camera permission** when prompted
2. **Point at any object** - you'll see the reticle
3. **Read the color name** displayed below the reticle
4. **Try different modes**:
   - **Name**: Real-time color identification
   - **Simulate**: See how colors appear with CVD
   - **Enhance**: Apply daltonization

## Quick Tour

### Camera Screen
- Central reticle shows where you're sampling
- Color name appears below with confidence
- Mode toggles at bottom (Name/Simulate/Enhance)

### Calibration
- Navigate via menu → Calibration
- Complete quick tests to determine your CVD type
- Profile saved locally for personalized experience

### Settings
- Configure HUD/TTS output
- Adjust performance (resolution, FPS)
- Customize color naming sensitivity
- Set daltonization strength

### Diagnostics
- Real-time FPS and latency metrics
- Check if meeting ≤150ms target at 95th percentile
- Device and camera information

## Troubleshooting

### "No camera device found"
- **Check permissions** in Settings → Privacy → Camera
- Try restarting the app

### Build errors on iOS
```bash
# Clean and reinstall pods
cd ios
rm -rf Pods Podfile.lock
pod install
cd ..
```

### Build errors on Android
```bash
# Clean build
cd android
./gradlew clean
cd ..
```

### Native tests fail
```bash
# Rebuild in Debug mode for better error messages
cd ../native-core
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
build/tests/native_core_tests
```

### High latency (>150ms)
- Check you're in **Release** build mode
- Try lowering resolution in Settings (720p)
- Check Diagnostics screen for specific metrics
- Profile with Xcode Instruments / Android Studio Profiler

## Next Steps

### For Users
- Complete calibration for personalized experience
- Explore simulation modes to understand CVD
- Adjust settings for optimal performance on your device

### For Developers
- Read [CONTRIBUTING.md](CONTRIBUTING.md) for development workflow
- Check [NATIVE_INTEGRATION.md](packages/app/NATIVE_INTEGRATION.md) for JSI plugin details
- Review [plans/overview.md](plans/overview.md) for architecture

### For Researchers
- See `docs/adr/` for algorithm decisions
- Reference `specs/algos.md` for implementation details
- Check `packages/native-core/tests/data/` for test vectors

## Performance Validation

Run the verification script:

```bash
./scripts/verify.sh
```

This will:
1. Build native-core in Release mode
2. Run all unit tests
3. Verify ΔE2000 against literature values
4. Check CVD simulation correctness

## Key Files

- `CLAUDE.md` - Development workflow and quality gates
- `README.md` - Full documentation
- `plans/overview.md` - Architecture and design
- `docs/adr/` - Architecture decision records
- `specs/acceptance.md` - What "done" looks like

## Getting Help

- **Issues**: Check [existing issues](https://github.com/yourusername/color-assist/issues)
- **Discussions**: Ask questions in [Discussions](https://github.com/yourusername/color-assist/discussions)
- **Email**: support@example.com

## Success Checklist

- [ ] Native tests pass (all green)
- [ ] App launches successfully
- [ ] Camera permissions granted
- [ ] Color naming works in real-time
- [ ] Latency ≤150ms (check Diagnostics)
- [ ] All three modes functional (Name/Simulate/Enhance)

If you checked all boxes - congratulations! 🎉 You're ready to use or contribute to Color Assist.

---

**Pro tip**: Use the Diagnostics screen to verify the app meets the ≤150ms latency requirement on your device. This is critical for a smooth user experience!
