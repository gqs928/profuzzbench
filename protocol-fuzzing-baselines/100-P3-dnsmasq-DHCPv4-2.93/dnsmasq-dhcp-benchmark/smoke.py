#!/usr/bin/env python3
"""Isolated DHCPINFORM/ACK smoke for the dnsmasq DHCPv4 target."""
import argparse
import json
import socket
import subprocess
import time
from pathlib import Path

from dhcp_codec import dhcp_message_type, packet

ADDRESS = ("127.0.0.1", 67)


def server_command():
    return ["/opt/dnsmasq/sbin/dnsmasq", "--no-daemon", "--port=0",
            "--interface=lo", "--bind-interfaces", "--listen-address=127.0.0.1",
            "--dhcp-range=127.0.0.2,127.0.0.10,255.0.0.0,1h",
            "--dhcp-authoritative", "--dhcp-leasefile=/tmp/dnsmasq-dhcp.leases",
            "--no-resolv", "--no-hosts", "--user=root", "--log-facility=-"]


def inform(xid=0xAA550001):
    return packet(8, xid=xid, ciaddr="127.0.0.1", extra_options=[(55, b"\x01\x03\x06")])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--output", required=True)
    args = ap.parse_args()
    output = Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    command = server_command()
    record = {"target_command": command, "protocol": "DHCPv4/RFC 2131",
              "address": "127.0.0.1:67/udp", "client_source": "127.0.0.1:68/udp",
              "request_hex": inform().hex(), "expected_response_type": 5}
    with output.with_suffix(".server.log").open("wb") as log:
        proc = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        try:
            sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            sock.bind(("127.0.0.1", 68))
            deadline = time.monotonic() + 10
            response = peer = None
            while time.monotonic() < deadline:
                if proc.poll() is not None:
                    raise RuntimeError(f"dnsmasq exited early: {proc.returncode}")
                sock.sendto(inform(), ADDRESS)
                sock.settimeout(0.25)
                try:
                    response, peer = sock.recvfrom(8192)
                    if dhcp_message_type(response) == 5:
                        break
                    response = peer = None
                except socket.timeout:
                    continue
            if response is None or peer is None:
                raise RuntimeError("no DHCPACK response to valid DHCPINFORM")
            record.update({"response_bytes": len(response), "response_source": [peer[0], peer[1]],
                           "response_op": response[0], "response_xid": response[4:8].hex(),
                           "response_message_type": dhcp_message_type(response),
                           "response_hex": response[:320].hex(), "server_alive": proc.poll() is None})
            if response[0] != 2 or dhcp_message_type(response) != 5 or not record["server_alive"]:
                raise RuntimeError("response was not a live-server DHCPACK BOOTREPLY")
            record["passed"] = True
        except Exception as exc:
            record.update({"passed": False, "error": repr(exc), "server_exit": proc.poll()})
            output.write_text(json.dumps(record, indent=2) + "\n")
            raise
        finally:
            sock.close()
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    proc.kill(); proc.wait()
    output.write_text(json.dumps(record, indent=2) + "\n")
    print(json.dumps(record, indent=2))


if __name__ == "__main__":
    main()
