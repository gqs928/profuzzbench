#!/bin/sh
set -eu

cd "$(dirname "$0")"
mkdir -p source results/build/lib results/build/cmake
tar -xjf upstream/mbedtls-4.2.0.tar.bz2 -C source
SRC="$(pwd)/source/mbedtls-4.2.0"
FUZZER_RT="$(clang-21 -print-file-name=libclang_rt.fuzzer-x86_64.a)"
test -f "$FUZZER_RT"
ln -sf "$FUZZER_RT" results/build/lib/libFuzzingEngine.a
python3 "$SRC/scripts/config.py" set MBEDTLS_PLATFORM_TIME_ALT
CC=clang-21 CXX=clang++-21 cmake -S "$SRC" -B results/build/cmake \
    -DENABLE_TESTING=ON -DMBEDTLS_FATAL_WARNINGS=OFF \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo -DGEN_FILES=ON \
    -DCMAKE_LIBRARY_PATH="$(pwd)/results/build/lib" \
    -DCMAKE_C_FLAGS='-fsanitize=fuzzer-no-link,address' \
    -DCMAKE_CXX_FLAGS='-fsanitize=fuzzer-no-link,address' \
    -DCMAKE_EXE_LINKER_FLAGS="-L$(pwd)/results/build/lib -fsanitize=address" \
    > results/build/configure.log 2>&1
cmake --build results/build/cmake --target fuzz_dtlsserver -j2 \
    > results/build/build.log 2>&1
install -D -m 0755 results/build/cmake/programs/fuzz/fuzz_dtlsserver \
    results/build/fuzz_dtlsserver
