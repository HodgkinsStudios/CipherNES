#!/usr/bin/env bash
# Reproduce CP028 diagnostic-only PRG-read instrumentation. Build the
# uninstrumented core first with CIPHERNES_LTO=0 ./build_ubuntu.sh.
set -euo pipefail
cd "$(dirname "$0")/../.."
output="$(realpath -m "${1:-build/ubuntu/bin/mapper198_payload_probe}")"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
python3 - "$work/cartridge.cpp" <<'PY'
from pathlib import Path
import sys
s=Path('CipherNES_Core/cartridge.cpp').read_text()
needle='data = (mapped < prgMemory.size()) ? prgMemory[mapped] : 0x00;'
assert s.count(needle)==1
s=s.replace(needle,needle+'\n#ifdef CIPHERNES_DIAGNOSTIC_TRACE\n            if (mapper == 198 && !readOnly && (mapped / 8192 == 64 || mapped / 8192 == 79))\n                CN_TRACE("M198_PRG_READ", addr, mapped, data);\n#endif')
Path(sys.argv[1]).write_text(s)
PY
"${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -DCIPHERNES_DIAGNOSTIC_TRACE -I CipherNES_Core -c "$work/cartridge.cpp" -o "$work/cartridge.o"
objs=(); for o in build/ubuntu/obj/core/*.o; do [[ "$o" == */cartridge.o ]] || objs+=("$o"); done
"${CXX:-g++}" -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -DCIPHERNES_DIAGNOSTIC_TRACE -I CipherNES_Core tests/accuracy/mapper198_payload_probe.cpp "$work/cartridge.o" "${objs[@]}" -o "$output"
