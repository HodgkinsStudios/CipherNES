#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
# Reuse the official non-LTO build to compile every core translation unit.
CIPHERNES_LTO=0 ./build_ubuntu.sh
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
"${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core tests/zapper_test.cpp build/ubuntu/obj/core/*.o -o "$work/zapper_test"
(cd "$work"; ./zapper_test)
