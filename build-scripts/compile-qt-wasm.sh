#!/bin/bash
set -e
cd "$(dirname "$0")/.."

# Emscripten must match the version the Qt 6.12.0 WASM kit was built with
EMSDK_DIR="$HOME/emsdk"
[ -d "$EMSDK_DIR" ] || git clone --depth 1 --branch 5.0.5 https://github.com/emscripten-core/emsdk.git "$EMSDK_DIR"
# An emsdk checkout older than this version doesn't list it, so move the checkout to the version's tag
grep -qF '"5.0.5":' "$EMSDK_DIR/emscripten-releases-tags.json" ||
    { git -C "$EMSDK_DIR" fetch -q origin tag 5.0.5 && git -C "$EMSDK_DIR" checkout -q 5.0.5; }
"$EMSDK_DIR/emsdk" install 5.0.5
"$EMSDK_DIR/emsdk" activate 5.0.5 > /dev/null
EMSDK_QUIET=1 source "$EMSDK_DIR/emsdk_env.sh"

# Start from an empty build dir, since one configured for another Qt kit keeps using that kit
rm -rf NERODevelopment/build-wasm
"$HOME/Qt/6.12.0/wasm_singlethread/bin/qt-cmake" -S NERODevelopment -B NERODevelopment/build-wasm -GNinja \
    -DCMAKE_BUILD_TYPE=Release -DEMSDK_DIR="$EMSDK_DIR"
cmake --build NERODevelopment/build-wasm
