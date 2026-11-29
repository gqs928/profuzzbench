#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
mkdir -p "$ROOT/seeds"
{
	printf '\043'
	head -c 47 /dev/zero
} > "$ROOT/seeds/login-response.bin"
sha256sum "$ROOT/seeds/login-response.bin" > "$ROOT/seeds.sha256"
