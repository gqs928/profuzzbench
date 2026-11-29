#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO="$ROOT/tools/go/bin/go"
SRC="$ROOT/source/gobgp-4.11.0"
if [[ ! -x "$GO" ]]; then
  mkdir -p "$ROOT/tools"
  tar -xzf "$ROOT/tools/go1.25.5.linux-amd64.tar.gz" -C "$ROOT/tools"
fi
export GOTOOLCHAIN=local GOPROXY=${GOPROXY:-https://goproxy.cn,direct}
mkdir -p "$ROOT/results"
cd "$SRC"
"$GO" version | tee "$ROOT/results/go-version.txt"
"$GO" test ./pkg/packet/bgp -run '^$' -count=1 2>&1 | tee "$ROOT/results/build.log"
