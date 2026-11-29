#!/usr/bin/env python3
import json
import os
import signal
import subprocess
import sys
import time
from pathlib import Path

if len(sys.argv) < 4:
    raise SystemExit("usage: campaign-wrapper.py SECONDS LOG COMMAND...")
seconds = float(sys.argv[1])
log_path = Path(sys.argv[2])
command = sys.argv[3:]
start_wall = time.time()
start = time.monotonic()
with log_path.open("wb") as log:
    proc = subprocess.Popen(command, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    deadline = start + seconds
    while proc.poll() is None and time.monotonic() < deadline:
        time.sleep(min(0.5, max(0, deadline - time.monotonic())))
    timed_out = proc.poll() is None
    if timed_out:
        proc.send_signal(signal.SIGINT)
        try:
            proc.wait(timeout=120)
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGTERM)
            try:
                proc.wait(timeout=10)
            except subprocess.TimeoutExpired:
                os.killpg(proc.pid, signal.SIGKILL)
                proc.wait()
    status = proc.returncode
elapsed = time.monotonic() - start
record = {"requested_seconds": seconds, "elapsed_seconds": round(elapsed, 3),
          "start_epoch": start_wall, "end_epoch": time.time(),
          "deadline_reached": timed_out, "exit_status": status, "command": command}
log_path.with_suffix(".supervisor.json").write_text(json.dumps(record, indent=2) + "\n")
print(json.dumps(record, indent=2))
if timed_out and elapsed < seconds:
    raise SystemExit("supervisor ended before requested duration")
if status not in (0, -signal.SIGINT, 130):
    raise SystemExit(status)
