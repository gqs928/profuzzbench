#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="$ROOT/fuzz/ssh2_client_tcp_fuzzer"
clang++-21 -std=c++11 -O1 -g -fno-omit-frame-pointer \
  -fsanitize=fuzzer,address,undefined \
  -I"$ROOT/source/include" -I"$ROOT/source/src" \
  -I"$ROOT/deps/libressl/include" \
  "$ROOT/fuzz/ssh2_client_tcp_fuzzer.cc" \
  -L"$ROOT/source/src/.libs" -L"$ROOT/deps/libressl/lib" \
  -Wl,--start-group -lssh2 -lssl -lcrypto -Wl,--end-group \
  -pthread -ldl -o "$OUT"
printf 'built=%s\n' "$OUT"
