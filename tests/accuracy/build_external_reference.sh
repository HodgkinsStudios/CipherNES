#!/usr/bin/env bash
# Build the separately supplied NESRecomp checkout. Never merge external code
# into CipherNES. Requires CMake, C11 and C++ compiler. No downloads.
set -euo pipefail
[[ $# == 2 ]] || { echo "Usage: $0 NESRECOMP_SOURCE_DIRECTORY BUILD_DIRECTORY" >&2; exit 2; }
source_dir=$(realpath "$1"); build_dir=$(realpath -m "$2")
[[ -f "$source_dir/runner/cyc/cyc.cmake" ]] || { echo "Missing NESRecomp source" >&2; exit 2; }
mkdir -p "$build_dir/project"
cat >"$build_dir/project/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(ciphernes_external_reference C CXX)
set(CMAKE_C_STANDARD 11)
include("${NESRECOMP_SOURCE}/runner/cyc/cyc.cmake")
add_executable(cyc_interp ${NESRECOMP_CYC_SOURCES} ${NESRECOMP_CYC_DIR}/cyc_native_none.c)
target_include_directories(cyc_interp PRIVATE ${NESRECOMP_CYC_INCLUDE_DIRS})
target_link_libraries(cyc_interp PRIVATE ${NESRECOMP_CYC_LIBRARIES})
nesrecomp_cyc_add_oracle(cyc_oracle)
CMAKE
cmake -S "$build_dir/project" -B "$build_dir/build" -DNESRECOMP_SOURCE="$source_dir" -DCMAKE_BUILD_TYPE=Release
cmake --build "$build_dir/build" --target cyc_interp cyc_oracle -j "${CIPHERNES_JOBS:-4}"
