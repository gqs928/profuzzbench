#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
mkdir -p "$ROOT/results/formal/corpus" "$ROOT/results/artifacts"
cp -n "$ROOT/seeds/login-response.bin" "$ROOT/results/formal/corpus/" 2>/dev/null || true
"$ROOT/fuzz/open_iscsi_login_fuzzer" "$ROOT/results/formal/corpus" \
	-max_total_time=1800 -timeout=5 -rss_limit_mb=2048 \
	-artifact_prefix="$ROOT/results/artifacts/" -print_final_stats=1 \
	2>&1 | tee "$ROOT/results/formal/run.log"
