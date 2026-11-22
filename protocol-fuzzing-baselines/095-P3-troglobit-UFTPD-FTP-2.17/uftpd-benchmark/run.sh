#!/bin/bash
set -uo pipefail
RESULT=${1:-/results/uftpd-95-formal}
DURATION=${2:-1800}
PORT=${FTP_PORT:-2121}
mkdir -p "$RESULT"
printf '%s\n' "$(date -u +%FT%TZ)" > "$RESULT/run-start-utc.txt"
cp /opt/uftpd-install/BUILD-LOCK.txt "$RESULT/build-lock.txt"
cp /opt/uftpd-install/SOURCE-SHA256SUMS "$RESULT/source-sha256sums.txt"
cp /opt/uftpd-benchmark/seeds/SHA256SUMS "$RESULT/seed-manifest.txt"
(cd /opt/uftpd-benchmark/seeds && sha256sum -c SHA256SUMS) > "$RESULT/pre-seed-check.txt" || exit 20
python3 /opt/uftpd-benchmark/smoke.py > "$RESULT/pre-smoke.json" || exit 21
python3 /opt/uftpd-benchmark/replay.py /opt/uftpd-benchmark/seeds --port "$PORT" --out "$RESULT/pre-seed-replay.json" > "$RESULT/pre-seed-replay-summary.json" || exit 22
mkdir -p "$RESULT/aflnet-out"
start_ns=$(python3 -c 'import time; print(time.monotonic_ns())')
printf '%s\n' "$start_ns" > "$RESULT/campaign-start-monotonic-ns.txt"
printf 'duration_seconds=%s\n' "$DURATION" > "$RESULT/run-method.txt"
printf '%s\n' "/opt/aflnet/afl-fuzz -d -i /opt/uftpd-benchmark/seeds -x /opt/uftpd-benchmark/ftp.dict -o $RESULT/aflnet-out -N tcp://127.0.0.1/$PORT -P FTP -D 10000 -m none -E -K -q 3 -s 3 -c /opt/uftpd-benchmark/clean.sh /opt/uftpd/src/uftpd -n -o ftp=$PORT,tftp=0,writable -p /tmp/uftpd.pid /opt/ftproot" > "$RESULT/aflnet-command.txt"
set +e
timeout -k 10s "${DURATION}s" /opt/aflnet/afl-fuzz -d -i /opt/uftpd-benchmark/seeds -x /opt/uftpd-benchmark/ftp.dict -o "$RESULT/aflnet-out" -N "tcp://127.0.0.1/$PORT" -P FTP -D 10000 -m none -E -K -q 3 -s 3 -c /opt/uftpd-benchmark/clean.sh /opt/uftpd/src/uftpd -n -o "ftp=$PORT,tftp=0,writable" -p /tmp/uftpd.pid /opt/ftproot > "$RESULT/aflnet.log" 2>&1
fuzz_rc=$?
set -e
printf '%s\n' "$fuzz_rc" > "$RESULT/fuzzer-exit-code.txt"
end_ns=$(python3 -c 'import time; print(time.monotonic_ns())')
printf '%s\n' "$end_ns" > "$RESULT/campaign-end-monotonic-ns.txt"
python3 - "$start_ns" "$end_ns" "$RESULT/campaign-duration-seconds.txt" <<'PY'
import sys
from pathlib import Path
Path(sys.argv[3]).write_text(f'{(int(sys.argv[2])-int(sys.argv[1]))/1e9:.3f}\n')
PY
if [ ! -s "$RESULT/aflnet-out/fuzzer_stats" ]; then exit 30; fi
cp "$RESULT/aflnet-out/fuzzer_stats" "$RESULT/fuzzer-stats.txt"
set +e
python3 /opt/uftpd-benchmark/replay.py "$RESULT/aflnet-out/replayable-queue" --port "$PORT" --out "$RESULT/queue-replay.json" > "$RESULT/queue-replay-summary.json"
replay_rc=$?
set -e
printf '%s\n' "$replay_rc" > "$RESULT/queue-replay-exit-code.txt"
python3 /opt/uftpd-benchmark/smoke.py > "$RESULT/post-smoke.json"
(cd /opt/uftpd-benchmark/seeds && sha256sum -c SHA256SUMS) > "$RESULT/post-seed-check.txt"
printf '%s\n' "$(date -u +%FT%TZ)" > "$RESULT/run-end-utc.txt"
exit 0
