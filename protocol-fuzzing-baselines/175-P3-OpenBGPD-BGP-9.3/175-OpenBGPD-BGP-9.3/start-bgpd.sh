#!/usr/bin/env bash
set -euo pipefail
: "${OPENBGPD_ROOT:?run inside namespace-entry.sh}"
: "${OPENBGPD_OUT:?}"
BIN=${BGPD_BIN:-$OPENBGPD_ROOT/build/bgpd}
PIDFILE=${BGPD_PID_FILE:-$OPENBGPD_OUT/bgpd.pid}
LOG=${BGPD_LOG_FILE:-$OPENBGPD_OUT/bgpd.log}
[[ -x "$BIN" ]] || { echo "missing OpenBGPD binary: $BIN" >&2; exit 2; }
version=$("$BIN" -V 2>&1)
[[ "$version" == "OpenBGPD 9.3" ]] || { echo "version assertion failed: $version" >&2; exit 2; }
"$BIN" -d -f "$OPENBGPD_ROOT/bgpd.conf" >"$LOG" 2>&1 &
echo $! > "$PIDFILE"
for _ in $(seq 1 100); do
  if ! kill -0 "$(cat "$PIDFILE")" 2>/dev/null; then
    cat "$LOG" >&2
    exit 1
  fi
  if ss -H -ltn 'sport = :1179' | grep -q LISTEN && \
     grep -qF 'neighbor 127.0.0.1: state change Idle -> Active' "$LOG"; then
    echo "OpenBGPD 9.3 ready on 127.0.0.1:1179"
    exit 0
  fi
  sleep 0.1
done
cat "$LOG" >&2
echo "OpenBGPD TCP listener readiness timeout" >&2
exit 1
