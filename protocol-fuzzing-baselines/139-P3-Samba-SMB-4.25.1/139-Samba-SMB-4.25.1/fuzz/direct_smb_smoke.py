#!/usr/bin/env python3
"""Small black-box SMB2 NEGOTIATE mutator for the Samba 4.25.1 service."""

import argparse
import collections
import json
import random
import socket
import struct
import time


def request(rng, iteration):
    dialects = [0x0202, 0x0210, 0x0300, 0x0302]
    rng.shuffle(dialects)
    hdr = struct.pack(
        "<4sHHIHHIIQIIQ16s",
        b"\xfeSMB", 64, 0, 0, 0, 1, 0, 0, 0,
        0xFEFF, 0, 0, bytes(rng.randrange(256) for _ in range(16)),
    )
    body = struct.pack(
        "<HHHHI16sIHH", 36, len(dialects), rng.randrange(2), 0, 0,
        bytes(rng.randrange(256) for _ in range(16)), 0, 0, 0,
    ) + struct.pack("<" + "H" * len(dialects), *dialects)
    message = bytearray(hdr + body)

    # Keep most cases valid NEGOTIATE variants; periodically mutate a protocol
    # length/header field to exercise rejection paths on the real listener.
    if iteration % 5 == 0:
        offset = rng.choice((4, 8, 12, 64, 66, 68))
        message[offset + rng.randrange(2)] ^= 1 << rng.randrange(8)

    return b"\0" + len(message).to_bytes(3, "big") + message


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=1445)
    parser.add_argument("--seconds", type=float, default=5)
    parser.add_argument("--seed", type=int, default=123)
    parser.add_argument("--log", required=True)
    parser.add_argument("--summary-only", action="store_true")
    args = parser.parse_args()

    rng = random.Random(args.seed)
    deadline = time.monotonic() + args.seconds
    counts = {"requests": 0, "responses": 0, "smb2_responses": 0,
              "negotiated": 0, "connection_errors": 0, "timeouts": 0}
    response_shapes = collections.Counter()
    with open(args.log, "w", encoding="utf-8") as log:
        while time.monotonic() < deadline:
            packet = request(rng, counts["requests"])
            counts["requests"] += 1
            try:
                with socket.create_connection((args.host, args.port), timeout=1) as sock:
                    sock.settimeout(1)
                    sock.sendall(packet)
                    response = sock.recv(65536)
                if response:
                    counts["responses"] += 1
                    if len(response) >= 68 and response[4:8] == b"\xfeSMB":
                        counts["smb2_responses"] += 1
                        status = struct.unpack_from("<I", response, 12)[0]
                        command = struct.unpack_from("<H", response, 16)[0]
                        response_shapes[f"{status:08x}:{command:04x}:{len(response)}"] += 1
                        if command == 0 and status == 0:
                            counts["negotiated"] += 1
                    else:
                        status, command = None, None
                else:
                    status, command = None, None
                if not args.summary_only:
                    log.write(json.dumps({"request": counts["requests"],
                                          "response_bytes": len(response),
                                          "status": status, "command": command}) + "\n")
                    log.flush()
            except socket.timeout:
                counts["timeouts"] += 1
                if args.summary_only:
                    log.write(json.dumps({"request": counts["requests"], "event": "timeout",
                                          "input_hex": packet.hex()}) + "\n")
                    log.flush()
            except OSError:
                counts["connection_errors"] += 1
                if args.summary_only:
                    log.write(json.dumps({"request": counts["requests"], "event": "connection_error",
                                          "input_hex": packet.hex()}) + "\n")
                    log.flush()

    summary = {**counts, "seconds": args.seconds, "seed": args.seed,
               "response_shapes": dict(response_shapes)}
    print(json.dumps(summary, sort_keys=True))
    with open(args.log + ".summary.json", "w", encoding="utf-8") as summary_file:
        json.dump(summary, summary_file, indent=2, sort_keys=True)
    if counts["requests"] == 0 or counts["responses"] == 0 or counts["smb2_responses"] == 0:
        raise SystemExit("SMB2 service did not produce protocol responses")


if __name__ == "__main__":
    main()
