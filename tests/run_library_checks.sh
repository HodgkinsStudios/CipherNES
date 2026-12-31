#!/usr/bin/env bash
# Standalone index tests with synthetic game/music files. Run after build_ubuntu.sh.
set -euo pipefail
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
BASE="$(mktemp -d)"
trap 'rm -rf "$BASE"' EXIT
python3 "$ROOT/tests/desktop_ui_fixtures.py" "$BASE/fixtures"
mkdir "$BASE/games" "$BASE/music" "$BASE/game-runtime" "$BASE/music-runtime"
cp "$BASE/fixtures/neutral.nes" "$BASE/games/"
cp "$BASE/fixtures/neutral.nes" "$BASE/fixtures/many.nsf" "$BASE/music/"
python3 - "$BASE" <<'PY'
import sys,zipfile,pathlib
p=pathlib.Path(sys.argv[1])
with zipfile.ZipFile(p/'games/neutral.zip','w') as z:z.write(p/'games/neutral.nes','neutral.nes')
with zipfile.ZipFile(p/'music/mixed.zip','w') as z:
    z.write(p/'music/neutral.nes','mixed.nes')
    z.write(p/'music/many.nsf','many.nsf')
PY
mapfile -t objects < <(find "$ROOT/build/ubuntu/obj/core" -name '*.o' ! -name ciphernes_core.o)
for test in game_library_frontend nsf_library_frontend; do
  "${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -flto=4 -ffunction-sections -fdata-sections -pthread "$ROOT/tests/$test.cpp" "$ROOT/CipherNES_Ubuntu/zip_rom_loader.cpp" "${objects[@]}" -Wl,--gc-sections -ldl -o "$BASE/$test"
done
(cd "$BASE/game-runtime"; "$BASE/game_library_frontend" "$BASE/games/neutral.nes" "$BASE/games/neutral.zip")
(cd "$BASE/music-runtime"; "$BASE/nsf_library_frontend" "$BASE/music/many.nsf" "$BASE/music/mixed.zip")
