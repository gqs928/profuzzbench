#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
command -v node >/dev/null 2>&1 || { echo 'Node.js 22 or newer is required' >&2; exit 69; }
command -v pnpm >/dev/null 2>&1 || { echo 'pnpm 11 or newer is required' >&2; exit 69; }
pnpm install --frozen-lockfile --dir "$ROOT"
