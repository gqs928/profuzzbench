#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
GO="${GO:-go}"
RUN_DIR="${1:-$ROOT/results/formal-1801s}"
if [[ -e "$RUN_DIR" ]]; then
  printf 'Refusing to overwrite existing run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
"$ROOT/prepare-source.sh"
mkdir -p "$RUN_DIR"
export GOTOOLCHAIN=local GOMAXPROCS=1
export GOCACHE="${GOCACHE:-$ROOT/results/go-cache}"
export GOMODCACHE="${GOMODCACHE:-$ROOT/results/go-mod-cache}"
mkdir -p "$GOCACHE" "$GOMODCACHE"
cd "$ROOT/source/grpc-go-1.85.0"
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
"$ROOT/run-limited.sh" "$GO" test -count=1 -parallel=1 -run='^$' \
  -fuzz='^FuzzGrpcMetadataAndTimeoutParser$' -fuzztime=1801s \
  -timeout=2100s \
  ./internal/transport > "$RUN_DIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$RUN_DIR/exit-code.txt"
date -u '+%FT%TZ' > "$RUN_DIR/end-time-utc.txt"
if [[ "$rc" -eq 0 ]]; then
  "$ROOT/run-limited.sh" "$GO" test -count=1 -parallel=1 \
    -run='^FuzzGrpcMetadataAndTimeoutParser$' \
    -coverprofile="$RUN_DIR/coverage.out" \
    ./internal/transport > "$RUN_DIR/coverage-replay.log" 2>&1 || true
fi
exit "$rc"
