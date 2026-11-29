#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
mkdir -p "$ROOT/results/artifacts" "$ROOT/results/post-smoke/corpus"
exec > "$ROOT/results/post-smoke/run.log" 2>&1
cp -n "$ROOT/seeds/login-response.bin" "$ROOT/results/post-smoke/corpus/" 2>/dev/null || true
"$ROOT/fuzz/open_iscsi_login_fuzzer" "$ROOT/results/post-smoke/corpus" \
	-max_total_time=0 -runs=1000 -timeout=2 -rss_limit_mb=1024 \
	-artifact_prefix="$ROOT/results/artifacts/" -print_final_stats=1
