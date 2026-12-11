#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
NODE_BIN=${NODE_BIN:-$(command -v node || true)}
if [[ -z "$NODE_BIN" || ! -x "$NODE_BIN" ]]; then echo "Node.js is missing; set NODE_BIN=/path/to/node" >&2; exit 69; fi
export PATH="$(dirname -- "$(realpath -- "$NODE_BIN")"):$PATH"
SMOKE_DIR=${SMOKE_DIR:-results/smoke-$(date -u +%Y%m%dT%H%M%SZ)}
mkdir -p "$SMOKE_DIR/artifacts" "$SMOKE_DIR/corpus" "$SMOKE_DIR/findings"
cp seeds/*.bin "$SMOKE_DIR/corpus/"
pnpm install --frozen-lockfile --dir fuzz
DIRECT_FINDINGS_DIR="$SMOKE_DIR/findings" fuzz/node_modules/.bin/jazzer fuzz/fuzz-target.mjs "$SMOKE_DIR/corpus" --disable_bug_detectors='ssrf' -- \
    -runs=100 -max_len=65536 -artifact_prefix="$SMOKE_DIR/artifacts/" \
    2>&1 | tee "$SMOKE_DIR/smoke.log"
