#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CC=${CC:-clang}
mkdir -p "$ROOT/build" "$ROOT/build-logs"
python3 "$ROOT/harness/extract_parser.py"
python3 "$ROOT/prepare-seeds.py"
"$CC" -O1 -g -fsanitize=address,fuzzer -I"$ROOT/source" -I"$ROOT/build" \
  "$ROOT/harness/ospfd_fuzzer.c" -o "$ROOT/build/ospfd-parser-fuzzer" \
  2>&1 | tee "$ROOT/build-logs/harness-build.log"
