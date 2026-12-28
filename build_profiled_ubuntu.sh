#!/usr/bin/env bash
# Optional profile-guided optimization. Profiles are generated and consumed
# locally by the same compiler and source paths, and never shipped as data.
set -euo pipefail
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
CXX="${CXX:-g++}"
MACROS="$("$CXX" -dM -E -x c++ /dev/null)"
if ! grep -q '^#define __GNUC__ ' <<< "$MACROS"; then
    echo 'This profile-guided build requires GCC.' >&2;exit 2
fi
if grep -q '^#define __clang__ ' <<< "$MACROS"; then
    echo 'Use GCC rather than Clang for this GCC profile workflow.' >&2;exit 2
fi
ROM_ARGS=()
for rom in "$@"; do
    [[ -f "$rom" ]] || { echo "Local training image not found: $rom" >&2;exit 2; }
    ROM_ARGS+=("$(realpath "$rom")")
done
BASE="$(mktemp -d)"
trap 'rm -rf "$BASE"' EXIT
mkdir -p "$BASE/profile" "$BASE/fixtures" "$BASE/runtime"
python3 "$ROOT/tests/desktop_ui_fixtures.py" "$BASE/fixtures"
python3 "$ROOT/tests/accuracy/perf004/generate_perf_fixtures.py" "$BASE/fixtures"
export CIPHERNES_PROFILE_DIR="$BASE/profile"
export CIPHERNES_LTO=1
export CIPHERNES_PROFILE_MODE=generate
bash "$ROOT/build_ubuntu.sh"
BIN="$ROOT/build/ubuntu/bin/CipherNES"
# The helper owns its isolated diagnostic mode; do not inherit a caller's
# interactive benchmark/accuracy flags or their VSync preference.
unset CIPHERNES_ACCURACYCOIN_GATE CIPHERNES_FRAME_IDENTITY CIPHERNES_TIMING_DIAGNOSTICS
unset CIPHERNES_FRONTEND_BENCHMARK CIPHERNES_REWIND_BENCHMARK CIPHERNES_PACED_FORWARD_BENCHMARK
unset CIPHERNES_REWIND_BENCHMARK_FULLSCREEN CIPHERNES_PACED_FORWARD_FULLSCREEN CIPHERNES_ENABLE_VSYNC
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy CIPHERNES_DISABLE_VSYNC=1
run() {
    local name="$1";shift
    mkdir -p "$BASE/runtime/$name"
    CIPHERNES_RUNTIME_DIR="$BASE/runtime/$name" "$BIN" "$@"
}
run neutral --benchmark "$BASE/fixtures/neutral.nes" 100
run raster --benchmark "$BASE/fixtures/raster-nrom.nes" 150
run mmc3 --benchmark "$BASE/fixtures/large-mmc3.nes" 150
run pal --region=pal --benchmark "$BASE/fixtures/raster-nrom.nes" 100
run dendy --region=dendy --benchmark "$BASE/fixtures/raster-nrom.nes" 100
run composite --video=composite --benchmark "$BASE/fixtures/raster-nrom.nes" 70
run nsf --benchmark "$BASE/fixtures/many.nsf" 70
CIPHERNES_FRONTEND_BENCHMARK=90 run frontend "$BASE/fixtures/raster-nrom.nes"
CIPHERNES_PACED_FORWARD_BENCHMARK=90 run paced "$BASE/fixtures/raster-nrom.nes"
CIPHERNES_REWIND_BENCHMARK=90 run rewind "$BASE/fixtures/large-mmc3.nes"
for i in "${!ROM_ARGS[@]}"; do run "extra-$i" --benchmark "${ROM_ARGS[$i]}" 150;done
export CIPHERNES_PROFILE_MODE=use
bash "$ROOT/build_ubuntu.sh"
echo 'Profile-guided build complete. Run the regular accuracy and UI checks before distributing a profiled binary.'
