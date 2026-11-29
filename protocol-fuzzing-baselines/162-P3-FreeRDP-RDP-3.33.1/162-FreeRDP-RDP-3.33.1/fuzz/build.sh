#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

export LD_LIBRARY_PATH="$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
work/sysroot/usr/bin/cmake --build work/build-shared --target TestFuzzCoreClient -j2
