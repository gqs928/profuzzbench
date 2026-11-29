#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
RUN=${RUN_DIR:-"$ROOT/results/smoke-20261128"}
mkdir -p "$RUN"
export RUN_DIR="$RUN"
trap 'bash "$ROOT/stop-bird.sh" || true' EXIT
python3 - "$ROOT/seeds" "$RUN/smoke.json" <<'PY'
import json, os, socket, subprocess, sys, time
from pathlib import Path
seeds = Path(sys.argv[1])
root = seeds.parent
results = []
for path in sorted(seeds.glob("*.bin")):
    subprocess.run(["bash", str(root / "reset-bird.sh")], env=os.environ,
                   check=True, stdout=subprocess.DEVNULL)
    with socket.socket() as sock:
        sock.settimeout(3)
        sock.connect(("127.0.0.1", 179))
        sock.settimeout(1)
        time.sleep(0.05)
        try: greeting = sock.recv(4096)
        except TimeoutError: greeting = b""
        sock.sendall(path.read_bytes())
        try: response = sock.recv(4096)
        except TimeoutError: response = b""
        results.append({"seed": path.name, "greeting_bytes": len(greeting),
                        "response_bytes": len(response)})
Path(sys.argv[2]).write_text(json.dumps(results, indent=2) + "\n")
if any(item["greeting_bytes"] == 0 for item in results):
    raise SystemExit("BIRD sent no OPEN greeting for at least one seed")
print(f"completed {len(results)} BGP seed connections")
PY
kill -0 "$(cat "$RUN/bird.pid")"
