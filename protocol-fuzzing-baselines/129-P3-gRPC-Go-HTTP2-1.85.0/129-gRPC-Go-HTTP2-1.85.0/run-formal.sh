#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
GO="${GO:-go}"
SOURCE_DIR="${GRPC_GO_SOURCE:-$ROOT/source/grpc-go-1.85.0}"
RUN_DIR="${1:-$ROOT/results/formal-1801s}"
DURATION=${2:-1801}
SEED=${3:-1}
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
if [[ -e "$RUN_DIR" && ( ! -d "$RUN_DIR" || -n "$(find "$RUN_DIR" -mindepth 1 -maxdepth 1 -print -quit)" ) ]]; then
  printf 'Refusing to overwrite non-empty run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
GRPC_GO_SOURCE="$SOURCE_DIR" "$ROOT/prepare-source.sh"
mkdir -p "$RUN_DIR"
printf 'requested_seconds=%s\nrequested_seed=%s\nseed_effect=Go testing fuzz runner has no explicit RNG seed flag\n' "$DURATION" "$SEED" > "$RUN_DIR/run-parameters.txt"
export GOTOOLCHAIN=local GOMAXPROCS=1
export GOCACHE="${GOCACHE:-$ROOT/results/go-cache}"
export GOMODCACHE="${GOMODCACHE:-$ROOT/results/go-mod-cache}"
mkdir -p "$GOCACHE" "$GOMODCACHE"
cd "$SOURCE_DIR"
"$ROOT/run-limited.sh" "$GO" test -count=1 -parallel=1 -run='^TestGrpcMetadataDirectTCPProbe$' -v ./internal/transport > "$RUN_DIR/direct-tcp-probe.log" 2>&1
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
"$ROOT/run-limited.sh" "$GO" test -count=1 -parallel=1 -run='^$' \
  -fuzz='^FuzzGrpcMetadataAndTimeoutParser$' -fuzztime="${DURATION}s" \
  -timeout="$((DURATION + 300))s" \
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
