#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CC=${CC:-clang}
mkdir -p "$ROOT/build/source" "$ROOT/build-logs"
tar -xzf "$ROOT/upstream/frr-10.7.1.tar.gz" -C "$ROOT/build/source" --strip-components=1 \
  frr-frr-10.7.1/ospfd/ospf_packet.c
python3 "$ROOT/harness/extract_parser.py"
python3 "$ROOT/prepare-seeds.py"
"$CC" -O1 -g -fsanitize=address,fuzzer -I"$ROOT/harness" -I"$ROOT/build" \
  "$ROOT/harness/frr_ospf_fuzzer.c" -o "$ROOT/build/frr-ospf-parser-fuzzer" \
  2>&1 | tee "$ROOT/build-logs/harness-build.log"
