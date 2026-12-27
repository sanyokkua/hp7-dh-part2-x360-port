#!/bin/bash
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 sanyokkua and contributors
# The reader of the level files (levels_test.cpp).   games/hp7b/tests/levels_test.sh <build folder> [<level file>...]
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; engine="$here/../../../engine/x360"; out="${1:?usage: levels_test.sh <build folder> [<level file>...]}"; mkdir -p "$out"; shift
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined -Wall -mmacosx-version-min=15.0 -I"$engine" "$here/levels_test.cpp" "$engine"/gpu/{disc_shaders,ucode}.cpp -lz -o "$out/levels_test"
"$out/levels_test" "$@"
