#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
mkdir -p results/smoke/corpus
cp seeds/*.bin results/smoke/corpus/
./fuzz/curl_client_fuzzer results/smoke/corpus -- -runs=100 -timeout=5 -rss_limit_mb=2048 -print_final_stats=1 2>&1 | tee results/smoke/run.log
