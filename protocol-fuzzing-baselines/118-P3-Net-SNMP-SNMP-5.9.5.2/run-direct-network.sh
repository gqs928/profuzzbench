#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$(realpath -m -- "$1")
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration and seed must be non-negative integers (duration > 0)" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
PORT=${SNMP_PORT:-$((20000 + SEED % 30000))}
WORK=$(mktemp -d "${TMPDIR:-/tmp}/net-snmp-direct.XXXXXX")
SNMPD_PID=
cleanup() {
  if [[ -n ${SNMPD_PID:-} ]]; then kill "$SNMPD_PID" 2>/dev/null || true; wait "$SNMPD_PID" 2>/dev/null || true; fi
  rm -rf "$WORK"
}
trap cleanup EXIT INT TERM
cat > "$WORK/snmpd.conf" <<EOF
agentaddress udp:127.0.0.1:$PORT
rocommunity public 127.0.0.1
sysLocation loopback-benchmark
sysContact benchmark
EOF
snmpd --version > "$OUTDIR/target-version.txt" 2>&1
printf 'target=%s\nport=%s\nrequested_seconds=%s\nseed=%s\n' "$(snmpd --version 2>&1 | sed -n 's/^NET-SNMP version: *//p')" "$PORT" "$DURATION" "$SEED" > "$OUTDIR/run-metadata.txt"
snmpd -f -Lo -C -c "$WORK/snmpd.conf" > "$OUTDIR/snmpd.log" 2>&1 &
SNMPD_PID=$!
ready=0
for _ in $(seq 1 50); do
  if snmpget -v2c -c public -t 0.2 -r 0 -On "udp:127.0.0.1:$PORT" .1.3.6.1.2.1.1.1.0 > "$WORK/probe.log" 2>&1; then ready=1; break; fi
  kill -0 "$SNMPD_PID" 2>/dev/null || { cat "$OUTDIR/snmpd.log" >&2; exit 1; }
  sleep 0.1
done
[[ $ready -eq 1 ]] || { cat "$OUTDIR/snmpd.log" >&2; echo "snmpd readiness probe failed" >&2; exit 1; }
cat "$WORK/probe.log" > "$OUTDIR/readiness-probe.txt"
python3 "$ROOT/fuzzer/snmp_udp_mutator.py" "$ROOT/seeds/corpus" --duration "$DURATION" --seed "$SEED" --port "$PORT" --label "$(basename "$OUTDIR")" | tee "$OUTDIR/fuzzer.log"
printf '%s\n' "$(kill -0 "$SNMPD_PID" 2>/dev/null && echo alive || echo exited)" > "$OUTDIR/target-final-state.txt"
kill "$SNMPD_PID" 2>/dev/null || true
wait "$SNMPD_PID" 2>/dev/null || true
SNMPD_PID=
