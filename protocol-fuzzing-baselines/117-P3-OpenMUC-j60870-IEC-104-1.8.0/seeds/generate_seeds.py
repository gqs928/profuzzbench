#!/usr/bin/env python3
"""Wrap IEC-104 ASDU fixtures in APCI and add control/length boundary frames."""
from __future__ import annotations

import hashlib
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / "seeds" / "source-seeds"
CORPUS_DIR = ROOT / "seeds" / "corpus"
MANIFEST = ROOT / "seeds" / "SEED-MANIFEST.tsv"


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def i_frame(asdu: bytes) -> bytes:
    if len(asdu) > 249:
        raise ValueError(f"ASDU exceeds IEC-104 maximum: {len(asdu)}")
    return bytes((0x68, len(asdu) + 4, 0, 0, 0, 0)) + asdu


def add(records, name: str, data: bytes, reason: str):
    records.append((name, data, reason))


def main() -> None:
    if CORPUS_DIR.exists():
        shutil.rmtree(CORPUS_DIR)
    CORPUS_DIR.mkdir(parents=True)
    SOURCE_DIR.mkdir(parents=True, exist_ok=True)

    records = []
    source_files = sorted(SOURCE_DIR.glob("*.asdu"))
    if not source_files:
        raise SystemExit("no source ASDUs found in seeds/source-seeds")
    for path in source_files:
        raw = path.read_bytes()
        add(records, path.stem + ".i-apdu", i_frame(raw),
            "cross-implementation ASDU fixture from lib60870-C 2.4.1; wrapped with IEC-104 I-control field")

    # The control-only APCI forms come from the IEC-104 control byte definitions.
    controls = {
        "startdt-act": bytes.fromhex("68 04 07 00 00 00"),
        "startdt-con": bytes.fromhex("68 04 0b 00 00 00"),
        "stopdt-act": bytes.fromhex("68 04 13 00 00 00"),
        "stopdt-con": bytes.fromhex("68 04 23 00 00 00"),
        "testfr-act": bytes.fromhex("68 04 43 00 00 00"),
        "testfr-con": bytes.fromhex("68 04 83 00 00 00"),
        "s-format": bytes.fromhex("68 04 01 00 00 00"),
    }
    for name, data in controls.items():
        add(records, f"apci-{name}.apdu", data, "IEC-104 APCI control-frame layout")

    add(records, "truncated-start.apdu", b"\x68", "APDU start byte only")
    add(records, "truncated-length.apdu", b"\x68\x04\x00", "declared minimum APDU but incomplete control field")
    add(records, "length-zero.apdu", bytes.fromhex("68 00 00 00 00 00"), "invalid APCI length below four")
    add(records, "length-oversize.apdu", bytes((0x68, 254, 0, 0, 0, 0)), "APCI length above 253")
    add(records, "unknown-start-noise.apdu", bytes.fromhex("00 ff 67 68 04 07 00 00 00"),
        "leading non-start bytes followed by valid U-format frame")
    add(records, "two-concatenated-control-frames.apdu", controls["startdt-act"] + controls["testfr-act"],
        "two adjacent APCI frames in one input")

    for name, data, _ in records:
        (CORPUS_DIR / name).write_bytes(data)

    lines = ["file\tbytes\tsha256\tbasis\n"]
    for name, data, reason in records:
        lines.append(f"{name}\t{len(data)}\t{sha(data)}\t{reason}\n")
    MANIFEST.write_text("".join(lines), encoding="utf-8")
    print(f"source_asdu_count={len(list(SOURCE_DIR.iterdir()))}")
    print(f"corpus_count={len(records)}")
    print(f"max_apdu_bytes={max(map(lambda row: len(row[1]), records))}")


if __name__ == "__main__":
    main()
