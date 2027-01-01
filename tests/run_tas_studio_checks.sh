#!/usr/bin/env bash
# Supplemental portable native/SDL Studio gates. Uses only generated fixtures.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
exe="$(realpath "${1:-$root/build/ubuntu/bin/CipherNES}")"
objects="${CIPHERNES_TEST_OBJECTS:-$root/build/ubuntu/obj/core}"
extra=();if [[ -d "$(dirname "$objects")/milogb" ]];then extra+=("$(dirname "$objects")"/milogb/*.o);fi
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT
python3 "$root/tests/tas_movie_fixtures.py" "$work/fixtures"
python3 "$root/tests/tas_studio_process.py" "$exe" "$work/fixtures"
for test in session cache; do
  mkdir "$work/$test"
  "${CXX:-g++}" -std=c++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -I"$root/CipherNES_Core" -I"$root/CipherNES_Ubuntu" \
    "$root/tests/tas_studio_$test.cpp" "$root"/CipherNES_Ubuntu/{tas_session,tas_cache,tas_io,tas_movie,zip_rom_loader}.cpp \
    "$objects"/*.o "${extra[@]}" -ldl -pthread -o "$work/$test/check"
  (cd "$work/$test"; ./check "$work/fixtures$([[ "$test" == cache ]] && printf '/movie.nes' || :)")
done
# Adjacent-frame cache must agree with independently advanced state and pixels.
"${CXX:-g++}" -std=c++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -I"$root/CipherNES_Core" -I"$root/CipherNES_Ubuntu" \
  "$root/tests/tas_simple_neighbors.cpp" "$root"/CipherNES_Ubuntu/{tas_session,tas_cache,tas_io,tas_movie,zip_rom_loader}.cpp \
  "$objects"/*.o "${extra[@]}" -ldl -pthread -o "$work/neighbors"
(cd "$work"; ./neighbors "$work/fixtures/movie.nes")
mkdir "$work/studio"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 \
 CIPHERNES_RUNTIME_DIR="$work/studio" "$exe" --tas-studio-test "$work/fixtures/movie.nes" "$work/studio.png"

