#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")" && pwd)
tag=${IMAGE_TAG:-impacket-smb-native-fuzz-bench:0.13.1}
seconds=${1:-1800}; label=${2:-impacket-smb-30m-20261113}
out=${RUN_OUTDIR:-$root/results/$label}
seed=${FUZZ_SEED:-1}
[[ "$seconds" =~ ^[0-9]+$ ]] || exit 2
[[ "$seed" =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
mkdir -p "$out"
[[ -z "$(find "$out" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "run output directory must be empty: $out" >&2; exit 2; }
docker run --rm --network none --cpus 2 --memory 4g \
  -e FUZZ_SEED="$seed" -v "$out:/results" "$tag" \
  /opt/benchmark/run-container.sh /results "$seconds" "$seed"
