#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
exec "$ROOT/fuzz/open_iscsi_login_fuzzer" "$ROOT/results/formal/corpus" \
	-runs=0 -timeout=5 -rss_limit_mb=2048 -print_final_stats=1
