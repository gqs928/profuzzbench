#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")/.." && pwd)"
SRC="$ROOT/source/complete/bacnet-stack-bacnet-stack-1.7.0"
if [[ $# -ne 1 ]]; then echo "usage: $0 CORPUS_DIR" >&2; exit 2; fi
CORPUS="$(realpath -- "$1")"
make -s -B -C "$SRC/apps" fuzz-libfuzzer CC="${CC:-clang-21}" \
  FUZZ_FLAGS="-DFUZZING=1 -DREPLAY_STANDALONE -fsanitize=address -g3 -Og -fno-optimize-sibling-calls -fno-omit-frame-pointer"
ASAN_OPTIONS=detect_leaks=0 "$SRC/bin/fuzz-libfuzzer" "$CORPUS"
