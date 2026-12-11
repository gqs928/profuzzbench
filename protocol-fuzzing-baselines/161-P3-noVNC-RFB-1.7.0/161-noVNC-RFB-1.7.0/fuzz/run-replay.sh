#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
NODE_BIN=${NODE_BIN:-$(command -v node || true)}
if [[ -z "$NODE_BIN" || ! -x "$NODE_BIN" ]]; then echo "Node.js is missing; set NODE_BIN=/path/to/node" >&2; exit 69; fi
export PATH="$(dirname -- "$(realpath -- "$NODE_BIN")"):$PATH"
CORPUS_DIR=${CORPUS_DIR:-results/final-corpus-2026-11-27}
REPLAY_DIR=${REPLAY_DIR:-results/replay-$(date -u +%Y%m%dT%H%M%SZ)}
mkdir -p "$REPLAY_DIR/artifacts" "$REPLAY_DIR/findings"
pnpm install --frozen-lockfile --dir fuzz
DIRECT_FINDINGS_DIR="$REPLAY_DIR/findings" fuzz/node_modules/.bin/jazzer fuzz/fuzz-target.mjs "$CORPUS_DIR" --disable_bug_detectors='ssrf' -- \
    -runs=0 -max_len=65536 -artifact_prefix="$REPLAY_DIR/artifacts/" \
    2>&1 | tee "$REPLAY_DIR/replay.log"
