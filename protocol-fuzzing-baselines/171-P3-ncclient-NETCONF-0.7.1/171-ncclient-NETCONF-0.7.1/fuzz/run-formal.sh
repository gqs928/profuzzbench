#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
PYTHON=${ATHERIS_PYTHON:-python3}
RUN=${RUN_DIR:-"$ROOT/results/formal-20261128"}
CORPUS="$RUN/corpus"
mkdir -p "$CORPUS"
if [ -z "$(find "$CORPUS" -maxdepth 1 -type f -print -quit)" ]; then
  cp "$ROOT"/seeds/*.bin "$CORPUS/"
fi
PYTHONPATH="$ROOT/source/ncclient-0.7.1${PYTHONPATH:+:$PYTHONPATH}" \
  "$PYTHON" "$ROOT/fuzz/netconf_parser_fuzzer.py" "$CORPUS" \
  -max_total_time=1800 -timeout=5 -rss_limit_mb=2048 -max_len=65536 \
  -print_final_stats=1 2>&1 | tee "$RUN/formal.log"
