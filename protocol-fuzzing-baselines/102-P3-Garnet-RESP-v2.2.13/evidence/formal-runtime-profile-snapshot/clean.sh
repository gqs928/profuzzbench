#!/usr/bin/env bash
set -euo pipefail
# AFLNet -K restarts Garnet after each testcase. AOF/recovery are left disabled;
# the next process gets an empty in-memory store and a private temporary directory.
exit 0
