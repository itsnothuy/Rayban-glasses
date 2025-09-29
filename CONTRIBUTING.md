# Contributing to Color Assist

Thank you for your interest in contributing to Color Assist! This document provides guidelines and instructions for contributing.

## Code of Conduct

- Be respectful and inclusive
- Focus on constructive feedback
- Prioritize user privacy and accessibility
- Follow the project's technical standards

## Development Workflow

### 1. Setup

```bash
git clone https://github.com/yourusername/color-assist.git
cd color-assist

# Install dependencies
cd packages/app
yarn install

# Build and test native core
cd ../native-core
cmake -S . -B build -G Ninja
cmake --build build --config Release
./build/tests/native_core_tests
```

### 2. Branch Strategy

- `main`: Stable releases only
- `develop`: Integration branch
- `feature/*`: New features
- `fix/*`: Bug fixes
- `docs/*`: Documentation updates

### 3. Making Changes

1. **Create a branch**:
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Follow the workflow** (from CLAUDE.md):
   - Explore codebase first
   - Update plans in `plans/` if architecture changes
   - Write code
   - Add tests
   - Verify latency requirements

3. **Commit with conventional commits**:
   ```
   feat: add Ishihara calibration test
   fix: correct deltaE2000 calculation near neutrals
   docs: update README with new features
   test: add CVD simulation golden images
   perf: optimize LAB conversion with SIMD
   ```

## Quality Gates

### Must Pass Before Merge

1. **Tests**: All unit tests pass
   ```bash
   cd packages/native-core/build
   ./tests/native_core_tests
   ```

2. **Latency**: 95th percentile ≤150ms at 720p/30fps
   - Test in Diagnostics screen
   - On mid-range Android device (Pixel 7a or equivalent)

3. **Code Review**: At least one approval

4. **Documentation**: Update relevant docs in `plans/` or `docs/adr/`

### Code Style

**C++**:
- Follow Google C++ Style Guide
- Use modern C++17 features
- Prefer `constexpr` and `const` where appropriate
- Comment complex algorithms with references

**TypeScript/JavaScript**:
- ESLint configuration in `.eslintrc.js`
- Prettier for formatting
- Clear function and variable names
- Document props interfaces

## Architecture Guidelines

### When to Update Plans

Update `plans/overview.md` or specific page plans when:
- Adding new screens or major features
- Changing data flow or state management
- Modifying performance characteristics
- Altering privacy/security model

### When to Create ADRs

Create a new ADR in `docs/adr/` when:
- Choosing between significant technical alternatives
- Making decisions with long-term implications
- Adopting new libraries or algorithms

ADR template:
```markdown
# ADR XXXX – Title

**Status:** Proposed | Accepted | Superseded  
**Context:** Why we need to make this decision  
**Decision:** What we decided to do  
**Consequences:** Trade-offs and implications  
**References:** Papers, docs, or prior art
```

## Testing Guidelines

### Unit Tests (C++)

Add tests in `packages/native-core/tests/`:
- Use the simple test framework in `test_main.cpp`
- Include golden data for algorithms
- Test edge cases (black, white, saturated colors)
- Verify round-trip conversions

Example:
```cpp
void runMyFeatureTests() {
    std::cout << "Running MyFeature Tests...\n";
    
    // Test case
    {
        ColorRGB input(0.5f, 0.3f, 0.2f);
        ColorRGB output = myFunction(input);
        
        if (nearEqual(output, expectedOutput)) {
            g_testResults.push_back({"MyFeature basic", true, ""});
        } else {
            g_testResults.push_back({"MyFeature basic", false, "Details"});
        }
    }
}
```

### Integration Tests (React Native)

Test user flows:
- Camera → color naming → TTS
- Calibration → profile save → simulation updates
- Settings changes reflect in camera behavior

## Performance Optimization

### Profiling

**iOS**: Xcode Instruments (Time Profiler)
```bash
# Build for profiling
xcodebuild -workspace ios/ColorAssist.xcworkspace \
  -scheme ColorAssist -configuration Release \
  -destination 'platform=iOS,name=Your iPhone'
```

**Android**: Android Studio Profiler
```bash
# Enable profiling in build.gradle
android {
    buildTypes {
        release {
            debuggable true
            minifyEnabled false
        }
    }
}
```

### Common Bottlenecks

1. **Color conversions**: Use SIMD (NEON/SSE)
2. **ΔE2000 loops**: Unroll or vectorize
3. **Frame buffer copies**: Zero-copy where possible
4. **JS↔Native bridge**: Minimize calls, batch data

### Benchmarking

Add microbenchmarks in `packages/native-core/tests/bench.cpp`:
```cpp
void benchmarkDeltaE2000() {
    ColorLAB lab1(50, 0, 0);
    ColorLAB lab2(55, 5, -5);
    
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; ++i) {
        DeltaE2000::calculate(lab1, lab2);
    }
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "ΔE2000: " << (duration.count() / 100000.0) << " μs per call\n";
}
```

## Documentation

### Code Comments

- **Public APIs**: Full JSDoc/Doxygen
- **Algorithms**: Reference papers and explain non-obvious steps
- **Complex logic**: Inline comments for maintainability

### User-Facing Docs

Update `README.md` when:
- Adding features visible to end users
- Changing installation or usage steps
- Updating system requirements

## Privacy & Security

### Rules

1. **No network calls** in frame processing pipeline
2. **Local storage only** for calibration data
3. **Clear permissions** requests with explanations
4. **Audit dependencies** for tracking/analytics

### Checklist

- [ ] No frames uploaded
- [ ] No PII collected
- [ ] Permissions justified in UI
- [ ] Audit trail for data access

## Pull Request Process

1. **Create PR** against `develop` branch
2. **Fill out template**:
   - What: Brief description
   - Why: Problem being solved
   - How: Technical approach
   - Testing: How you verified it works
   - Screenshots: For UI changes

3. **CI must pass**:
   - Native core tests
   - Linting
   - Build succeeds for iOS and Android

4. **Address review comments**

5. **Squash and merge** when approved

## Getting Help

- **Technical questions**: Open a Discussion
- **Bugs**: File an Issue with reproduction steps
- **Feature ideas**: Open an Issue with use case
- **Real-time chat**: [Discord/Slack link]

## Recognition

Contributors are recognized in:
- CONTRIBUTORS.md file
- Release notes for significant features
- Special thanks in README for major contributions

Thank you for helping make Color Assist better! 🎨✨
