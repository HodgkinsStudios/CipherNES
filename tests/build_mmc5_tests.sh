#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
CIPHERNES_LTO=0 CIPHERNES_JOBS="${CIPHERNES_JOBS:-4}" bash build_ubuntu.sh
for name in mmc5_wram_test mmc5_raster_test mmc5_bus_test mmc5_precision_test mmc5_reset_peek_test mmc5_timer_test; do
  "${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core "tests/$name.cpp" build/ubuntu/obj/core/*.o -lz -pthread -o "build/ubuntu/$name"
done
exe="$PWD/build/ubuntu/mmc5_wram_test"
bus_exe="$PWD/build/ubuntu/mmc5_bus_test"
reset_exe="$PWD/build/ubuntu/mmc5_reset_peek_test"
timer_exe="$PWD/build/ubuntu/mmc5_timer_test"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
(cd "$work"; mkdir Saves; "$exe")
"$PWD/build/ubuntu/mmc5_raster_test"

(cd "$work"; "$bus_exe")

"$PWD/build/ubuntu/mmc5_precision_test"

(cd "$work"; "$reset_exe")
(cd "$work"; "$timer_exe")
