#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
GO="${GO:-go}"
"$ROOT/prepare-source.sh"
SRC="$ROOT/source/grpc-go-1.85.0"
mkdir -p "$ROOT/results"
export GOTOOLCHAIN=local GOMAXPROCS=1
export GOCACHE="${GOCACHE:-$ROOT/results/go-cache}"
export GOMODCACHE="${GOMODCACHE:-$ROOT/results/go-mod-cache}"
mkdir -p "$GOCACHE" "$GOMODCACHE"
"$GO" version > "$ROOT/results/go-version.txt"
cd "$SRC"
"$ROOT/run-limited.sh" "$GO" test -c -o "$ROOT/results/transport.test" ./internal/transport
sha256sum "$ROOT/results/transport.test" > "$ROOT/results/transport.test.sha256"
printf 'Compiled gRPC-Go transport parser test binary: %s\n' "$ROOT/results/transport.test"
