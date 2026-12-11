#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-mbedtls-4.2.0:run-entry-20261205}
docker build --pull --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
