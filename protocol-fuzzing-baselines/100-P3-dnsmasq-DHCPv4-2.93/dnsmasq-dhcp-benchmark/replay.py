#!/usr/bin/env python3
"""Replay one-UDP-datagram DHCP inputs and classify transport outcomes."""
import argparse
import errno
import hashlib
import json
import socket
import subprocess
import time
from pathlib import Path

from dhcp_codec import dhcp_message_type
from smoke import ADDRESS, inform, server_command

MAX_UDP = 65507


def stop(proc):
    if proc.poll() is None:
        proc.terminate()
        try:
            proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            proc.kill(); proc.wait()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", required=True)
    ap.add_argument("--output", required=True)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args()
    corpus, output = Path(args.corpus), Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    inputs = sorted(p for p in corpus.iterdir() if p.is_file() and not p.name.startswith(".")
                    and p.name not in {"README.md", "SHA256SUMS"})
    if args.limit:
        inputs = inputs[:args.limit]
    command = server_command()
    rows = []
    with output.with_suffix(".server.log").open("wb") as log:
        proc = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        try:
            sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            sock.bind(("127.0.0.1", 68))
            deadline = time.monotonic() + 10
            ready = False
            while time.monotonic() < deadline:
                if proc.poll() is not None:
                    raise RuntimeError(f"dnsmasq exited before replay: {proc.returncode}")
                sock.sendto(inform(0xAA550001), ADDRESS)
                sock.settimeout(0.25)
                try:
                    response, _ = sock.recvfrom(8192)
                    if response[:1] == b"\x02" and dhcp_message_type(response) == 5:
                        ready = True
                        break
                except socket.timeout:
                    continue
            if not ready:
                raise RuntimeError("DHCPINFORM readiness probe did not receive a datagram")
            for path in inputs:
                data = path.read_bytes()
                row = {"name": path.name, "size": len(data), "sha256": hashlib.sha256(data).hexdigest()}
                if len(data) > MAX_UDP:
                    row.update({"sent": False, "transport_rejected": "payload_exceeds_ipv4_udp_limit",
                                "transport_errno": errno.EMSGSIZE, "server_alive": proc.poll() is None})
                    rows.append(row)
                    continue
                try:
                    sock.sendto(data, ADDRESS)
                    row["sent"] = True
                    sock.settimeout(0.05)
                    try:
                        reply, peer = sock.recvfrom(8192)
                        row.update({"response_bytes": len(reply), "response_source_port": peer[1],
                                    "response_xid": reply[4:8].hex() if len(reply) >= 8 else None,
                                    "response_message_type": dhcp_message_type(reply),
                                    "server_alive": proc.poll() is None})
                    except socket.timeout:
                        row.update({"response_bytes": 0, "response_timeout": True,
                                    "server_alive": proc.poll() is None})
                except OSError as exc:
                    row.update({"sent": False, "transport_error": repr(exc),
                                "transport_errno": exc.errno, "server_alive": proc.poll() is None})
                rows.append(row)
        finally:
            sock.close(); stop(proc)
    oversize = sum(r.get("transport_rejected") == "payload_exceeds_ipv4_udp_limit" for r in rows)
    transport_errors = sum("transport_error" in r for r in rows)
    result = {"target_command": command, "corpus": str(corpus), "input_count": len(rows),
              "sent_count": sum(bool(r.get("sent")) for r in rows), "oversize_rejected_count": oversize,
              "transport_error_count": transport_errors,
              "response_count": sum(r.get("response_bytes", 0) > 0 for r in rows),
              "timeout_count": sum(bool(r.get("response_timeout")) for r in rows),
              "server_survived": all(r.get("server_alive") for r in rows),
              "all_inputs_accounted": len(rows) == len(inputs) and all(
                  r.get("sent") or r.get("transport_rejected") == "payload_exceeds_ipv4_udp_limit"
                  or "transport_error" in r for r in rows), "cases": rows}
    output.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps({k: v for k, v in result.items() if k != "cases"}, indent=2))
    if not result["all_inputs_accounted"] or transport_errors or not result["server_survived"]:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
