#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO=${GO:-$(command -v go || true)}
if [[ -z "$GO" ]]; then
  echo 'go 1.18 or newer is required' >&2
  exit 2
fi
mkdir -p "$ROOT/build/source" "$ROOT/build-logs"
tar -xzf "$ROOT/upstream/go-zookeeper-v1.0.4.tar.gz" -C "$ROOT/build/source" --strip-components=1
cp "$ROOT/harness/fuzz_test.go" "$ROOT/build/source/fuzz_test.go"
"$GO" -C "$ROOT/build/source" test -run='^$' -fuzz=FuzzDecodeReply -fuzztime=1x -parallel=1 ./... 2>&1 | tee "$ROOT/build-logs/fuzz-build-smoke.log"
