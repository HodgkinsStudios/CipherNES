#!/usr/bin/env bash
# Requires two original, locally supplied firmware files. No network retrieval.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
if [[ $# -ne 2 ]]; then echo 'usage: tests/run_demoboy_checks.sh firmware-a.nes firmware-b.nes' >&2;exit 2;fi
a="$(realpath "$1")";b="$(realpath "$2")"
objects="$root/build/ubuntu/obj"
exe="$root/build/ubuntu/bin/CipherNES"
[[ -x "$exe" && -d "$objects/milogb" ]] || { echo 'Build the embedded Linux x86-64 backend first.' >&2;exit 2; }
work="$(mktemp -d)";trap 'rm -rf "$work"' EXIT
for test in demoboy_session_probe demoboy_battery_timer_probe demoboy_bridge_probe;do
  "${CXX:-g++}" -std=gnu++17 -O2 -DCIPHERNES_LAB_NTSC_CLOCK -DCIPHERNES_EMBED_MILOGB \
    "$root/tests/$test.cpp" "$objects"/core/*.o "$objects"/milogb/*.o \
    -Wl,-z,noexecstack -ldl -pthread -o "$work/$test"
done
"$work/demoboy_session_probe" "$a"
"$work/demoboy_session_probe" "$b"
mkdir "$work/battery" "$work/gb" "$work/gb-zip" "$work/ui-a" "$work/ui-b" "$work/index" "$work/imports"
"$work/demoboy_battery_timer_probe" "$a" "$work/battery"
"$work/demoboy_session_probe" --fixture "$work/gb/capture.gb"
"$work/demoboy_bridge_probe" "$work/gb/capture.gb"
python3 "$root/tests/gb_zip_fixtures.py" "$work/gb-zip" "$work/gb/capture.gb"
python3 "$root/tests/desktop_ui_fixtures.py" "$work/nes-nsf"
cp "$work/nes-nsf/many.nsf" "$work/gb-zip/"
mapfile -t indexObjects < <(find "$objects/core" -name '*.o' ! -name ciphernes_core.o)
for test in gb_zip_library gb_workspace_imports; do
 "${CXX:-g++}" -std=gnu++17 -O2 -DCIPHERNES_LAB_NTSC_CLOCK -ffunction-sections -fdata-sections -pthread \
  "$root/tests/$test.cpp" "$root/CipherNES_Ubuntu/zip_rom_loader.cpp" "${indexObjects[@]}" -Wl,--gc-sections -ldl -o "$work/$test"
done
(cd "$work/index"; "$work/gb_zip_library" "$work/gb-zip")
(cd "$work/imports"; "$work/gb_workspace_imports" "$work/gb-zip")
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy CIPHERNES_RUNTIME_DIR="$work/ui-a" \
 "$exe" --demoboy-ui-test "$a" "$work/gb-zip/raw.gb" "$work/screenshot-a"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy CIPHERNES_RUNTIME_DIR="$work/ui-b" \
 "$exe" --demoboy-ui-test "$b" "$work/gb-zip/raw.gb" "$work/screenshot-b"
cmp "$work/screenshot-a-raw.png" "$work/screenshot-b-raw.png"
echo 'Demo Boy II authorized-fixture checks passed.'
