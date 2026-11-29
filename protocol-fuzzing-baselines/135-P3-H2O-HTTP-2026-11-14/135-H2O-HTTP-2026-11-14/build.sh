#!/bin/sh
set -eu

cd "$(dirname "$0")"
mkdir -p results/build
CC=clang-21 CXX=clang++-21 cmake -S source -B results/build/cmake \
    -DBUILD_FUZZER=ON -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DCMAKE_C_FLAGS='-fno-omit-frame-pointer -fsanitize=address' \
    -DCMAKE_CXX_FLAGS='-fno-omit-frame-pointer -fsanitize=address' \
    > results/build/configure.log 2>&1
cmake --build results/build/cmake \
    --target h2o-fuzzer-http1 h2o-fuzzer-http2 h2o-fuzzer-url -j2 \
    > results/build/build.log 2>&1
mkdir -p results/build/bin
install -D -m 0755 results/build/cmake/h2o-fuzzer-http1 results/build/bin/
install -D -m 0755 results/build/cmake/h2o-fuzzer-http2 results/build/bin/
install -D -m 0755 results/build/cmake/h2o-fuzzer-url results/build/bin/
