#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 SECONDS SEED LABEL" >&2; exit 2; fi
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SECONDS_REQUESTED=$1
SEED=$2
LABEL=$3
RESULTS_ROOT=${RESULTS_ROOT:-"$ROOT/results"}
OUT="$RESULTS_ROOT/$LABEL"
mkdir -p "$OUT"
{
    printf 'requested_seconds=%s\nseed=%s\nlabel=%s\n' "$SECONDS_REQUESTED" "$SEED" "$LABEL"
    printf 'source_version=OpenNTPD-7.9p1\nsource_sha256=%s\n' "$(sha256sum "$ROOT/source/openntpd-7.9p1.tar.gz" | cut -d' ' -f1)"
    printf 'clang_version=%s\n' "$(clang --version | head -n 1)"
    printf 'start_utc=%s\n' "$(date -u +'%Y-%m-%dT%H:%M:%SZ')"
} > "$OUT/host-run-metadata.txt"
set +e
RESULTS_ROOT="$RESULTS_ROOT" "$ROOT/run-direct-campaign.sh" "$SECONDS_REQUESTED" "$SEED" "$LABEL"
STATUS=$?
set -e
printf 'campaign_exit_code=%s\nend_utc=%s\n' "$STATUS" "$(date -u +'%Y-%m-%dT%H:%M:%SZ')" >> "$OUT/host-run-metadata.txt"
exit "$STATUS"
