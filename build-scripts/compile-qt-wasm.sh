#!/bin/bash
set -e
cd "$(dirname "$0")/.."

QT_WASM="$HOME/Qt/6.12.0/wasm_singlethread"
# Use the Emscripten the Qt WASM kit was built with, which the kit records, since another version won't link
EMSDK_VERSION=$(sed -n 's/^QT_EMCC_VERSION = \([0-9.]*\).*/\1/p' "$QT_WASM/mkspecs/qconfig.pri")
[ -n "$EMSDK_VERSION" ] || { echo "No QT_EMCC_VERSION in $QT_WASM/mkspecs/qconfig.pri" >&2; exit 1; }
EMSDK_DIR="$HOME/emsdk"
[ -d "$EMSDK_DIR" ] || git clone --depth 1 --branch "$EMSDK_VERSION" https://github.com/emscripten-core/emsdk.git "$EMSDK_DIR"
# An emsdk checkout older than this version doesn't list it, so move the checkout to the version's tag
grep -qF "\"$EMSDK_VERSION\":" "$EMSDK_DIR/emscripten-releases-tags.json" ||
    { git -C "$EMSDK_DIR" fetch -q origin tag "$EMSDK_VERSION" && git -C "$EMSDK_DIR" checkout -q "$EMSDK_VERSION"; }
"$EMSDK_DIR/emsdk" install "$EMSDK_VERSION"
"$EMSDK_DIR/emsdk" activate "$EMSDK_VERSION" > /dev/null
EMSDK_QUIET=1 source "$EMSDK_DIR/emsdk_env.sh"

# Start from an empty build dir, since one configured for another Qt kit keeps using that kit
rm -rf NERODevelopment/build-wasm
"$QT_WASM/bin/qt-cmake" -S NERODevelopment -B NERODevelopment/build-wasm -GNinja \
    -DCMAKE_BUILD_TYPE=Release -DEMSDK_DIR="$EMSDK_DIR"
cmake --build NERODevelopment/build-wasm
