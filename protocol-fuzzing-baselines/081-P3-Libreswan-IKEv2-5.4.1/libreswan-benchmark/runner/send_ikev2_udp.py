#!/usr/bin/env python3
"""Send one raw IKE datagram to Pluto and print the number of bytes sent."""
import argparse
from pathlib import Path
import socket

ap = argparse.ArgumentParser()
ap.add_argument("packet", type=Path)
ap.add_argument("destination", default="192.1.2.23")
ap.add_argument("--port", type=int, default=500)
args = ap.parse_args()
payload = args.packet.read_bytes()
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
    sent = sock.sendto(payload, (args.destination, args.port))
print(sent)
