#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
PYTHON=${ATHERIS_PYTHON:-python3}
CORPUS=${1:-"$ROOT/results/formal-20261128/corpus"}
PYTHONPATH="$ROOT/source/ncclient-0.7.1${PYTHONPATH:+:$PYTHONPATH}" \
  "$PYTHON" "$ROOT/fuzz/netconf_parser_fuzzer.py" "$CORPUS" \
  -runs=0 -timeout=5 -rss_limit_mb=2048 -max_len=65536 -print_final_stats=1
