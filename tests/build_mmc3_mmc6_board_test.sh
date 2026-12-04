#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root="$PWD"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
export CXX="${CXX:-g++}" root work
mkdir -p "$work/obj"
printf '%s\n' CipherNES_Core/*.cpp CipherNES_Core/Mappers/*.cpp | xargs -P "${CIPHERNES_JOBS:-4}" -I{} bash -c '"$CXX" -std=gnu++11 -O2 -I "$root/CipherNES_Core" -c "$root/$1" -o "$work/obj/$(basename "$1" .cpp).o"' _ {}
"$CXX" -std=gnu++11 -O2 -UNDEBUG -I CipherNES_Core tests/mmc3_mmc6_board_test.cpp "$work"/obj/*.o -o "$work/mmc3_mmc6_board_test"
(cd "$work"; ./mmc3_mmc6_board_test)
