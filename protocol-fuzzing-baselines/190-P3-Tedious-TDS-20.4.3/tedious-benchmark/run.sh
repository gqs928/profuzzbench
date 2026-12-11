#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"; ROOT="${RUN_ENTRY_TARGET_ROOT:-$HERE}"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
[[ -f "$ROOT/fuzz_target.mjs" && -d "$ROOT/source/package/lib" ]] || { echo "set RUN_ENTRY_TARGET_ROOT to the extracted tedious-benchmark directory" >&2; exit 66; }
JAZZER="$ROOT/node_modules/.bin/jazzer"; [[ -x "$JAZZER" ]] || { echo "Jazzer.js dependencies are missing; run npm ci from the package root" >&2; exit 66; }
command -v node >/dev/null 2>&1 || { echo "Node.js 22 or newer is required" >&2; exit 69; }
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73; cp -a "$ROOT/seeds/initial/." "$OUTDIR/corpus/" || exit 66
printf 'target=190\nmode=Tedious 20.4.3 in-process TDS response token parser\nduration_seconds=%s\nseed=%s\nseed_forwarding=Jazzer.js -seed\nstarted_utc=%s\nknown_findings=accepted formal run retained 21 samples from 16 unexpected exception sites\n' "$DURATION" "$SEED" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
set +e
(cd "$ROOT" && "$JAZZER" fuzz_target.mjs "$OUTDIR/corpus" --sync -i source/package/lib -- -max_total_time="$DURATION" -seed="$SEED" -max_len=4096 -timeout=10 \
  -print_final_stats=1 -artifact_prefix="$OUTDIR/artifacts/" 2>&1) | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"
