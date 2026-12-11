#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CORPUS=${1:?usage: $0 CORPUS_DIR OUTPUT_LOG}
OUTPUT=${2:?usage: $0 CORPUS_DIR OUTPUT_LOG}
mkdir -p "$(dirname -- "$OUTPUT")"
cd "$ROOT"
RDESKTOP_DIRECT_TCP=1 ./work/rdesktop-mcs-fuzzer "$CORPUS" -- \
    -runs=0 -max_len=65536 -timeout=5 -rss_limit_mb=2048 \
    -print_final_stats=1 2>&1 | tee "$OUTPUT"
