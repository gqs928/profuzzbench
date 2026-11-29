#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source/samba-4.25.1"
OUT="$ROOT/fuzz/fuzz_lzxpress"

clang-21 -O1 -g -fsanitize=address,undefined,fuzzer -fno-omit-frame-pointer \
  -DNO_CONFIG_H -D__STDC_WANT_LIB_EXT1__=1 \
  -DHAVE_INTTYPES_H=1 -DHAVE_STDINT_H=1 -DHAVE_SYS_TYPES_H=1 \
  -DHAVE_UNISTD_H=1 -DHAVE_STRING_H=1 -DHAVE_STDBOOL_H=1 \
  -DHAVE_BOOL=1 -DHAVE_INTPTR_T=1 -DHAVE_UINTPTR_T=1 \
  -DHAVE_PTRDIFF_T=1 -DHAVE_USECONDS_T=1 -DHAVE_USLEEP=1 \
  -DHAVE_DLFCN_H=1 -DHAVE_STRERROR=1 -DSTDC_HEADERS=1 \
  -I"$SRC/lib/replace" -I"$SRC/source3" -I"$SRC/lib/util" \
  -I"$SRC/lib/compression" "$SRC/lib/compression/lzxpress.c" \
  "$ROOT/fuzz/fuzz_lzxpress.c" -o "$OUT"
