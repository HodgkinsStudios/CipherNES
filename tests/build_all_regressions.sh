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
