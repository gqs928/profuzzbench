#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BIN="$ROOT/work/build-shared/Testing/TestFuzzCoreClient"
export LD_LIBRARY_PATH="$ROOT/work/build-shared/libfreerdp:$ROOT/work/build-shared/winpr/libwinpr:$ROOT/work/build-shared/client/common:$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
export WLOG_LEVEL=OFF
cd "$ROOT"

mkdir -p results/formal-corpus results/artifacts
cp seeds/*.bin results/formal-corpus/
"$BIN" results/formal-corpus -- \
    -max_total_time=1800 -max_len=65536 -timeout=5 \
    -rss_limit_mb=2048 -artifact_prefix=results/artifacts/ \
    -print_final_stats=1 2>&1 | tee results/formal-run.log
