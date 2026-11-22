#!/usr/bin/env python3
"""Generate deterministic SNMP BER seed corpus from one upstream test vector and protocol shapes."""
from __future__ import annotations

import hashlib
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "source/net-snmp-5.9.5.2/testing/fulltests/unit-tests/T105trap_parse_clib.c"
SOURCE_SEEDS = ROOT / "seeds/source-seeds"
CORPUS = ROOT / "seeds/corpus"
MANIFEST = ROOT / "seeds/SEED-MANIFEST.tsv"


def ber_length(n: int) -> bytes:
    if n < 0x80:
        return bytes([n])
    raw = n.to_bytes((n.bit_length() + 7) // 8, "big")
    if len(raw) > 4:
        raise ValueError("test seed exceeds four-byte BER length")
    return bytes([0x80 | len(raw)]) + raw


def tlv(tag: int, value: bytes) -> bytes:
    return bytes([tag]) + ber_length(len(value)) + value


def integer(value: int) -> bytes:
    if value < 0:
        length = 1
        while value < -(1 << (8 * length - 1)):
            length += 1
        raw = value.to_bytes(length, "big", signed=True)
    else:
        raw = value.to_bytes(max(1, (value.bit_length() + 7) // 8), "big")
        if raw[0] & 0x80:
            raw = b"\x00" + raw
    return tlv(0x02, raw)


def base128(value: int) -> bytes:
    digits = [value & 0x7F]
    value >>= 7
    while value:
        digits.append(0x80 | (value & 0x7F))
        value >>= 7
    return bytes(reversed(digits))


def oid(arcs: tuple[int, ...]) -> bytes:
    if len(arcs) < 2 or arcs[0] not in (0, 1, 2) or (arcs[0] < 2 and arcs[1] >= 40):
        raise ValueError(f"invalid OID arcs: {arcs}")
    body = base128(arcs[0] * 40 + arcs[1]) + b"".join(base128(a) for a in arcs[2:])
    return tlv(0x06, body)


SYS_DESCR = (1, 3, 6, 1, 2, 1, 1, 1, 0)
SYS_UPTIME = (1, 3, 6, 1, 2, 1, 1, 3, 0)
SNMP_TRAP_OID = (1, 3, 6, 1, 6, 3, 1, 1, 5, 1)


def varbind(name: tuple[int, ...], value_tlv: bytes) -> bytes:
    return tlv(0x30, oid(name) + value_tlv)


def varbind_list(*bindings: bytes) -> bytes:
    return tlv(0x30, b"".join(bindings))


def pdu(tag: int, bindings: bytes, request_id: int = 1, field2: int = 0, field3: int = 0) -> bytes:
    return tlv(tag, integer(request_id) + integer(field2) + integer(field3) + bindings)


def message(version: int, pdu_bytes: bytes, community: bytes = b"public") -> bytes:
    return tlv(0x30, integer(version) + tlv(0x04, community) + pdu_bytes)


def upstream_trap() -> bytes:
    source = SOURCE.read_text(encoding="utf-8")
    block = re.search(r"static\s+u_char\s+trap_pdu\[\]\s*=\s*\{(.*?)\};", source, re.S)
    if not block:
        raise RuntimeError("upstream T105 trap vector declaration not found")
    pairs = re.findall(r"\[\s*(\d+)\s*\]\s*=\s*0x([0-9a-fA-F]+)", block.group(1))
    if not pairs:
        raise RuntimeError("upstream T105 trap vector had no designated bytes")
    data = bytearray(max(int(index) for index, _ in pairs) + 1)
    for index, value in pairs:
        data[int(index)] = int(value, 16)
    return bytes(data)


def build_records() -> list[tuple[str, bytes, str]]:
    null = tlv(0x05, b"")
    bindings = varbind_list(varbind(SYS_DESCR, null))
    request_pdu = lambda tag: pdu(tag, bindings)
    records = [
        ("v1-get.sysdescr", message(0, request_pdu(0xA0)), "SNMPv1 GET, sysDescr.0, NULL value"),
        ("v1-getnext.sysdescr", message(0, request_pdu(0xA1)), "SNMPv1 GETNEXT"),
        ("v1-set-octets", message(0, pdu(0xA3, varbind_list(varbind(SYS_DESCR, tlv(0x04, b"bench"))))),
         "SNMPv1 SET with OCTET STRING"),
        ("v1-response-integer", message(0, pdu(0xA2, varbind_list(varbind(SYS_DESCR, integer(7))))),
         "SNMPv1 RESPONSE with INTEGER varbind"),
        ("v1-trap-upstream-T105", upstream_trap(), "Exact upstream Net-SNMP T105 parser test vector"),
        ("v2c-get", message(1, request_pdu(0xA0)), "SNMPv2c GET"),
        ("v2c-getnext", message(1, request_pdu(0xA1)), "SNMPv2c GETNEXT"),
        ("v2c-response-counter32", message(1, pdu(0xA2, varbind_list(varbind(SYS_UPTIME, tlv(0x41, b"\x01\x02\x03\x04"))))),
         "SNMPv2c RESPONSE with Counter32 value"),
        ("v2c-set-octets", message(1, pdu(0xA3, varbind_list(varbind(SYS_DESCR, tlv(0x04, b"set-value"))))),
         "SNMPv2c SET"),
        ("v2c-getbulk", message(1, pdu(0xA5, bindings, field2=0, field3=10)),
         "SNMPv2c GETBULK non-repeaters/max-repetitions"),
        ("v2c-inform", message(1, pdu(0xA6, bindings)), "SNMPv2c INFORM request"),
        ("v2c-trap", message(1, pdu(0xA7, bindings)), "SNMPv2c notification PDU"),
        ("v2c-report-tag", message(1, pdu(0xA8, bindings)), "REPORT PDU tag as parser-boundary input"),
        ("v2c-response-exception-values", message(1, pdu(0xA2, varbind_list(
            varbind(SYS_DESCR, tlv(0x80, b"")), varbind(SYS_UPTIME, tlv(0x81, b"")),
            varbind(SNMP_TRAP_OID, tlv(0x82, b""))))), "SNMPv2 exception syntax values"),
        ("v2c-response-counter64", message(1, pdu(0xA2, varbind_list(varbind(SYS_UPTIME, tlv(0x46, b"\x01\x00\x00\x00\x00\x00\x00\x00"))))),
         "SNMP Counter64 value"),
        ("v2c-response-multiple-varbinds", message(1, pdu(0xA2, varbind_list(
            varbind(SYS_DESCR, tlv(0x04, b"agent")), varbind(SYS_UPTIME, tlv(0x43, b"\x00\x00\x01\x00")),
            varbind(SNMP_TRAP_OID, oid(SNMP_TRAP_OID))))), "Several varbind syntax types in one list"),
        ("v2c-community-255", message(1, request_pdu(0xA0), b"C" * 255), "Community length boundary 255"),
        ("v2c-community-256", message(1, request_pdu(0xA0), b"D" * 256), "Community length boundary 256"),
        ("invalid-version-9", message(9, request_pdu(0xA0)), "Unsupported protocol version negative"),
        ("truncated-sequence", b"\x30\x82\x00\x20\x02\x01", "Truncated long-form outer BER length"),
        ("indefinite-length", b"\x30\x80\x02\x01\x01\x00\x00", "Indefinite BER length form"),
        ("long-length-overflow", b"\x30\x84\xff\xff\xff\xff", "Outer BER length exceeds available bytes"),
        ("wrong-pdu-tag", message(1, tlv(0xAF, b"\x02\x01\x01")), "Unknown PDU tag"),
        ("malformed-oid-varbind", message(1, pdu(0xA0, tlv(0x30, tlv(0x06, b"\x80")))),
         "Truncated base-128 OID arc"),
    ]
    return records


def main() -> None:
    SOURCE_SEEDS.mkdir(parents=True, exist_ok=True)
    if CORPUS.exists():
        shutil.rmtree(CORPUS)
    CORPUS.mkdir(parents=True)
    records = build_records()
    upstream_data = upstream_trap()
    (SOURCE_SEEDS / "T105trap_parse_clib.bin").write_bytes(upstream_data)
    rows = ["file\tbytes\tsha256\tbasis\n"]
    for stem, data, basis in records:
        name = stem + ".ber"
        (CORPUS / name).write_bytes(data)
        rows.append(f"{name}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}\t{basis}\n")
    MANIFEST.write_text("".join(rows), encoding="utf-8")
    print(f"corpus_count={len(records)}")
    print(f"upstream_seed_bytes={len(upstream_data)}")
    print(f"max_seed_bytes={max(len(data) for _, data, _ in records)}")


if __name__ == "__main__":
    main()
