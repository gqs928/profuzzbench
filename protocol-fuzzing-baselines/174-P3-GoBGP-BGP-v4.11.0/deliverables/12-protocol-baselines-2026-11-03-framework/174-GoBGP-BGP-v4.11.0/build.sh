#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
command -v go >/dev/null || { echo 'Go 1.25 or newer is required' >&2; exit 69; }
(cd "$ROOT/source" && GOTOOLCHAIN=local GOPROXY="${GOPROXY:-https://goproxy.cn,direct}" go build -trimpath -o "$ROOT/build/gobgpd" ./cmd/gobgpd)
"$ROOT/build/gobgpd" --version > "$ROOT/build/gobgpd-version.txt" 2>&1
