#!/usr/bin/env python3
"""Generate deterministic IEC 60870-5 ASDU seeds from the pinned source API."""

from __future__ import annotations

import hashlib
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "source" / "lib60870.NET-2.3.0"
TYPE_IDS = SOURCE / "lib60870" / "CS101" / "TypeID.cs"
OUTPUT = ROOT / "seeds" / "corpus"
MAX_ASDU = 249
IOA = bytes((0x01, 0x00, 0x00))

# Type-specific information-object payload sizes, measured from the
# corresponding GetElement decoder cases in the pinned ASDU.cs. For 1-40 and
# 126 the switch's elementSize excludes IOA; for command/parameter types its
# elementSize already includes IOA. File transfer layouts use their own
# GetEncodedSize() values (FileSegment adds a one-byte LOS plus its data).
WIRE_PAYLOAD_SIZE = {
    1: 4, 2: 7, 3: 4, 4: 7, 5: 5, 6: 8, 7: 8, 8: 11,
    9: 6, 10: 9, 11: 6, 12: 9, 13: 8, 14: 11, 15: 8, 16: 11,
    17: 6, 18: 10, 19: 10, 20: 8, 21: 5,
    30: 11, 31: 11, 32: 12, 33: 15, 34: 13, 35: 13, 36: 15,
    37: 15, 38: 13, 39: 14, 40: 14,
    45: 4, 46: 4, 47: 4, 48: 6, 49: 6, 50: 8, 51: 7,
    58: 11, 59: 11, 60: 11, 61: 13, 62: 13, 63: 15, 64: 14,
    70: 4, 100: 4, 101: 4, 102: 3, 103: 10, 104: 5,
    105: 4, 106: 5, 107: 12, 110: 6, 111: 6, 112: 8, 113: 4,
    120: 9, 121: 10, 122: 7, 123: 8, 124: 7, 125: 7, 126: 16,
    127: 3,  # enumerated by the release but absent from GetElement's switch
}


def enum_entries() -> list[tuple[int, str]]:
    text = TYPE_IDS.read_text(encoding="utf-8-sig")
    return [(int(value), name) for name, value in re.findall(
        r"^\s*(\w+)\s*=\s*(\d+)\s*,?\s*$", text, re.MULTILINE
    )]


def decoder_cases() -> set[str]:
    source = (SOURCE / "lib60870" / "CS101" / "ASDU.cs").read_text(encoding="utf-8-sig")
    source = source[source.index("public InformationObject GetElement(int index)"):]
    return set(re.findall(r"case TypeID\.(\w+):", source))


def write_seed(path: Path, type_id: int, count: int, payload: bytes) -> bytes:
    header = bytes((type_id, count, 0x03, 0x00, 0x01, 0x00))
    data = header + payload
    if len(data) > MAX_ASDU:
        raise ValueError(f"seed exceeds ASDU maximum: {path.name} ({len(data)})")
    path.write_bytes(data)
    return data


def main() -> None:
    if not TYPE_IDS.exists():
        raise SystemExit(f"pinned source not found: {TYPE_IDS}")

    if OUTPUT.exists():
        shutil.rmtree(OUTPUT)
    OUTPUT.mkdir(parents=True)
    rows: list[str] = ["file\ttype_id\ttype_name\tshape\tbytes\tsha256"]
    cases = decoder_cases()

    # Full type-specific coverage from the versioned enum and parser switch.
    for type_id, name in enum_entries():
        required = WIRE_PAYLOAD_SIZE.get(type_id)
        if required is None:
            # Reserved enum values absent from the decoder are intentionally omitted.
            continue
        # Most object layouts start with a 3-byte IOA. Type 70 also follows
        # that path in this implementation's EndOfInitialization decoder.
        if type_id == 102:
            payload = IOA  # C_RD_NA_1 consists solely of the IOA.
        else:
            payload = IOA + bytes(required - len(IOA))
        filename = f"type-{type_id:03d}-{name}.asdu"
        data = write_seed(OUTPUT / filename, type_id, 1, payload)
        shape = "minimum-one-object" if name in cases else "unsupported-enum-default-path"
        rows.append(f"{filename}\t{type_id}\t{name}\t{shape}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")

    # Sequence paths are supported by these sampled measurement decoders.
    # Each seed contains the initial IOA and two zero-valued objects.
    seq_sizes = {1: 1, 3: 1, 5: 2, 7: 5, 9: 3, 11: 3, 13: 5, 15: 5, 21: 2, 30: 8, 34: 10}
    names = dict((value, name) for value, name in enum_entries())
    for type_id, object_size in seq_sizes.items():
        if type_id not in names:
            continue
        payload = IOA + bytes(2 * object_size)
        name = names[type_id]
        filename = f"sequence-{type_id:03d}-{name}-2.asdu"
        data = write_seed(OUTPUT / filename, type_id, 0x82, payload)
        rows.append(f"{filename}\t{type_id}\t{name}\tsequence-two-objects\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")

    # File segment boundaries: zero bytes, one byte, and the maximum data size
    # allowed by the pinned protocol parameters (ASDU total length 249).
    for count_data in (0, 1, 236):
        body = IOA + bytes((0x01, 0x00, 0x00, count_data)) + bytes(count_data)
        filename = f"file-segment-los-{count_data:03d}.asdu"
        data = write_seed(OUTPUT / filename, 125, 1, body)
        rows.append(f"{filename}\t125\tF_SG_NA_1\tLOS-boundary-{count_data}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")

    (ROOT / "seeds" / "SEED-MANIFEST.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
    print(f"generated {len(rows) - 1} deterministic ASDU seeds in {OUTPUT}")


if __name__ == "__main__":
    main()
