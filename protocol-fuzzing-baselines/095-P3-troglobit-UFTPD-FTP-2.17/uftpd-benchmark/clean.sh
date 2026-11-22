#!/bin/bash
set -euo pipefail
root="${FTPSHARE:-/opt/ftproot}"
mkdir -p "$root"
find "$root" -mindepth 1 -delete
printf 'This is a fixed FTP benchmark file.\n' > "$root/test.txt"
mkdir -p "$root/testdir"
rm -f /tmp/uftpd.pid
