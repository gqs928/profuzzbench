#!/usr/bin/env python3
from pathlib import Path
import sys


OUT = Path(__file__).parent / (sys.argv[1] if len(sys.argv) > 1 else "seeds")
OUT.mkdir(exist_ok=True)

seeds = {
    "done": bytes.fromhex("fd 00 00 00 00 00 00 00 00"),
    "doneproc": bytes.fromhex("fe 00 00 00 00 00 00 00 00"),
    "doneinproc": bytes.fromhex("ff 00 00 00 00 00 00 00 00"),
    "returnstatus": bytes.fromhex("79 00 00 00 00"),
    "order-empty": bytes.fromhex("a9 00 00"),
    "error-empty": bytes.fromhex("aa 00 00"),
    "info-empty": bytes.fromhex("ab 00 00"),
    "envchange-empty": bytes.fromhex("e3 00 00"),
    "loginack-empty": bytes.fromhex("ad 00 00 00"),
    "featureextack-empty": bytes.fromhex("ee ff"),
    "tabname-empty": bytes.fromhex("a4 00 00"),
    "colinfo-empty": bytes.fromhex("a5 00 00"),
    "colmetadata-zero": bytes.fromhex("81 00 00"),
    "row-empty": bytes.fromhex("d1"),
    "nbcrow-empty": bytes.fromhex("d2"),
    "unknown-token": bytes.fromhex("00"),
    "truncated-done": bytes.fromhex("fd 00"),
    "oversized-error": bytes.fromhex("aa ff ff 00"),
}

for name, data in seeds.items():
    (OUT / name).write_bytes(data)
