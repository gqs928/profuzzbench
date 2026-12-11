#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
PYTHON="${ATHERIS_PYTHON:-python3}"
"$PYTHON" -c 'import atheris, lxml, paramiko' >/dev/null 2>&1 || { echo "Atheris, lxml, and Paramiko are required; see README.md" >&2; exit 69; }
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
cp "$ROOT"/seeds/*.bin "$OUTDIR/corpus/" || exit 66
printf 'target=171\nmode=ncclient NETCONF RPC reply receive over real SSH subsystem and loopback mock peer\nduration_seconds=%s\nseed=%s\nseed_forwarding=Atheris/libFuzzer -seed\nstarted_utc=%s\n' \
	"$DURATION" "$SEED" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
set +e
PYTHONPATH="$ROOT/source/ncclient-0.7.1${PYTHONPATH:+:$PYTHONPATH}" NCCLIENT_EVENT_LOG="$OUTDIR/protocol-events.jsonl" "$PYTHON" "$ROOT/fuzz/netconf_ssh_fuzzer.py" "$OUTDIR/corpus" \
	-max_total_time="$DURATION" -seed="$SEED" -timeout=10 -rss_limit_mb=2048 -max_len=65536 \
	-artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"
