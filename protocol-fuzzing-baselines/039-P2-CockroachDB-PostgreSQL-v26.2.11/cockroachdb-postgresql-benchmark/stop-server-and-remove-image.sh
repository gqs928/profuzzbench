#!/usr/bin/env bash
set -Eeuo pipefail
IMAGE='cockroachdb/cockroach:v26.2.11@sha256:811e5001de2f003ca4539b03853d98e1fd79f70bf929393b17a645673f8d5f47'
IMAGE_ID=$(docker image inspect "$IMAGE" --format '{{.Id}}' 2>/dev/null || true)
docker rm -f cockroachdb-pg-2611 >/dev/null 2>&1 || true
docker image rm cockroachdb/cockroach:v26.2.11 >/dev/null 2>&1 || true
if [[ -n "$IMAGE_ID" ]]; then docker image rm "$IMAGE_ID" >/dev/null 2>&1 || true; fi
