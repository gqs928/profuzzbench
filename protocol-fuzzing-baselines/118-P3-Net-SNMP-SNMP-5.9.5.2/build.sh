#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-net-snmp-libfuzzer:5.9.5.2}
docker build --pull --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
