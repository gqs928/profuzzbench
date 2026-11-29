#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CORPUS=${1:-"$ROOT/results/final-corpus-accepted-2026-11-27"}
cd "$ROOT"

./work/rdesktop-mcs-fuzzer "$CORPUS" -- \
    -runs=0 -max_len=65536 -timeout=5 -rss_limit_mb=2048 \
    -print_final_stats=1
