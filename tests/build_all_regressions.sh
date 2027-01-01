#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
CIPHERNES_LTO=0 ./build_ubuntu.sh
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
for src in tests/*_test.cpp; do
  name="$(basename "$src" .cpp)"
  case "$name" in
    catalogued_waixing_ps2_test|ffe_archival_mislabeled_mmc1_test|mmc1_archival_snrom_profile_test|uxrom_archival_physical_windows_test) echo "External original cartridge fixture required: $name"; continue;;
    game_genie_boot_test|mapper198_waixing_f_test|vs_xevious_protection_test) echo "Not in scoped release regression: $name"; continue;;
  esac
  mkdir "$work/$name"
  objects=()
  if [[ -d build/ubuntu/obj/milogb ]]; then objects+=(build/ubuntu/obj/milogb/*.o); fi
  for object in build/ubuntu/obj/core/*.o; do
    if [[ "$object" == */ciphernes_core.o ]] && grep -q '#include "ciphernes_core.cpp"' "$src"; then continue; fi
    objects+=("$object")
  done
  "${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core "$src" "${objects[@]}" -lz -o "$work/$name/run"
  (cd "$work/$name"; ./run)
done
# Additional ROM-free hardware probes qualified at CP185.
for src in tests/accuracy/{cp165_apu_pulse_sweep_mute_probe,cp165_mapper078_board_probe,cp165_mmc3_irq_source_isolation_probe,cp166_mmc1a_wiring_probe,cp167_mapper240_board_probe,cp167_vs_mmc1_board_probe,nrom8_geometry_regression}.cpp; do
  name="$(basename "$src" .cpp)"
  mkdir "$work/$name"
  objects=()
  if [[ -d build/ubuntu/obj/milogb ]]; then objects+=(build/ubuntu/obj/milogb/*.o); fi
  for object in build/ubuntu/obj/core/*.o; do
    if [[ "$object" == */ciphernes_core.o ]] && grep -q '#include "ciphernes_core.cpp"' "$src"; then continue; fi
    objects+=("$object")
  done
  "${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core "$src" "${objects[@]}" -lz -o "$work/$name/run"
  (cd "$work/$name"; ./run)
done
