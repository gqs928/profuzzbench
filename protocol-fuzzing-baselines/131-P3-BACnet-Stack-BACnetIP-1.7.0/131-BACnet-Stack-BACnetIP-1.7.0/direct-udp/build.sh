#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")/.." && pwd)"
SRC="$ROOT/source/complete/bacnet-stack-bacnet-stack-1.7.0"
CC="${CC:-clang-21}"
"$CC" --version >/dev/null
cp "$ROOT/direct-udp/fuzz-main.c" "$SRC/apps/fuzz-libfuzzer/main.c"
make -s -B -C "$SRC/apps" fuzz-libfuzzer CC="$CC"
