# Color Assist

Privacy-preserving, on-device color vision assistance for smart glasses and mobile devices.

## Overview

Color Assist is a real-time color naming and enhancement application designed for users with color vision deficiency (CVD). All processing happens on-device using advanced color science algorithms to provide:

- **Real-time color naming** using CIELAB + ΔE2000 for perceptual accuracy
- **CVD simulation** (Brettel'97 dichromacy; Machado'09 anomalous trichromacy)
- **Daltonization** with temporal smoothing to enhance color separation without flicker
- **Privacy-first**: No frames leave your device
- **Low latency**: ≤150ms end-to-end at 720p/30fps

### Target Platforms

- **Primary**: Ray-Ban Meta Smart Glasses with HUD display
- **Fallback**: Any smartphone with camera (TTS audio output)
- iOS 14+ and Android 8+

## Features

### 🎯 Color Naming
- Perceptual color matching using CIEDE2000 (ΔE₀₀)
- 16-color palette optimized for common objects
- Uncertainty detection when colors are ambiguous
- HUD tag display or TTS announcement

### 👓 CVD Simulation
- **Dichromacy**: Protanopia, Deuteranopia, Tritanopia (Brettel 1997)
- **Anomalous Trichromacy**: Severity slider 0-100% (Machado 2009)
- Real-time full-frame preview
- Educational tool for designers and developers

### ✨ Enhancement (Daltonization)
- LMS-space color correction
- Luminance preservation
- Temporal smoothing (EMA, ~0.7s window) to prevent flicker
- Adjustable strength 0-100%

### 🔬 Diagnostics
- Real-time FPS and latency monitoring
- 95th percentile latency tracking (acceptance: ≤150ms)
- Device information
- Export metrics for analysis

## Architecture

```
┌─────────────────────────────────────────────────────┐
│                   React Native App                   │
│  (Camera, Calibration, Settings, Diagnostics UI)     │
└─────────────────┬───────────────────────────────────┘
                  │
         ┌────────▼────────┐
         │ VisionCamera    │
         │ Frame Processor │
         │     (JSI)       │
         └────────┬────────┘
                  │
    ┌─────────────▼─────────────┐
    │   C++ Native Core Engine   │
    ├───────────────────────────┤
    │ • sRGB ↔ XYZ ↔ LAB        │
    │ • ΔE2000 calculation      │
    │ • CVD simulation          │
    │ • Daltonization           │
    │ • Temporal smoothing      │
    │ • Color naming            │
    └───────────────────────────┘
```

### Key Components

**Native Core (C++)**: `packages/native-core/`
- Color space conversions (sRGB, XYZ, LAB, LMS)
- CIEDE2000 implementation with literature test vectors
- CVD simulation algorithms
- Daltonization with luminance preservation
- Temporal smoothing (EMA)
- Unit tests with golden data

**React Native App**: `packages/app/`
- Camera screen with reticle overlay
- Frame processor integration (JSI)
- State management (AsyncStorage)
- Navigation and UI components

## Getting Started

### Prerequisites

- Node.js 18+ and npm/yarn
- CMake 3.18+ and Ninja
- For iOS: Xcode 14+, CocoaPods
- For Android: Android Studio, NDK 25+

### Installation

```bash
# Clone the repository
git clone https://github.com/yourusername/color-assist.git
cd color-assist

# Install JavaScript dependencies
cd packages/app
yarn install  # or npm install

# Build native core
cmake -S ../native-core -B ../native-core/build -G Ninja
cmake --build ../native-core/build --config Release

# Run tests
../native-core/build/tests/native_core_tests

# iOS: Install pods
cd ios
pod install
cd ..

# Run the app
yarn ios      # or yarn android
```

### Quick Start (Development)

```bash
# Terminal 1: Start Metro bundler
cd packages/app
yarn start

# Terminal 2: Run on device
yarn ios          # or yarn android

# Run native tests
./scripts/verify.sh
```

## Usage

### Basic Operation

1. **Launch** the app and grant camera permissions
2. **Point** the reticle at any object
3. **Read** the color name displayed below the reticle (or listen to TTS)
4. **Toggle** modes: Name, Simulate, or Enhance

### Calibration

Navigate to **Calibration** to:
1. Complete mini Ishihara test (3-5 plates)
2. Perform line arrangement check
3. Save your CVD profile (type + severity)

Your profile is stored locally and used to customize simulation/enhancement.

### Settings

Adjust:
- **Output**: HUD or TTS preference
- **Performance**: Resolution (720p/1080p), frame rate (30/60fps)
- **Color Naming**: Show ΔE, uncertainty threshold
- **Enhancement**: Daltonization strength, temporal smoothing window
- **Accessibility**: Text size, high contrast UI, haptic feedback

## Performance

### Targets (Acceptance Criteria)

| Metric | Target | Measured |
|--------|--------|----------|
| Latency (95th %ile) | ≤150 ms | Check Diagnostics |
| Frame Rate | 30 fps | 720p on mid-range devices |
| Accuracy | ≥95% | Color naming on test patches |

### Optimization

- **ROI Processing**: Only 64×64px under reticle for color naming
- **Precomputed Palette**: LAB coordinates stored for fast ΔE lookup
- **SIMD/NEON**: Enabled where supported for hot loops
- **Zero-Copy**: Frame processor uses JSI for minimal overhead

## Testing

### Unit Tests (C++)

```bash
cd packages/native-core/build
./tests/native_core_tests
```

Tests include:
- Color conversion round-trips
- ΔE2000 with known test pairs from literature
- CVD simulation correctness
- Daltonization luminance preservation

### Integration Tests (React Native)

```bash
cd packages/app
yarn test
```

## Algorithm References

- **CIEDE2000**: Sharma, G., Wu, W., & Dalal, E. N. (2005). *The CIEDE2000 color-difference formula*
- **Brettel Simulation**: Brettel, H., Viénot, F., & Mollon, J. D. (1997). *Computerized simulation of color appearance for dichromats*
- **Machado Simulation**: Machado, G. M., Oliveira, M. M., & Fernandes, L. A. (2009). *A physiologically-based model for simulation of color vision deficiency*

See `docs/adr/` for architectural decisions and `specs/algos.md` for implementation details.

## Privacy & Security

✅ **All processing on-device**  
✅ **No frames uploaded to servers**  
✅ **Calibration data stored locally only**  
✅ **No analytics or tracking**  
✅ **Camera permission requested explicitly**

## Roadmap

### v0.1 (Current)
- [x] Core color naming
- [x] CVD simulation (Brettel + Machado)
- [x] Basic daltonization
- [x] Temporal smoothing
- [x] Diagnostics

### v0.2 (Planned)
- [ ] Full Ishihara calibration suite
- [ ] Advanced daltonization algorithms
- [ ] Object tracking for stable naming
- [ ] Offline usage statistics

### v1.0 (Future)
- [ ] Meta Ray-Ban SDK integration (HUD)
- [ ] Multi-language support (i18n)
- [ ] Custom color palettes
- [ ] Accessibility certifications

## Contributing

Contributions are welcome! Please:

1. Follow conventional commit messages
2. Add tests for new features
3. Update `plans/` if changing architecture
4. Ensure latency stays ≤150ms (run Diagnostics)

See `CLAUDE.md` for development workflow and quality gates.

## License

MIT License - see LICENSE file for details.

## Acknowledgments

- Color science algorithms from peer-reviewed literature
- React Native Vision Camera team
- Color vision deficiency research community

## Support

For issues, questions, or feature requests:
- GitHub Issues: [your-repo/issues]
- Email: support@example.com

---

**Built with privacy, performance, and accessibility in mind.** 🎨👓
