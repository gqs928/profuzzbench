#!/usr/bin/env python3
"""Isolated RFC 1350 RRQ smoke check for dnsmasq or tftp-hpa."""
import argparse
import json
import os
import socket
import subprocess
import time
from pathlib import Path

REQUEST = b"\x00\x01seed.txt\x00octet\x00"
ADDRESS = ("127.0.0.1", 69)

def server_command():
    impl = os.environ.get("TFTP_IMPL", "dnsmasq")
    if impl == "dnsmasq":
        return ["/opt/dnsmasq/sbin/dnsmasq", "--no-daemon", "--port=0",
                "--enable-tftp", "--tftp-single-port", "--tftp-root=/work/tftp-root",
                "--listen-address=127.0.0.1", "--no-resolv", "--no-hosts",
                "--user=root", "--log-facility=-"]
    if impl == "tftp-hpa":
        return ["/opt/tftp-hpa/sbin/in.tftpd", "--foreground", "--listen",
                "--address", "127.0.0.1:69", "--secure", "--stderr", "/work/tftp-root"]
    raise ValueError(f"unknown TFTP_IMPL={impl!r}")

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--output", required=True)
    args = ap.parse_args()
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    log = open(out.with_suffix(".server.log"), "wb")
    command = server_command()
    proc = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
    record = {"implementation": os.environ.get("TFTP_IMPL", "dnsmasq"), "target_command": command,
              "protocol": "TFTP/RFC 1350", "address": "127.0.0.1:69/udp", "request_hex": REQUEST.hex()}
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        deadline = time.monotonic() + 10
        response = None
        peer = None
        while time.monotonic() < deadline:
            if proc.poll() is not None:
                raise RuntimeError(f"server exited early with {proc.returncode}")
            sock.sendto(REQUEST, ADDRESS)
            sock.settimeout(0.25)
            try:
                response, peer = sock.recvfrom(4096)
                break
            except socket.timeout:
                continue
        if response is None:
            raise RuntimeError("no UDP response to valid seed.txt RRQ")
        opcode = int.from_bytes(response[:2], "big") if len(response) >= 2 else None
        record.update({"response_bytes": len(response), "response_opcode": opcode,
                       "response_source": [peer[0], peer[1]], "response_hex": response.hex(),
                       "server_alive": proc.poll() is None})
        if opcode not in (3, 5, 6):
            raise RuntimeError(f"unexpected TFTP response opcode {opcode}: {response[:80]!r}")
        if not record["server_alive"]:
            raise RuntimeError("TFTP target exited after the RRQ")
        record["passed"] = True
    except Exception as exc:
        record.update({"passed": False, "error": repr(exc), "server_exit": proc.poll()})
        out.write_text(json.dumps(record, indent=2) + "\n")
        raise
    finally:
        sock.close()
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
        log.close()
    out.write_text(json.dumps(record, indent=2) + "\n")
    print(json.dumps(record, indent=2))

if __name__ == "__main__":
    main()
