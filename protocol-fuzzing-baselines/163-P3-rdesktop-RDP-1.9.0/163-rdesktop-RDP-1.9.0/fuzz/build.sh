#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
SRC="$ROOT/source/rdesktop"
SYSROOT="$ROOT/work/sysroot"
OUT="$ROOT/work/rdesktop-mcs-fuzzer"

clang-21 -O1 -g -fno-omit-frame-pointer \
    -fsanitize=fuzzer,address,undefined \
    -ffunction-sections -fdata-sections \
    -I"$SYSROOT/usr/include" -I"$SRC" \
    -DHAVE_SYSEXITS_H \
    "$ROOT/fuzz/rdesktop_mcs_fuzzer.c" \
    -Wl,--gc-sections -Wl,--no-as-needed \
    -l:libtasn1.so.6 -l:libgnutls.so.30 -o "$OUT"

printf '%s\n' "$OUT"
