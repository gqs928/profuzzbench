#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
docker rm -f netopeer2-netconf-2821-patched 2>/dev/null || true
docker image rm "$(cat "$ROOT/configs/image-tag.txt")"
