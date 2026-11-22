#!/usr/bin/env bash
set -u -o pipefail

MODE="${1:-preflight}"
case "$MODE" in
  preflight) OUT=/results/preflight-60s; DURATION=60 ;;
  formal) OUT=/results/formal; DURATION=1800 ;;
  *) echo "usage: run-in-container.sh preflight|formal" >&2; exit 2 ;;
esac

mkdir -p "$OUT"
python3 /opt/profile/make-seeds.py \
  --source /opt/profile/seeds/source-corpus \
  --out "$OUT/initial-corpus"
cp -a "$OUT/initial-corpus" "$OUT/corpus"

python3 /opt/profile/replay_corpus.py \
  --binary /usr/local/bin/fuzzoutstation \
  --corpus "$OUT/initial-corpus" \
  --out "$OUT/initial-seed-replay.tsv" \
  --timeout 5
SEED_RC=$?

cat > "$OUT/run-method.txt" <<'EOF'
Backend: upstream LLVMFuzzerTestOneInput entry point in tests/fuzz/fuzzoutstation.cpp, driven by LLVM libFuzzer.
Input unit: one raw DNP3 link-layer byte stream per fuzz iteration; upstream harness instantiates a fresh OutstationTestObject and MockLowerLayer in-process.
Transport scope: no TCP listener or network session; results cover the OpenDNP3 outstation parser/state machine reachable from this in-process harness.
EOF

if [ "$SEED_RC" -ne 0 ]; then
  echo "seed_replay_failed=$SEED_RC" > "$OUT/preflight-gate.txt"
  exit "$SEED_RC"
fi

python3 /opt/profile/run_campaign.py \
  --binary /usr/local/bin/fuzzoutstation \
  --corpus "$OUT/corpus" \
  --out "$OUT" \
  --duration "$DURATION" \
  --max-len 2048
FUZZ_RC=$?

python3 /opt/profile/replay_corpus.py \
  --binary /usr/local/bin/fuzzoutstation \
  --corpus "$OUT/corpus" \
  --out "$OUT/final-queue-replay.tsv" \
  --timeout 5
QUEUE_RC=$?

printf 'seed_replay_exit=%s\nfuzzer_exit=%s\nfinal_queue_replay_exit=%s\n' \
  "$SEED_RC" "$FUZZ_RC" "$QUEUE_RC" > "$OUT/gate-status.txt"
test "$FUZZ_RC" -eq 0 && test "$QUEUE_RC" -eq 0
