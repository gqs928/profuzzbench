#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ ! -f "$ROOT/build/source/baseline_fuzz_test.go" ]]; then "$ROOT/build.sh" || exit $?; fi
GO_BIN="${GO_BIN:-$(command -v go || true)}"
PINNED_GO="$ROOT/../158-Linux-ksmbd-7.3.6/work/go126/go/bin/go"
if [[ -x "$PINNED_GO" ]]; then GO_BIN="$PINNED_GO"; fi
[[ -x "$GO_BIN" ]] || { echo "Go 1.26.0 or newer is required; set GO_BIN=/path/to/go" >&2; exit 69; }
MODULE_CACHE="${GOMODCACHE:-$("$GO_BIN" env GOMODCACHE)}"
mkdir -p "$OUTDIR" || exit 73
printf 'target=187\nmode=nats.go 1.56.0 in-process NATS control-stream parser\nduration_seconds=%s\nseed=%s\nseed_forwarding=recorded only; Go testing fuzzing does not expose an RNG seed flag\nsource_go=%s\nstarted_utc=%s\n' \
  "$DURATION" "$SEED" "$("$GO_BIN" version)" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
set +e
(cd "$ROOT/build/source" && GOCACHE="$OUTDIR/go-build-cache" GOMODCACHE="$MODULE_CACHE" "$GO_BIN" test -run='^$' -fuzz=FuzzNATSControlStream -fuzztime="${DURATION}s" -parallel=2 .) 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"
