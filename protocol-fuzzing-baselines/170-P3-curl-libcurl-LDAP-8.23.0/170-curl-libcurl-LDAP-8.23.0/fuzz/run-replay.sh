#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
CORPUS=${1:-results/final-corpus}
./fuzz/curl_client_fuzzer "$CORPUS" -- -runs=0 -timeout=5 -rss_limit_mb=2048 -print_final_stats=1
