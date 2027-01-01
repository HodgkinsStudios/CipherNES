#!/usr/bin/env bash
# Build a fixture around the unchanged desktop/App implementation and drive the
# actual event loop with SDL events. No benchmark code is linked into CipherNES.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT
python3 "$root/tests/tas_movie_fixtures.py" "$work/fixtures"
objects="${CIPHERNES_TEST_OBJECTS:-$root/build/ubuntu/obj/core}"
"${CXX:-g++}" -std=c++17 -O2 -DNDEBUG -DCIPHERNES_LAB_NTSC_CLOCK -w \
  -I"$root/CipherNES_Core" -I"$root/CipherNES_Ubuntu" "$root/tests/tas_studio_idle.cpp" \
  "$root"/CipherNES_Ubuntu/{tas_session,tas_cache,tas_cli,tas_io,tas_movie,zip_rom_loader}.cpp \
  "$objects"/*.o -ldl -pthread -o "$work/check"
for n in 1 2 3; do
  modes=(home short million); [[ $n == 2 ]] && modes=(million short home)
  for mode in "${modes[@]}"; do
    mkdir "$work/$n-$mode"
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy CIPHERNES_RUNTIME_DIR="$work/$n-$mode" \
      "$work/check" "$work/fixtures/movie.nes" "$mode"
  done
done

