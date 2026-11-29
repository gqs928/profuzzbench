#!/usr/bin/env python3
"""Decompress a large qcow2 image into sparse, size-limited filesystem parts."""

import argparse
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("source_xz")
    parser.add_argument("first_part")
    parser.add_argument("second_part")
    parser.add_argument("--split-bytes", type=int, default=1_342_177_280)
    args = parser.parse_args()

    proc = subprocess.Popen(["xz", "-dc", args.source_xz], stdout=subprocess.PIPE)
    outputs = [open(args.first_part, "wb"), open(args.second_part, "wb")]
    total = 0
    try:
        while True:
            block = proc.stdout.read(4096)
            if not block:
                break
            index = 0 if total < args.split_bytes else 1
            boundary = args.split_bytes if index == 0 else None
            if boundary is not None and total + len(block) > boundary:
                first_size = boundary - total
                for out, data in ((outputs[0], block[:first_size]), (outputs[1], block[first_size:])):
                    if data:
                        if any(data):
                            out.write(data)
                        else:
                            out.seek(len(data), 1)
                total += len(block)
                continue
            out = outputs[index]
            if any(block):
                out.write(block)
            else:
                out.seek(len(block), 1)
            total += len(block)
    finally:
        for out in outputs:
            out.close()
    if proc.wait() != 0:
        raise SystemExit("xz decompression failed")
    first_size = min(total, args.split_bytes)
    second_size = max(total - args.split_bytes, 0)
    for path, size in zip((args.first_part, args.second_part), (first_size, second_size)):
        with open(path, "r+b") as out:
            out.truncate(size)
    print(f"SPLIT_IMAGE bytes={total} first={first_size} second={second_size}")


if __name__ == "__main__":
    main()
