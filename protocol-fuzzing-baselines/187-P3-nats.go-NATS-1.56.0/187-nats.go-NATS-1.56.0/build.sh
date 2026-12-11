#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
ARCHIVE="$ROOT/upstream/nats.go-1.56.0.tar.gz"
EXPECTED="bf532050a16e04455f3f0d64df9b2f541f977ea64a78a15683b9ebc640a35326"
ACTUAL="$(sha256sum "$ARCHIVE" | awk '{print $1}')"
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "nats.go source archive SHA-256 mismatch" >&2; exit 65; }
SRC="$ROOT/build/source"
mkdir -p "$SRC"
if [[ ! -f "$SRC/go.mod" ]]; then
  tar -xzf "$ARCHIVE" -C "$SRC" --strip-components=1
fi
cp "$ROOT/harness/natsgo_fuzz_test.go" "$SRC/baseline_fuzz_test.go"
printf 'source_sha256=%s\n' "$ACTUAL" > "$ROOT/build/source-verified.txt"
echo "Prepared nats.go 1.56.0 source and packaged fuzz target at $SRC"
