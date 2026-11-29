#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"
mkdir -p results/formal
./node_modules/.bin/jazzer fuzz_target.js seeds --sync -i source/package/lib -- \
  -max_total_time=1800 -max_len=4096 -timeout=10 -print_final_stats=1 \
  -artifact_prefix=results/formal/ 2>&1 | tee results/formal/console.log
