#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CC=${CC:-clang}
mkdir -p "$ROOT/build/source" "$ROOT/build-logs"
tar -xzf "$ROOT/upstream/librdkafka-v2.16.0.tar.gz" -C "$ROOT/build/source" --strip-components=1
cd "$ROOT/build/source"
CC="$CC" CFLAGS='-O1 -g -fsanitize=address,fuzzer-no-link' ./configure --enable-static --disable-ssl --disable-zstd --disable-lz4-ext 2>&1 | tee "$ROOT/build-logs/configure.log"
make -C src -j1 librdkafka.a 2>&1 | tee "$ROOT/build-logs/library-build.log"
"$CC" -O1 -g -fsanitize=address,fuzzer -I"$ROOT/build/source/src" \
  "$ROOT/harness/librdkafka_client_fuzzer.c" "$ROOT/build/source/src/librdkafka.a" \
  -lz -ldl -lpthread -lrt -lm -o "$ROOT/build/librdkafka-client-fuzzer" \
  2>&1 | tee "$ROOT/build-logs/harness-build.log"
