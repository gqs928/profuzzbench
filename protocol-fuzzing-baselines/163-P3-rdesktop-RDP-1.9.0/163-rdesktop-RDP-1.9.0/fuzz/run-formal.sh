#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
mkdir -p results/artifacts results/formal-corpus
cp seeds/*.ber results/formal-corpus/
./work/rdesktop-mcs-fuzzer results/formal-corpus -- \
    -max_total_time=1800 -max_len=65536 -timeout=5 \
    -rss_limit_mb=2048 -artifact_prefix=results/artifacts/ \
    -print_final_stats=1 2>&1 | tee results/formal-run.log
