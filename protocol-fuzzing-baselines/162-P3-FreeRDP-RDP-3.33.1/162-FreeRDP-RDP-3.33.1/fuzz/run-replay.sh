#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BIN="$ROOT/work/build-shared/Testing/TestFuzzCoreClient"
CORPUS=${1:-"$ROOT/results/final-corpus-accepted-2026-11-27"}
export LD_LIBRARY_PATH="$ROOT/work/build-shared/libfreerdp:$ROOT/work/build-shared/winpr/libwinpr:$ROOT/work/build-shared/client/common:$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
export WLOG_LEVEL=OFF
cd "$ROOT"

"$BIN" "$CORPUS" -- -runs=0 -max_len=65536 -timeout=5 \
    -rss_limit_mb=2048 -print_final_stats=1
