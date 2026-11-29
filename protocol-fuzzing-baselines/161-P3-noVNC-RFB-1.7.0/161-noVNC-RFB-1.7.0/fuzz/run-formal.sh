#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
RUN_DIR=${RUN_DIR:-results/formal-$(date -u +%Y%m%dT%H%M%SZ)}
mkdir -p "$RUN_DIR/artifacts" "$RUN_DIR/corpus"
cp seeds/*.bin "$RUN_DIR/corpus/"
pnpm install --frozen-lockfile --dir fuzz
fuzz/node_modules/.bin/jazzer fuzz/fuzz-target.mjs "$RUN_DIR/corpus" -- \
    -max_total_time=1800 -max_len=65536 -timeout=5 \
    -rss_limit_mb=4096 -artifact_prefix="$RUN_DIR/artifacts/" \
    -print_final_stats=1 2>&1 | tee "$RUN_DIR/formal-run.log"
