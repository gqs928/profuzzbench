#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
OUT="${1:-$ROOT/results/direct-tcp-preflight}"
DURATION="${2:-5}"
OUT="$(realpath -m -- "$OUT")"
if [[ -e "$OUT" ]]; then
  printf 'Refusing to overwrite existing output directory: %s\n' "$OUT" >&2
  exit 2
fi
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ ]]; then
  echo "duration must be a positive integer number of seconds" >&2
  exit 2
fi
BIN="$ROOT/results/bin/hpack_parser_tcp_fuzzer"
if [[ ! -x "$BIN" ]]; then
  echo "missing TCP direct-drive binary; run ./build-direct-tcp.sh first" >&2
  exit 2
fi
mkdir -p "$OUT/artifacts" "$OUT/fuzztest-output"
SRC="$ROOT/source/grpc-1.85.0"
export TEST_SRCDIR="$SRC" TEST_WORKSPACE=""
cd "$SRC"
date -u '+%FT%TZ' > "$OUT/start-time-utc.txt"
set +e
FUZZTEST_TESTSUITE_OUT_DIR="$OUT/fuzztest-output" \
  bash "$ROOT/run-limited.sh" timeout --signal=TERM --kill-after=10s \
  "$((DURATION + 30))s" "$BIN" --fuzz=HpackParserTcp.HpackParserTcpFuzzer \
  --fuzz_for="${DURATION}s" --timeout=5 > "$OUT/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$OUT/exit-code.txt"
date -u '+%FT%TZ' > "$OUT/end-time-utc.txt"
exit "$rc"
