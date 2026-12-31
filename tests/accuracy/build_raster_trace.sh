#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
# Requires fresh production objects from CIPHERNES_LTO=0 ./build_ubuntu.sh.
out="${1:?absolute output directory required}"
mkdir -p "$out"; out="$(realpath "$out")"
objects=()
for src in bus.cpp cartridge.cpp ppu2C02.cpp Mappers/Mapper009.cpp Mappers/Mapper010.cpp Mappers/Mapper028.cpp; do
  obj="${src//\//_}"; obj="${obj%.cpp}.o"
  "${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -DNDEBUG -DCIPHERNES_DIAGNOSTIC_TRACE -I CipherNES_Core -c "CipherNES_Core/$src" -o "$out/$obj"
  objects+=("$out/$obj")
done
for obj in build/ubuntu/obj/core/*.o; do
  case "$(basename "$obj")" in bus.o|cartridge.o|ppu2C02.o|Mappers_Mapper009.o|Mappers_Mapper010.o|Mappers_Mapper028.o) ;; *) objects+=("$obj");; esac
done
"${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -DCIPHERNES_DIAGNOSTIC_TRACE -I CipherNES_Core tests/accuracy/raster_trace.cpp "${objects[@]}" -o "$out/raster_trace"
