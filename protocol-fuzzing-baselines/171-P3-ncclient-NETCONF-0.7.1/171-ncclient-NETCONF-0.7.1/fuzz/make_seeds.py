#!/usr/bin/env python3
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SEEDS = ROOT / "seeds"
DELIM_10 = b"]]>]]>"


def frame_11(xml):
    return b"\n#" + str(len(xml)).encode("ascii") + b"\n" + xml + b"\n##\n"


def main():
    SEEDS.mkdir(parents=True, exist_ok=True)
    messages = {
        "hello": b'<hello xmlns="urn:ietf:params:xml:ns:netconf:base:1.0"><capabilities><capability>urn:ietf:params:netconf:base:1.0</capability></capabilities></hello>',
        "rpc-reply": b'<rpc-reply xmlns="urn:ietf:params:xml:ns:netconf:base:1.0" message-id="1"><data/></rpc-reply>',
    }
    for name, xml in messages.items():
        (SEEDS / f"base10-{name}.bin").write_bytes(b"0" + xml + DELIM_10)
        (SEEDS / f"base11-{name}.bin").write_bytes(b"1" + frame_11(xml))


if __name__ == "__main__":
    main()
