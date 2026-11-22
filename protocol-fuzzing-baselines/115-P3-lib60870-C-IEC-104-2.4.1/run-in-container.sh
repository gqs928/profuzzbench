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
  --upstream /opt/upstream/lib60870-C \
  --out "$OUT/initial-corpus"
diff -r /opt/profile/seeds/seed-corpus "$OUT/initial-corpus"
cp -a "$OUT/initial-corpus" "$OUT/corpus"

python3 /opt/profile/replay_corpus.py \
  --binary /usr/local/bin/fuzz_asdu \
  --corpus "$OUT/initial-corpus" \
  --out "$OUT/initial-seed-replay.tsv" \
  --timeout 5
SEED_RC=$?

cat > "$OUT/run-method.txt" <<'EOF'
Backend: in-repository LLVMFuzzerTestOneInput wrapper driven by LLVM libFuzzer.
Input unit: one raw IEC 60870-5 ASDU byte string parsed in-process by lib60870-C v2.4.1 public CS101_ASDU APIs.
Scope: ASDU buffer parser and information-object decoding; no TCP listener, IEC 104 APCI framing, or end-to-end client/server state machine.
Seed provenance: deterministic synthetic seeds from this pinned source release's fixed-width parser table and upstream application-layer test defaults; not an upstream corpus or packet capture.
Seed coverage: fixed-width information-object type cases, multi-object/sequence forms, variable-length F_SG_NA_1 LOS boundaries, and parser-negative inputs.
Build instrumentation: target library and wrapper compiled with Clang libFuzzer coverage, ASan, and UBSan.
EOF

if [ "$SEED_RC" -ne 0 ]; then
  echo "seed_replay_failed=$SEED_RC" > "$OUT/gate-status.txt"
  exit "$SEED_RC"
fi

python3 /opt/profile/run_campaign.py \
  --binary /usr/local/bin/fuzz_asdu \
  --corpus "$OUT/corpus" \
  --out "$OUT" \
  --duration "$DURATION" \
  --max-len 2048
FUZZ_RC=$?

python3 /opt/profile/replay_corpus.py \
  --binary /usr/local/bin/fuzz_asdu \
  --corpus "$OUT/corpus" \
  --out "$OUT/final-queue-replay.tsv" \
  --timeout 5
QUEUE_RC=$?

printf 'seed_replay_exit=%s\nfuzzer_exit=%s\nfinal_queue_replay_exit=%s\n' \
  "$SEED_RC" "$FUZZ_RC" "$QUEUE_RC" > "$OUT/gate-status.txt"
test "$FUZZ_RC" -eq 0 && test "$QUEUE_RC" -eq 0
