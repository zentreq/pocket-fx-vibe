#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
ROOT="$PWD"
SDK_PIN=af3ca4e2d4ee30ed088253c0dd60cf5ebf12d324
SDK="$ROOT/.deps/vibe-sdk"
mkdir -p "$ROOT/.deps"
if [ ! -d "$SDK/.git" ]; then
    git init "$SDK"
    git -C "$SDK" remote add origin https://github.com/Vibe-FM-SDK/vibe-fm-sdk.git
    git -C "$SDK" sparse-checkout init --no-cone
    printf '/sdk/\n/tools/build.sh\n/tools/vibe-check.mjs\n/tools/wasmtest.mjs\n/tools/media-host.mjs\n' > "$SDK/.git/info/sparse-checkout"
    git -C "$SDK" fetch --depth 1 origin "$SDK_PIN"
    git -C "$SDK" checkout --detach FETCH_HEAD
fi
test "$(git -C "$SDK" rev-parse HEAD)" = "$SDK_PIN"
git -C "$SDK" diff --quiet HEAD -- sdk tools
DIR="$SDK/pocket-fx-vibe"
mkdir -p "$DIR"
cp firmware/pocket-fx-vibe/*.c firmware/pocket-fx-vibe/*.h firmware/pocket-fx-vibe/firmware.json "$DIR/"
cp vendor/pendel/src/dsp/*.[ch] "$DIR/"
python3 tools/gen_native_tables.py "$DIR"
sh "$SDK/tools/build.sh" "$DIR"
node "$SDK/tools/vibe-check.mjs" "$SDK/build/pocket-fx-vibe.wasm" --manifest "$DIR/firmware.json"
node tools/test_wasm.mjs "$SDK/build/pocket-fx-vibe.wasm"
mkdir -p "$ROOT/build/ui"
node "$SDK/tools/wasmtest.mjs" "$SDK/build/pocket-fx-vibe.wasm" "$ROOT/tests/ui-preview.json" "$ROOT/build/ui" 48000
mkdir -p dist
cp "$ROOT/build/ui/"*.png dist/
cp "$SDK/build/pocket-fx-vibe.wasm" "$SDK/build/pocket-fx-vibe.json" "$SDK/build/pocket-fx-vibe.zip" dist/
cp LICENSE dist/LICENSE
cp -R licenses dist/
cp docs/SOURCE_PROVENANCE.md dist/
git rev-parse HEAD > dist/SOURCE_COMMIT.txt
(cd dist && if command -v sha256sum >/dev/null 2>&1; then
    sha256sum pocket-fx-vibe.wasm pocket-fx-vibe.json pocket-fx-vibe.zip
else
    shasum -a 256 pocket-fx-vibe.wasm pocket-fx-vibe.json pocket-fx-vibe.zip
fi > SHA256SUMS)
