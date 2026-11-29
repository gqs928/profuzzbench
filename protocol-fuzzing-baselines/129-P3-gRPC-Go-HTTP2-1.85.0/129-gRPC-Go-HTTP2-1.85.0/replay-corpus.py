#!/usr/bin/env python3
"""Replay each Go-native corpus entry in a fresh test-binary process."""
from __future__ import annotations
import os
import subprocess
import sys
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parent
binary = root / "results/transport.test"
inputs = [Path(arg) for arg in sys.argv[1:]]
if not inputs:
    raise SystemExit("usage: replay-corpus.py FILE...")
if not binary.is_file():
    raise SystemExit(f"missing replay binary: {binary}; run ./build.sh first")


def decode_go_quoted_bytes(quoted: bytes) -> bytes:
    if len(quoted) >= 2 and quoted[0] == ord("`") and quoted[-1] == ord("`"):
        return quoted[1:-1]
    if len(quoted) < 2 or quoted[0] != ord('"') or quoted[-1] != ord('"'):
        raise ValueError("expected Go quoted string literal")
    out = bytearray()
    i = 1
    end = len(quoted) - 1
    simple = {
        ord("a"): 0x07,
        ord("b"): 0x08,
        ord("f"): 0x0C,
        ord("n"): 0x0A,
        ord("r"): 0x0D,
        ord("t"): 0x09,
        ord("v"): 0x0B,
        ord("\\"): 0x5C,
        ord('"'): 0x22,
    }
    while i < end:
        b = quoted[i]
        if b != ord("\\"):
            out.append(b)
            i += 1
            continue
        i += 1
        if i >= end:
            raise ValueError("unterminated escape in Go literal")
        esc = quoted[i]
        if esc in simple:
            out.append(simple[esc])
            i += 1
        elif esc == ord("x"):
            out.append(int(quoted[i + 1 : i + 3].decode("ascii"), 16))
            i += 3
        elif esc == ord("u"):
            cp = int(quoted[i + 1 : i + 5].decode("ascii"), 16)
            out.extend(chr(cp).encode("utf-8"))
            i += 5
        elif esc == ord("U"):
            cp = int(quoted[i + 1 : i + 9].decode("ascii"), 16)
            out.extend(chr(cp).encode("utf-8"))
            i += 9
        elif ord("0") <= esc <= ord("7"):
            out.append(int(quoted[i : i + 3].decode("ascii"), 8))
            i += 3
        else:
            raise ValueError(f"unsupported Go string escape \\{chr(esc)}")
    return bytes(out)


def decode_go_corpus(path: Path) -> bytes:
    raw = path.read_bytes().rstrip(b"\r\n")
    prefix = b"go test fuzz v1\n[]byte("
    if not raw.startswith(prefix) or not raw.endswith(b")"):
        raise ValueError(f"not a supported Go fuzz corpus file: {path}")
    literal = raw[len(prefix) : -1]
    return decode_go_quoted_bytes(literal)


counts = {"ACCEPT": 0, "REJECT": 0}
errors = 0
with tempfile.TemporaryDirectory(prefix="grpc-go-replay-") as tmp:
    for index, path in enumerate(inputs):
        try:
            raw = decode_go_corpus(path)
            temp = Path(tmp) / f"input-{index}"
            temp.write_bytes(raw)
            env = os.environ.copy()
            env["GRPC_REPLAY_FILE"] = str(temp)
            run = subprocess.run(
                [str(root / "run-limited.sh"), str(binary), "-test.run=^TestGrpcMetadataReplay$"],
                env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
            )
            line = next((x for x in run.stdout.splitlines() if "\tACCEPT" in x or "\tREJECT" in x), "")
            if run.returncode or not line:
                errors += 1
                print(f"INFRA_ERROR\t{path}\treturncode={run.returncode}\t{run.stderr.strip()}")
                continue
            status = line.rsplit("\t", 1)[1]
            print(f"{path}\t{len(raw)}\t{status}")
            counts[status] += 1
        except Exception as exc:
            errors += 1
            print(f"INFRA_ERROR\t{path}\t{exc}")
print(f"SUMMARY files={len(inputs)} accepted={counts['ACCEPT']} rejected={counts['REJECT']} infrastructure_errors={errors}")
raise SystemExit(1 if errors else 0)
