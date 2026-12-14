#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
python3 tools/gen_native_tables.py build
${CC:-cc} -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
    -Ibuild -Ivendor/pendel/src/dsp -Ifirmware/pocket-fx-vibe \
    vendor/pendel/src/dsp/*.c build/pd_tables.c firmware/pocket-fx-vibe/engine.c tests/test_engine.c \
    -o build/test_engine -lm
build/test_engine

# Test original tempo acquisition and rejection with causal generated fixtures.
${CC:-cc} -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
 -Ifirmware/pocket-fx-vibe firmware/pocket-fx-vibe/tempo.c tests/test_tempo.c -o build/test_tempo -lm
build/test_tempo

# Test original full-control DSP and full preset/sequence data.
${CC:-cc} -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
 -Ifirmware/pocket-fx-vibe firmware/pocket-fx-vibe/sequence.c firmware/pocket-fx-vibe/full_dsp.c tests/test_parity.c -o build/test_parity -lm
build/test_parity
