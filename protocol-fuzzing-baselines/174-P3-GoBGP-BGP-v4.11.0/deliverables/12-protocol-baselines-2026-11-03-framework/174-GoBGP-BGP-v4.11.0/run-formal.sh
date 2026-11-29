#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO="$ROOT/tools/go/bin/go"
SRC="$ROOT/source/gobgp-4.11.0"
RUN=${RUN_DIR:-"$ROOT/results/formal-20261128"}
mkdir -p "$RUN"
export GOTOOLCHAIN=local GOPROXY=https://goproxy.cn,direct GOMAXPROCS=2
cd "$SRC"
"$GO" test ./pkg/packet/bgp -run '^$' -fuzz '^FuzzBaselineParseBGPMessage$' \
  -fuzztime=1800s -parallel=2 -timeout=1860s -v 2>&1 | tee "$RUN/formal.log"
