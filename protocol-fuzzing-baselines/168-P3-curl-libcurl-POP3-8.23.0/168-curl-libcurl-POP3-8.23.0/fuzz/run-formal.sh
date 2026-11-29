#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
mkdir -p results/formal/corpus results/artifacts
cp seeds/*.bin results/formal/corpus/
./fuzz/curl_client_fuzzer results/formal/corpus -- -max_total_time=1800 -timeout=5 -rss_limit_mb=2048 -artifact_prefix=results/artifacts/ -print_final_stats=1 2>&1 | tee results/formal/run.log
