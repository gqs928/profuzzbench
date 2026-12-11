#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
GO="${GO_BIN:-${GO:-$(command -v go || true)}}"
PINNED_GO="$ROOT/../158-Linux-ksmbd-7.3.6/work/go126/go/bin/go"
if [[ -x "$PINNED_GO" ]]; then GO="$PINNED_GO"; fi
if [[ -z "$GO" || ! -d "$ROOT/build/source" ]]; then echo "Go 1.18+ and prepared build/source are required" >&2; exit 66; fi
LABEL="entry-$(date -u +%Y%m%dT%H%M%SZ)"
set +e
GO="$GO" RUN_OUTDIR="$OUTDIR" ENTRY_SEED="$SEED" "$ROOT/run-campaign.sh" "$DURATION" "$LABEL"
status=$?
if [[ -d "$OUTDIR" ]]; then printf '%s\n' "$status" > "$OUTDIR/exit-code"; fi
exit "$status"
