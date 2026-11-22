#!/usr/bin/env python3
"""Build deterministic ASDU seeds from the pinned lib60870-C parser table."""
from __future__ import annotations

import argparse
import hashlib
import re
from pathlib import Path


def parse_type_ids(header: str) -> dict[str, int]:
    match = re.search(r"typedef\s+enum\s*\{(.*?)\}\s*IEC60870_5_TypeID", header, re.S)
    if not match:
        raise ValueError("could not find IEC60870_5_TypeID enum")
    return {name: int(number) for name, number in
            re.findall(r"\b([A-Z][A-Z0-9_]*)\s*=\s*(\d+)", match.group(1))}


def parse_fixed_widths(parser_c: str) -> list[tuple[int, str, int]]:
    start = parser_c.find("getElementDataSize(")
    if start < 0:
        raise ValueError("could not find version's getElementDataSize parser table")
    end = parser_c.find("\n}", start)
    if end < 0:
        raise ValueError("could not find end of getElementDataSize")
    body = parser_c[start:end]
    current = None
    found: list[tuple[str, int]] = []
    for line in body.splitlines():
        case = re.search(r"case\s+([A-Z][A-Z0-9_]*)\s*:", line)
        if case:
            current = case.group(1)
        size = re.search(r"return\s+(-?\d+)\s*;", line)
        if size and current:
            found.append((current, int(size.group(1))))
            current = None
    return [(tid, name, width) for name, width in found if width >= 0 and (tid := _TYPE_IDS[name]) is not None]


_TYPE_IDS: dict[str, int] = {}


def cause_of_transmission(type_id: int) -> int:
    if type_id == 70:  # end of initialization
        return 4
    if 45 <= type_id <= 64:  # control/command information objects
        return 6
    if type_id == 102:  # read command
        return 5
    if 100 <= type_id <= 107 or 110 <= type_id <= 113:
        return 6
    if 120 <= type_id <= 127:  # file-transfer information objects
        return 13
    return 3  # spontaneous measurement/monitoring information objects


def asdu_raw(type_id: int, vsq: int, payload: bytes, cot: int | None = None) -> bytes:
    # Default widths match upstream tests: COT=2, CA=2, IOA=3.
    if cot is None:
        cot = cause_of_transmission(type_id)
    return bytes((type_id, vsq, cot, 0, 1, 0)) + payload


def asdu(type_id: int, vsq: int, data: bytes, cot: int | None = None) -> bytes:
    return asdu_raw(type_id, vsq, bytes((1, 0, 0)) + data, cot)


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--upstream", type=Path, required=True,
                        help="extracted lib60870-C source directory from v2.4.1")
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    global _TYPE_IDS
    header_path = args.upstream / "src/inc/api/iec60870_common.h"
    parser_path = args.upstream / "src/iec60870/cs101/cs101_asdu.c"
    _TYPE_IDS = parse_type_ids(header_path.read_text(encoding="utf-8"))
    widths = parse_fixed_widths(parser_path.read_text(encoding="utf-8"))
    if not widths:
        raise SystemExit("no fixed-width parser cases found")

    args.out.mkdir(parents=True, exist_ok=True)
    if any(args.out.iterdir()):
        raise SystemExit(f"seed output must be empty: {args.out}")
    records: list[tuple[str, bytes, str]] = []

    for type_id, type_name, width in widths:
        # Distinct, deterministic field pattern; the first IOA is 1.
        payload = bytes((i * 37 + type_id) & 0xff for i in range(width))
        cot = cause_of_transmission(type_id)
        records.append((f"fixed-width-{type_id:03d}-{type_name}.asdu", asdu(type_id, 1, payload, cot),
                        f"fixed-width {type_name} payload={width}, COT={cot}"))

    # Multi-object and sequence layouts are used in the upstream type dispatch.
    for type_id, type_name, width in ((1, "M_SP_NA_1", 1), (9, "M_ME_NA_1", 3)):
        one = bytes((type_id + n) & 0xff for n in range(width))
        nonsequence = bytes((1, 0, 0)) + one + bytes((2, 0, 0)) + one
        sequence = bytes((1, 0, 0)) + one + one
        records.append((f"multi-{type_id:03d}-{type_name}.asdu", asdu(type_id, 2, nonsequence, 3),
                        "two objects, each carrying IOA"))
        records.append((f"sequence-{type_id:03d}-{type_name}.asdu", asdu(type_id, 0x82, sequence, 3),
                        "two consecutive objects, one starting IOA"))

    # F_SG_NA_1 (125) has a variable-length object and is intentionally not
    # inferred from the fixed-width table. Exercise its LOS boundary explicitly.
    file_segment_prefix = bytes((1, 0, 0, 1, 0, 1))  # IOA, NOF=1, NOS=1
    for length in (0, 1, 236):
        segment = bytes((length,)) + bytes((i * 29 + 0x5a) & 0xff for i in range(length))
        records.append((f"file-segment-los-{length:03d}.asdu",
                        asdu_raw(125, 1, file_segment_prefix + segment, 13),
                        f"variable F_SG_NA_1 with LOS={length}"))
    records.append(("file-segment-missing-los.asdu", asdu_raw(125, 1, file_segment_prefix[:-1], 13),
                    "variable F_SG_NA_1 missing LOS field"))
    records.append(("file-segment-declared-two-has-one.asdu",
                    asdu_raw(125, 1, file_segment_prefix + bytes((2, 0xa5)), 13),
                    "variable F_SG_NA_1 declares two data bytes but carries one"))
    records.append(("file-segment-trailing-bytes.asdu",
                    asdu_raw(125, 1, file_segment_prefix + bytes((1, 0xa5, 0xde, 0xad)), 13),
                    "variable F_SG_NA_1 declares one data byte and carries trailing bytes"))

    # Boundary and malformed inputs exercise the public buffer parser's checks.
    records.extend([
        ("truncated-empty.asdu", b"", "empty buffer"),
        ("truncated-header-5.asdu", b"\x01\x01\x03\x00\x01", "ASDU header one byte short"),
        ("missing-ioa.asdu", bytes((1, 1, 3, 0, 1, 0)), "header present, missing IOA/value"),
        ("vsq-two-short-payload.asdu", bytes((1, 2, 3, 0, 1, 0, 1, 0, 0, 1)),
         "VSQ says two single-point objects, only one value"),
        ("unknown-type.asdu", bytes((255, 1, 3, 0, 1, 0, 1, 0, 0, 0)), "unknown type ID"),
        ("extra-trailing-bytes.asdu", asdu(1, 1, b"\x01") + bytes(range(16)),
         "valid fixed object plus trailing bytes"),
    ])

    for name, content, _reason in records:
        (args.out / name).write_bytes(content)
    manifest = ["file\tbytes\tsha256\tbasis\n"]
    for name, content, reason in records:
        manifest.append(f"{name}\t{len(content)}\t{sha256(content)}\t{reason}\n")
    (args.out.parent / "SEED-MANIFEST.tsv").write_text("".join(manifest), encoding="utf-8")
    print(f"fixed_width_types={len(widths)}")
    print(f"generated_seeds={len(records)}")
    print(f"output={args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
