#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"${CXX:-g++}" -std=gnu++11 -O2 -UNDEBUG -I CipherNES_Core tests/mmc1_startup_test.cpp CipherNES_Core/Mappers/Mapper001.cpp -o "$work/mmc1_startup_test"
"$work/mmc1_startup_test"
