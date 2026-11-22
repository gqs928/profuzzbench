#!/usr/bin/env python3
"""Copy the version-matched official OpenDNP3 fuzz corpus without rewriting it."""
from __future__ import annotations

import argparse
import hashlib
import shutil
from pathlib import Path


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--source", type=Path, default=Path("seeds/source-corpus"))
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    source = args.source.resolve()
    out = args.out.resolve()
    files = sorted(source.glob("*.dnp"))
    if not files:
        parser.error(f"official source corpus is missing or empty: {source}")
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        parser.error(f"output directory must be empty: {out}")

    rows = ["source\toutput\tbytes\tsha256\tcopy_mode\n"]
    for path in files:
        data = path.read_bytes()
        target = out / f"{path.stem}.raw"
        shutil.copyfile(path, target)
        if target.read_bytes() != data:
            raise RuntimeError(f"copy changed seed bytes: {path.name}")
        rows.append(f"{path.name}\t{target.name}\t{len(data)}\t{sha256(data)}\tbyte-for-byte\n")
    (out.parent / f"{out.name}-SEED-MANIFEST.tsv").write_text("".join(rows), encoding="utf-8")
    (out.parent / f"{out.name}-SHA256SUMS").write_text(
        "".join(f"{sha256((out / (p.stem + '.raw')).read_bytes())}  {p.stem}.raw\n" for p in files),
        encoding="utf-8",
    )
    print(f"source_files={len(files)}")
    print(f"output_files={len(files)}")
    print("transformed_files=0")
    print(f"output={out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
