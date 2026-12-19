#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
CIPHERNES_LTO=0 ./build_ubuntu.sh
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
for src in tests/*_test.cpp; do
  name="$(basename "$src" .cpp)"
  mkdir "$work/$name"
  "${CXX:-g++}" -std=gnu++17 -O2 -UNDEBUG -I CipherNES_Core "$src" build/ubuntu/obj/core/*.o -o "$work/$name/run"
  (cd "$work/$name"; ./run)
done
# Additional ROM-free hardware probes qualified at CP185.
for src in tests/accuracy/{cp165_apu_pulse_sweep_mute_probe,cp165_mapper078_board_probe,cp165_mmc3_irq_source_isolation_probe,cp166_mmc1a_wiring_probe,cp167_mapper240_board_probe,cp167_vs_mmc1_board_probe}.cpp; do
  name="$(basename "$src" .cpp)"
  mkdir "$work/$name"
  objects=()
  for object in build/ubuntu/obj/core/*.o; do
    if [[ "$object" == */ciphernes_core.o ]] && grep -q '#include "ciphernes_core.cpp"' "$src"; then continue; fi
    objects+=("$object")
  done
  "${CXX:-g++}" -std=gnu++17 -O2 -UNDEBUG -I CipherNES_Core "$src" "${objects[@]}" -o "$work/$name/run"
  (cd "$work/$name"; ./run)
done
