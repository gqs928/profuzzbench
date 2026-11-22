#!/usr/bin/env python3
"""Generate deterministic RFC 2131 DHCPv4 datagram parser seeds."""
from __future__ import annotations

import hashlib
from pathlib import Path

from dhcp_codec import packet

ROOT = Path(__file__).resolve().parent / "seeds"


def main() -> None:
    ROOT.mkdir(parents=True, exist_ok=True)
    cases = {
        "01-discover.raw": packet(1, xid=0xD1500001, extra_options=[
            (55, b"\x01\x03\x06\x0f\x1c\x33\x3a\x3b"), (61, b"\x01\x02\x00\x00\x00\x01")]),
        "02-selecting-request.raw": packet(3, xid=0xD1500002, extra_options=[
            (50, b"\x7f\x00\x00\x05"), (54, b"\x7f\x00\x00\x01"), (55, b"\x01\x03\x06")]),
        "03-inform-ciaddr.raw": packet(8, xid=0xD1500003, ciaddr="127.0.0.1", extra_options=[
            (55, b"\x01\x03\x06\x0f"), (61, b"\x01\x02\x00\x00\x00\x01")]),
        "04-release.raw": packet(7, xid=0xD1500004, ciaddr="127.0.0.5", extra_options=[
            (54, b"\x7f\x00\x00\x01"), (61, b"\x01\x02\x00\x00\x00\x01")]),
        "05-decline.raw": packet(4, xid=0xD1500005, extra_options=[
            (50, b"\x7f\x00\x00\x05"), (54, b"\x7f\x00\x00\x01")]),
        "06-vendor-host-options.raw": packet(1, xid=0xD1500006, extra_options=[
            (12, b"coap-benchmark"), (55, b"\x01\x03\x06\x0f"), (60, b"baseline-agent/1")]),
        "07-file-overload.raw": packet(1, xid=0xD1500007,
            extra_options=[(52, b"\x01"), (55, b"\x01\x03"), (60, b"overload-case")],
            file_field=b"\x35\x01\x01\xff"),
        "08-truncated-option-value.raw": packet(1, xid=0xD1500008,
            raw_options=b"\x35\x02\x01"),
        "09-cookie-missing.raw": packet(1, xid=0xD1500009, cookie=False,
            raw_options=b"\x35\x01\x01\xff"),
        "10-short-bootp.raw": b"\x01\x01\x06\x00\x00\x00\x00\x01",
    }
    for name, data in cases.items():
        (ROOT / name).write_bytes(data)
    rows = [f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}" for p in sorted(ROOT.glob("*.raw"))]
    (ROOT / "SHA256SUMS").write_text("\n".join(rows) + "\n", encoding="ascii")
    (ROOT / "README.md").write_text(
        "# dnsmasq DHCPv4 seeds\n\n"
        "Ten deterministic BOOTREQUEST datagrams follow RFC 2131 fixed-field and option framing: DISCOVER, REQUEST, INFORM, RELEASE, DECLINE, client/vendor fields, option overload, truncated TLV, missing magic cookie, and short BOOTP header. They are generated parser inputs, not packet captures.\n\n"
        "Regenerate with `python3 make-seeds.py`; verify with `sha256sum -c SHA256SUMS`. Each file is one UDP datagram.\n",
        encoding="utf-8",
    )
    print(f"generated={len(cases)}")


if __name__ == "__main__":
    main()
