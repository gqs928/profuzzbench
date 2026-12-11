#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-kerby-2.1.2:run-entry-20261205}
docker build --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"
