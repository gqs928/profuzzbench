#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
CORPUS_DIR=${CORPUS_DIR:-results/final-corpus-2026-11-27}
REPLAY_DIR=${REPLAY_DIR:-results/replay-$(date -u +%Y%m%dT%H%M%SZ)}
mkdir -p "$REPLAY_DIR/artifacts"
pnpm install --frozen-lockfile --dir fuzz
fuzz/node_modules/.bin/jazzer fuzz/fuzz-target.mjs "$CORPUS_DIR" -- \
    -runs=0 -max_len=65536 -artifact_prefix="$REPLAY_DIR/artifacts/" \
    2>&1 | tee "$REPLAY_DIR/replay.log"
