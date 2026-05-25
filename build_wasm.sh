#!/usr/bin/env bash
# build_wasm.sh — one-shot WASM build using Emscripten
# Run this from the FlappyBirdWASM/ directory.

set -e

# ── 1. Activate Emscripten (adjust path if yours differs) ──────────────────
#    Common locations:
#      ~/emsdk/emsdk_env.sh          (manual install)
#      /usr/local/emsdk/emsdk_env.sh (some Linux distros)
EMSDK_ENV="${EMSDK_ENV:-$HOME/emsdk/emsdk_env.sh}"

if [ -f "$EMSDK_ENV" ]; then
    source "$EMSDK_ENV"
else
    echo "⚠️  Emscripten not found at $EMSDK_ENV"
    echo "   Install it from https://emscripten.org/docs/getting_started/downloads.html"
    echo "   Then re-run:  EMSDK_ENV=/path/to/emsdk_env.sh ./build_wasm.sh"
    exit 1
fi

# ── 2. Create build directory ──────────────────────────────────────────────
BUILD_DIR="build_wasm"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# ── 3. Configure with Emscripten's CMake toolchain ─────────────────────────
emcmake cmake .. \
    -DCMAKE_BUILD_TYPE=Release

# ── 4. Build ───────────────────────────────────────────────────────────────
emmake make -j"$(nproc 2>/dev/null || echo 4)"

echo ""
echo "✅  Build complete!  Output files:"
ls -lh FlappyBird.html FlappyBird.js FlappyBird.wasm 2>/dev/null

echo ""
echo "▶  To play locally run:"
echo "     python3 -m http.server 8080"
echo "   then open http://localhost:8080/build_wasm/FlappyBird.html"
