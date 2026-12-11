#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-tac-plus-benchmark:f4.0.4.32}
docker build --pull --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
