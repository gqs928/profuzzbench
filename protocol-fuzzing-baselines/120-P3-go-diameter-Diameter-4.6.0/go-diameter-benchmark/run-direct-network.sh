#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$(realpath -m -- "$1"); DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration must be positive and seed non-negative" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path must be a directory" >&2; exit 2; }
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty" >&2; exit 2; }
GOROOT=${GOROOT:-/tmp/go126pkg/usr/lib/go-1.26}
GOPATH=${GOPATH:-/tmp/go126gopath}
GOCACHE=${GOCACHE:-/tmp/go126cache}
GOBIN="$GOROOT/bin/go"
PORT=${DIAMETER_PORT:-$((30000 + SEED % 20000))}
WORK=$(mktemp -d "${TMPDIR:-/tmp}/go-diameter-direct.XXXXXX")
PID=
cleanup() { if [[ -n ${PID:-} ]]; then kill -TERM "$PID" 2>/dev/null || true; wait "$PID" 2>/dev/null || true; fi; rm -rf "$WORK"; }
trap cleanup EXIT INT TERM
cd "$ROOT/source"
GOROOT="$GOROOT" GOPATH="$GOPATH" GOCACHE="$GOCACHE" GOPROXY=${GOPROXY:-https://goproxy.cn,direct} "$GOBIN" build -mod=readonly -o "$WORK/directserver" ./cmd/directserver
"$GOBIN" version > "$OUTDIR/go-version.txt"
printf 'target=github.com/fiorix/go-diameter/v4 v4.6.0\nport=%s\nrequested_seconds=%s\nseed=%s\n' "$PORT" "$DURATION" "$SEED" > "$OUTDIR/run-metadata.txt"
"$WORK/directserver" --addr "127.0.0.1:$PORT" > "$OUTDIR/target.log" 2>&1 & PID=$!
ready=0
for _ in $(seq 1 50); do
  if kill -0 "$PID" 2>/dev/null && grep -q 'target_version=' "$OUTDIR/target.log"; then ready=1; break; fi
  sleep 0.1
done
[[ $ready -eq 1 ]] || { cat "$OUTDIR/target.log" >&2; exit 1; }
python3 "$ROOT/fuzzer/diameter_tcp_mutator.py" "$ROOT/seeds/corpus" --duration "$DURATION" --seed "$SEED" --port "$PORT" | tee "$OUTDIR/fuzzer.log"
if kill -0 "$PID" 2>/dev/null; then echo alive > "$OUTDIR/target-final-state.txt"; else echo exited > "$OUTDIR/target-final-state.txt"; fi
kill -TERM "$PID" 2>/dev/null || true
wait "$PID" 2>/dev/null || true
PID=
