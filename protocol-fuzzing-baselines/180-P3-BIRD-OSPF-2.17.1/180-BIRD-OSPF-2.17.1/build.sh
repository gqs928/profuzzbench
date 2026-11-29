#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CC=${CC:-clang}
mkdir -p "$ROOT/build/source" "$ROOT/build-logs"
tar -xzf "$ROOT/upstream/bird-2.17.1.tar.gz" -C "$ROOT/build/source" --strip-components=1 \
  bird-2.17.1/proto/ospf/packet.c
python3 "$ROOT/harness/extract_auth.py"
"$CC" -O1 -g -fsanitize=address,fuzzer -I"$ROOT/harness" -I"$ROOT/build" \
  "$ROOT/harness/bird_auth_fuzzer.c" "$ROOT/build/bird_ospf_auth.c" \
  -o "$ROOT/build/bird-ospf-auth-fuzzer" 2>&1 | tee "$ROOT/build-logs/harness-build.log"
