#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-open5gs-diameter-libfuzzer:2.8.0}
docker build --pull --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
