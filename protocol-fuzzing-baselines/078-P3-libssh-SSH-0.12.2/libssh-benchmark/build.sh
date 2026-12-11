#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-libssh-0.12.2:baseline}
docker build --pull --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
