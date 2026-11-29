#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
[[ $# -gt 0 ]] || { echo "missing namespace command" >&2; exit 2; }
STATE=$(mktemp -d /tmp/openbgpd-userns.XXXXXX)
trap 'rm -rf "$STATE"' EXIT
mkdir -p "$STATE/jail"
chmod 0755 "$STATE/jail"
sed "s|^root:[^:]*:0:0:[^:]*:[^:]*:|root:x:0:0:root:$STATE/jail:/bin/false|" /etc/passwd > "$STATE/passwd"
mount --make-rprivate /
mount --bind "$STATE/passwd" /etc/passwd
ip link set lo up
export OPENBGPD_ROOT="$ROOT"
export OPENBGPD_STATE="$STATE"
export OPENBGPD_OUT=${OPENBGPD_OUT:-$ROOT/results/current}
mkdir -p "$OPENBGPD_OUT"
export BGPD_BIN=${BGPD_BIN:-$ROOT/build/bgpd}
export BGPD_PID_FILE="$STATE/bgpd.pid"
export BGPD_LOG_FILE="$OPENBGPD_OUT/bgpd.log"
"$@"
