#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CORPUS=${1:?usage: $0 CORPUS_DIR OUTPUT_LOG}
OUTPUT=${2:?usage: $0 CORPUS_DIR OUTPUT_LOG}
mkdir -p "$(dirname -- "$OUTPUT")"
export LD_LIBRARY_PATH="$ROOT/work/build-shared/libfreerdp:$ROOT/work/build-shared/winpr/libwinpr:$ROOT/work/build-shared/client/common:$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
export WLOG_LEVEL=OFF
export FREERDP_DIRECT_TCP=1
cd "$ROOT"
"$ROOT/work/build-shared/Testing/TestFuzzCoreClient" "$CORPUS" -- \
    -runs=0 -max_len=65536 -timeout=5 -rss_limit_mb=2048 \
    -print_final_stats=1 2>&1 | tee "$OUTPUT"
