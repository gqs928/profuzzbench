#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-heimdal-7.8.0:run-entry-20261205}
PULL_FLAG=()
if [[ ${PULL_BASE_IMAGE:-0} == 1 ]]; then PULL_FLAG+=(--pull); fi
docker build "${PULL_FLAG[@]}" --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
