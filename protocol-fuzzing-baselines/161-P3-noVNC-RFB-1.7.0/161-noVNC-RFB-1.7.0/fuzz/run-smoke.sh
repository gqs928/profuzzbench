#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
SMOKE_DIR=${SMOKE_DIR:-results/smoke-$(date -u +%Y%m%dT%H%M%SZ)}
mkdir -p "$SMOKE_DIR/artifacts" "$SMOKE_DIR/corpus"
cp seeds/*.bin "$SMOKE_DIR/corpus/"
pnpm install --frozen-lockfile --dir fuzz
fuzz/node_modules/.bin/jazzer fuzz/fuzz-target.mjs "$SMOKE_DIR/corpus" -- \
    -runs=100 -max_len=65536 -artifact_prefix="$SMOKE_DIR/artifacts/" \
    2>&1 | tee "$SMOKE_DIR/smoke.log"
