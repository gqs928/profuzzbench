#!/usr/bin/env python3
import ipaddress
import struct
from pathlib import Path

root = Path(__file__).resolve().parent
seeds = root / "seeds"
seeds.mkdir(exist_ok=True)
body = bytes(20)
ospf = struct.pack("!BBHIIHH8s", 2, 1, 44, 0x01010101, 0, 0, 0, bytes(8)) + body
for name, destination in (("hello-all-routers", "224.0.0.5"),
                          ("hello-all-dr", "224.0.0.6")):
    ip = struct.pack("!BBHHHBBH4s4s", 0x45, 0, 20 + len(ospf), 1, 0, 1, 89, 0,
                     ipaddress.IPv4Address("192.0.2.1").packed,
                     ipaddress.IPv4Address(destination).packed)
    (seeds / f"{name}.bin").write_bytes(ip + ospf)
