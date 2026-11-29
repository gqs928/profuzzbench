#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source/nghttp3-1.19.0"
BUILD="$SRC/build-fuzz"
OUT="$ROOT/fuzz"
CMAKE="${CMAKE:-cmake}"
CC="${CC:-clang-21}"
CXX="${CXX:-clang++-21}"

"$CMAKE" -S "$SRC" -B "$BUILD" -G Ninja \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  -DCMAKE_C_COMPILER="$CC" \
  -DCMAKE_CXX_COMPILER="$CXX" \
  -DCMAKE_C_FLAGS='-O1 -g -fsanitize=address,undefined,fuzzer-no-link -fno-omit-frame-pointer' \
  -DCMAKE_CXX_FLAGS='-O1 -g -fsanitize=address,undefined,fuzzer-no-link -fno-omit-frame-pointer' \
  -DENABLE_LIB_ONLY=ON -DENABLE_STATIC_LIB=ON -DENABLE_SHARED_LIB=OFF \
  -DENABLE_DOC=OFF -DBUILD_TESTING=OFF
"$CMAKE" --build "$BUILD" -j"${JOBS:-2}"

for target in fuzz_http3serverreq fuzz_qpackdecoder; do
  "$CXX" -std=c++23 -O1 -g \
    -fsanitize=address,undefined,fuzzer-no-link -fno-omit-frame-pointer \
    -I"$BUILD" -I"$BUILD/lib/includes" -I"$SRC/lib/includes" \
    -I"$SRC/lib" -I"$SRC" -DHAVE_CONFIG_H \
    "$SRC/fuzz/$target.cc" -o "$OUT/$target" \
    -fsanitize=address,undefined,fuzzer -fno-omit-frame-pointer \
    "$BUILD/lib/libnghttp3.a"
done
