#!/usr/bin/env bash
set -euo pipefail

ROOT=/opt/profile
RESULTS=/results
REPLAY_TARGET=(dotnet /opt/fuzz-replay/FuzzTarget.dll)
FUZZ_TARGET=(dotnet /opt/fuzz/FuzzTarget.dll)

mkdir -p "$RESULTS"
mkdir -p /tmp/afl /tmp/dotnet-home /tmp/home

case "${1:-}" in
  preflight|formal)
    if [ "$1" = preflight ]; then
      OUT="$RESULTS/preflight-60s"
      DURATION=60
    else
      OUT="$RESULTS/formal"
      DURATION=1800
    fi
    if [ -e "$OUT" ]; then
      echo "results already exist: $OUT" >&2
      exit 2
    fi
    mkdir -p "$OUT"
    cp "$ROOT/build-tool-versions.txt" "$OUT/build-tool-versions.txt"
    cp "$ROOT/source/UPSTREAM.txt" "$OUT/UPSTREAM.txt"
    cp "$ROOT/seeds/SEED-MANIFEST.tsv" "$OUT/SEED-MANIFEST.tsv"
    cp "$ROOT/seeds/SEED-MANIFEST.tsv" "$OUT/initial-seed-replay.tsv"
    : > "$OUT/initial-seed-replay.log"
    "${REPLAY_TARGET[@]}" --replay-dir "$ROOT/seeds/corpus" \
      > "$OUT/initial-seed-replay.log" 2>&1
    awk -F '\t' 'BEGIN { print "file\tstatus" } /^OK\t/ { print $2 "\t" $3 } /^FAIL\t/ { print $2 "\tfail" }' \
      "$OUT/initial-seed-replay.log" > "$OUT/initial-seed-replay.tsv"

    printf 'duration_seconds=%s\n' "$DURATION" > "$OUT/run-method.txt"
    printf '%s\n' "AFL_SKIP_BIN_CHECK=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 afl-fuzz -V $DURATION -m none -t 1000+ -G 249 -i $ROOT/seeds/corpus -o $OUT/afl-output -- dotnet /opt/fuzz/FuzzTarget.dll" \
      > "$OUT/fuzz-command.txt"
    date -u +%Y-%m-%dT%H:%M:%S.%NZ > "$OUT/campaign-start-utc.txt"
    python3 -c 'import time; print(time.monotonic_ns())' > "$OUT/campaign-start-monotonic-ns.txt"
    set +e
    AFL_SKIP_BIN_CHECK=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_I_DONT_CARE_ABOUT_MISSING_CRASHES=1 \
      AFL_TMPDIR=/tmp/afl TMPDIR=/tmp \
      afl-fuzz -V "$DURATION" -m none -t 1000+ -G 249 \
        -i "$ROOT/seeds/corpus" -o "$OUT/afl-output" \
        -- "${FUZZ_TARGET[@]}" \
        > "$OUT/afl-fuzz.log" 2>&1
    FUZZER_RC=$?
    set -e
    printf '%s\n' "$FUZZER_RC" > "$OUT/fuzzer-exit-code.txt"
    date -u +%Y-%m-%dT%H:%M:%S.%NZ > "$OUT/campaign-end-utc.txt"
    python3 -c 'import time; print(time.monotonic_ns())' > "$OUT/campaign-end-monotonic-ns.txt"
    python3 - "$OUT/campaign-start-monotonic-ns.txt" "$OUT/campaign-end-monotonic-ns.txt" \
      > "$OUT/measured-duration-seconds.txt" <<'PY'
import sys
start = int(open(sys.argv[1]).read())
end = int(open(sys.argv[2]).read())
print(f"{(end - start) / 1_000_000_000:.6f}")
PY
    STATS="$OUT/afl-output/default/fuzzer_stats"
    if [ -f "$STATS" ]; then
      cp "$STATS" "$OUT/fuzzer_stats.txt"
    fi
    find "$OUT/afl-output/default/queue" -maxdepth 1 -type f ! -name README.txt -print0 \
      | sort -z | xargs -0 -r sha256sum > "$OUT/final-queue-SHA256SUMS.txt"
    set +e
    "${REPLAY_TARGET[@]}" --replay-dir "$OUT/afl-output/default/queue" \
      > "$OUT/final-queue-replay.log" 2>&1
    REPLAY_RC=$?
    set -e
    printf '%s\n' "$REPLAY_RC" > "$OUT/final-queue-replay-exit-code.txt"
    if [ -d "$OUT/afl-output/default/crashes" ]; then
      find "$OUT/afl-output/default/crashes" -maxdepth 1 -type f ! -name README.txt -print0 \
        | sort -z | xargs -0 -r sha256sum > "$OUT/crash-SHA256SUMS.txt"
      find "$OUT/afl-output/default/crashes" -maxdepth 1 -type f ! -name README.txt -printf '%f\n' \
        > "$OUT/crash-files.txt"
    else
      : > "$OUT/crash-SHA256SUMS.txt"
      : > "$OUT/crash-files.txt"
    fi
    if [ -d "$OUT/afl-output/default/hangs" ]; then
      find "$OUT/afl-output/default/hangs" -maxdepth 1 -type f ! -name README.txt -printf '%f\n' \
        > "$OUT/hang-files.txt"
    else
      : > "$OUT/hang-files.txt"
    fi
    CRASH_COUNT="$(wc -l < "$OUT/crash-files.txt")"
    HANG_COUNT="$(wc -l < "$OUT/hang-files.txt")"
    printf 'initial_seeds=%s\ninitial_seed_decoded=%s\ninitial_seed_rejected=%s\ninitial_seed_failures=%s\nfinal_queue=%s\nfinal_queue_decoded=%s\nfinal_queue_rejected=%s\nfinal_queue_replay_failures=%s\nfinal_queue_replay_exit_code=%s\ncrashes=%s\nhangs=%s\nfuzzer_exit_code=%s\n' \
      "$(awk 'END { print NR-1 }' "$ROOT/seeds/SEED-MANIFEST.tsv")" \
      "$(awk -F '\t' '$1=="OK" && $3=="decoded" {n++} END{print n+0}' "$OUT/initial-seed-replay.log")" \
      "$(awk -F '\t' '$1=="OK" && $3=="rejected" {n++} END{print n+0}' "$OUT/initial-seed-replay.log")" \
      "$(grep -c '^FAIL[[:space:]]' "$OUT/initial-seed-replay.log" || true)" \
      "$(wc -l < "$OUT/final-queue-SHA256SUMS.txt")" \
      "$(awk -F '\t' '$1=="OK" && $3=="decoded" {n++} END{print n+0}' "$OUT/final-queue-replay.log")" \
      "$(awk -F '\t' '$1=="OK" && $3=="rejected" {n++} END{print n+0}' "$OUT/final-queue-replay.log")" \
      "$(grep -c '^FAIL[[:space:]]' "$OUT/final-queue-replay.log" || true)" \
      "$REPLAY_RC" "$CRASH_COUNT" "$HANG_COUNT" "$FUZZER_RC" > "$OUT/result-summary.txt"
    if [ "$1" = preflight ] && { [ "$CRASH_COUNT" -gt 0 ] || [ "$HANG_COUNT" -gt 0 ]; }; then
      echo "preflight found crash/hang candidates; stop before formal campaign" >&2
      exit 1
    fi
    exit "$FUZZER_RC"
    ;;
  *)
    echo "usage: $0 preflight|formal" >&2
    exit 2
    ;;
esac
