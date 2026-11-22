#!/usr/bin/env python3
"""Send AFLNet queue datagrams to an isolated TFTP listener and preserve replies."""
import argparse
import hashlib
import json
import os
import socket
import subprocess
import time
from pathlib import Path

from smoke import ADDRESS, REQUEST, server_command

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", required=True)
    ap.add_argument("--output", required=True)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args()
    corpus = Path(args.corpus)
    output = Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    inputs = sorted(p for p in corpus.iterdir() if p.is_file())
    if args.limit:
        inputs = inputs[:args.limit]
    command = server_command()
    log_path = output.with_suffix(".server.log")
    with log_path.open("wb") as log:
        proc = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
        rows = []
        try:
            probe = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
            try:
                deadline = time.monotonic() + 10
                while True:
                    if proc.poll() is not None:
                        raise RuntimeError(f"server exited before replay: {proc.returncode}")
                    probe.sendto(REQUEST, ADDRESS)
                    probe.settimeout(0.25)
                    try:
                        probe.recvfrom(4096)
                        break
                    except socket.timeout:
                        if time.monotonic() >= deadline:
                            raise RuntimeError("listener readiness RRQ timed out")
            finally:
                probe.close()
            for path in inputs:
                data = path.read_bytes()
                sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
                sock.settimeout(0.2)
                row = {"name": path.name, "size": len(data), "sha256": hashlib.sha256(data).hexdigest()}
                try:
                    sock.sendto(data, ADDRESS)
                    try:
                        reply, peer = sock.recvfrom(65535)
                        row.update({"response_bytes": len(reply), "response_source_port": peer[1],
                                    "response_opcode": int.from_bytes(reply[:2], "big") if len(reply) >= 2 else None,
                                    "response_hex": reply[:256].hex()})
                    except socket.timeout:
                        row.update({"response_bytes": 0, "response_timeout": True})
                    row["sent"] = True
                    row["server_alive"] = proc.poll() is None
                    if not row["server_alive"]:
                        raise RuntimeError(f"server exited after input {path.name}: {proc.returncode}")
                except OSError as exc:
                    row.update({"sent": False, "error": repr(exc)})
                    raise
                finally:
                    sock.close()
                rows.append(row)
        finally:
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    proc.kill()
                    proc.wait()
    result = {"implementation": os.environ.get("TFTP_IMPL", "dnsmasq"),
              "target_command": command, "corpus": str(corpus), "input_count": len(rows),
              "sent_count": sum(bool(row.get("sent")) for row in rows),
              "responses": sum(row.get("response_bytes", 0) > 0 for row in rows),
              "timeouts": sum(bool(row.get("response_timeout")) for row in rows),
              "all_inputs_sent": len(rows) == len(inputs) and all(row.get("sent") for row in rows),
              "server_survived": all(row.get("server_alive") for row in rows), "cases": rows}
    output.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps({k: v for k, v in result.items() if k != "cases"}, indent=2))
    if not result["all_inputs_sent"] or not result["server_survived"]:
        raise SystemExit(1)

if __name__ == "__main__":
    main()
