#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -lt 1 || $# -gt 3 ]]; then echo "usage: $0 OUTPUT_DIRECTORY [FUZZ_SECONDS [SEED]]" >&2; exit 2; fi
OUT=$1; DURATION=${2:-5}; SEED=${3:-142}
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration must be positive and seed non-negative" >&2; exit 2; }
case "$OUT" in /tmp/*|/*) ;; *) echo "output directory must be absolute" >&2; exit 2;; esac
mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
BUILD_ROOT=${WOLFSSL_DIRECT_BUILD:-/tmp/wolfssl-142-direct-20261207}
SERVER="$BUILD_ROOT/direct_tls_server"; CERT="$BUILD_ROOT/server.crt"; KEY="$BUILD_ROOT/server.key"
PORT=${WOLFSSL_DIRECT_PORT:-2444}; SERVER_PID=
cleanup() { if [[ -n "$SERVER_PID" ]] && kill -0 "$SERVER_PID" 2>/dev/null; then kill -TERM "$SERVER_PID" 2>/dev/null || true; wait "$SERVER_PID" || true; fi; }
trap cleanup EXIT INT TERM
for file in "$SERVER" "$CERT" "$KEY"; do [[ -f "$file" ]] || { echo "missing direct server asset: $file" >&2; exit 1; }; done
[[ -x "$SERVER" ]] || { echo "server is not executable: $SERVER" >&2; exit 1; }
"$SERVER" "$CERT" "$KEY" "$PORT" >"$OUT/server.log" 2>&1 & SERVER_PID=$!
ready=0
for _ in $(seq 1 100); do
  if grep -q '^READY ' "$OUT/server.log" 2>/dev/null; then ready=1; break; fi
  if ! kill -0 "$SERVER_PID" 2>/dev/null; then break; fi
  sleep 0.05
done
if [[ $ready -ne 1 ]]; then cat "$OUT/server.log" >&2; echo "wolfSSL loopback server failed to become ready" >&2; exit 1; fi
python3 - "$PORT" >"$OUT/handshake.json" 2>"$OUT/handshake.stderr" <<'PY'
import json, socket, ssl, sys
ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
ctx.minimum_version = ssl.TLSVersion.TLSv1_2; ctx.maximum_version = ssl.TLSVersion.TLSv1_2
ctx.check_hostname = False; ctx.verify_mode = ssl.CERT_NONE
with socket.create_connection(("127.0.0.1", int(sys.argv[1])), timeout=3) as raw:
    with ctx.wrap_socket(raw, server_hostname="localhost") as tls:
        print(json.dumps({"tls_version": tls.version(), "cipher": tls.cipher()[0], "peer": "127.0.0.1"}))
PY
python3 "$ROOT/fuzz/direct_tls_fuzz.py" --host 127.0.0.1 --port "$PORT" \
  --seconds "$DURATION" --seed "$SEED" --summary-only --log "$OUT/events.jsonl" \
  >"$OUT/fuzz.stdout" 2>"$OUT/fuzz.stderr"
if ! kill -0 "$SERVER_PID" 2>/dev/null; then
  wait "$SERVER_PID" || server_status=$?
  SERVER_PID=
  echo "wolfSSL loopback server exited during fuzzing (status ${server_status:-unknown})" >&2
  cat "$OUT/server.log" >&2
  exit 1
fi
cleanup
set +e
wait "$SERVER_PID"
server_status=$?
set -e
SERVER_PID=
cat "$OUT/server.log" > "$OUT/server.final.log"
[[ $server_status -eq 0 ]] || { echo "wolfSSL loopback server exit status: $server_status" >&2; exit 1; }
python3 - "$OUT" <<'PY'
import json, pathlib, re, sys
out = pathlib.Path(sys.argv[1])
summary = json.loads((out / "events.jsonl.summary.json").read_text())
handshake = json.loads((out / "handshake.json").read_text())
server = (out / "server.final.log").read_text()
match = re.search(r"FINAL connections=(\d+) handshakes=(\d+) rejected=(\d+)", server)
if handshake.get("tls_version") != "TLSv1.2" or not match or int(match.group(2)) < 1:
    raise SystemExit("real TLS handshake/server completion evidence missing")
if summary["requests"] < 1 or summary["handshake_records"] < 1:
    raise SystemExit("mutated ClientHello traffic did not produce handshake records")
if summary["timeouts"] or summary["connection_errors"]:
    raise SystemExit("direct TLS run had timeouts or connection errors")
PY
cat "$OUT/handshake.json"; cat "$OUT/fuzz.stdout"
