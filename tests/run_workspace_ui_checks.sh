#!/usr/bin/env bash
# Isolated, ROM-free host validation; optional authorized Genie firmware path.
set -euo pipefail
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
BIN="$(realpath "${1:-$ROOT/build/ubuntu/bin/CipherNES}")"
FIRMWARE="${2:-}"
if [[ -n "$FIRMWARE" ]]; then FIRMWARE="$(realpath "$FIRMWARE")"; fi
BASE="$(mktemp -d)"
trap 'rm -rf "$BASE"' EXIT
python3 "$ROOT/tests/desktop_ui_fixtures.py" "$BASE/fixtures"
python3 "$ROOT/tests/tas_movie_fixtures.py" "$BASE/fixtures"
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1
run() {
    local suite="$1"; shift
    local runtime="$BASE/$suite"
    mkdir -p "$runtime"
    CIPHERNES_RUNTIME_DIR="$runtime" "$BIN" --"$suite" "$@"
}
run workspace-ui-test "$BASE/fixtures/neutral.nes"
run desktop-ui-test
run arcade-ui-test
run extended-input-test "$BASE/fixtures/neutral.nes"
run power-pad-test "$BASE/fixtures/neutral.nes"
run controller-test "$BASE/fixtures/neutral.nes"
run family-basic-test "$BASE/fixtures/basic.nes"
run nsf-ui-test "$BASE/fixtures/many.nsf"
run tas-branch-test "$BASE/fixtures/neutral.nes"
run tas-external-test "$BASE/fixtures/movie.nes"
run vs-dual-input-test
run sdl-runtime-test
if [[ -n "$FIRMWARE" ]]; then run game-genie-test "$FIRMWARE"
else printf '%s\n' 'SKIP Game Genie firmware-dependent check (provide an accepted local image)'; fi
python3 "$ROOT/tests/runtime_storage_check.py" "$BIN"
python3 "$ROOT/tests/artwork_pack_check.py" "$BIN"
echo 'WORKSPACE / LEGACY FRONTEND CHECKS PASS'
