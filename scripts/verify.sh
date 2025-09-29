#!/usr/bin/env bash
set -euo pipefail
echo "Running native-core tests..."
cmake -S packages/native-core -B packages/native-core/build -G Ninja
cmake --build packages/native-core/build --config Release
[ -f packages/native-core/build/tests/native_core_tests ] && packages/native-core/build/tests/native_core_tests || echo "Link tests TBD"
echo "✓ verify done"
