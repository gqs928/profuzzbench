#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
RUN_DIR="${1:-$ROOT/results/formal-1801s}"
if [[ -e "$RUN_DIR" ]]; then
  printf 'Refusing to overwrite existing run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
"$ROOT/prepare-source.sh"
mkdir -p "$RUN_DIR/artifacts" "$RUN_DIR/fuzztest-output"
SRC="$ROOT/source/grpc-1.85.0"
BINARY="$ROOT/results/bin/hpack_parser_fuzzer"
if [[ ! -x "$BINARY" ]]; then
  echo "missing fuzz binary: $BINARY; run ./build.sh first" >&2
  exit 2
fi
export TEST_SRCDIR="$SRC" TEST_WORKSPACE=""
cd "$SRC"
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
FUZZTEST_TESTSUITE_OUT_DIR="$RUN_DIR/fuzztest-output" \
  "$ROOT/run-limited.sh" timeout --signal=TERM --kill-after=10s 2100s \
  "$BINARY" --fuzz=HpackParser.HpackParserFuzzer \
  --fuzz_for=1801s --timeout=5 \
  > "$RUN_DIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$RUN_DIR/exit-code.txt"
date -u '+%FT%TZ' > "$RUN_DIR/end-time-utc.txt"
exit "$rc"
