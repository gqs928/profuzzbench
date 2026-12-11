#!/usr/bin/env python3
"""Protocol-aware SSH handshake mutator using Paramiko as the client peer."""

import argparse
import collections
import json
import logging
import random
import socket
import time

import paramiko

logging.getLogger("paramiko.transport").setLevel(logging.CRITICAL)


def shuffled_preferences(rng, primary, optional):
    extras = list(optional)
    rng.shuffle(extras)
    return (primary, *extras[:rng.randrange(len(extras) + 1)])


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=2222)
    parser.add_argument("--seconds", type=float, default=5)
    parser.add_argument("--seed", type=int, default=123)
    parser.add_argument("--log", required=True)
    parser.add_argument("--summary-only", action="store_true")
    args = parser.parse_args()

    rng = random.Random(args.seed)
    deadline = time.monotonic() + args.seconds
    counts = {"connections": 0, "identification_and_kex_complete": 0,
              "timeouts": 0, "connection_errors": 0, "handshake_errors": 0}
    errors = collections.Counter()
    negotiated = collections.Counter()
    streak = 0
    with open(args.log, "w", encoding="utf-8") as log:
        while time.monotonic() < deadline:
            counts["connections"] += 1
            transport = None
            try:
                sock = socket.create_connection((args.host, args.port), timeout=2)
                streak = 0
                transport = paramiko.Transport(sock)
                opts = transport.get_security_options()
                opts.kex = shuffled_preferences(
                    rng, "curve25519-sha256@libssh.org",
                    ("diffie-hellman-group14-sha256", "ecdh-sha2-nistp256"),
                )
                opts.key_types = shuffled_preferences(
                    rng, "ssh-ed25519", ("rsa-sha2-256",)
                )
                opts.ciphers = shuffled_preferences(
                    rng, "aes128-ctr", ("aes256-ctr", "aes192-ctr")
                )
                opts.digests = ("hmac-sha2-256",)
                opts.compression = ("none",)
                transport.start_client(timeout=2)
                counts["identification_and_kex_complete"] += 1
                shape = ":".join((transport.remote_version or "unknown",
                                  transport.kex_engine.__class__.__name__ if transport.kex_engine else "none",
                                  transport.remote_cipher or "none"))
                negotiated[shape] += 1
                if not args.summary_only:
                    log.write(json.dumps({"connection": counts["connections"],
                                          "handshake": "complete", "negotiated": shape}) + "\n")
                    log.flush()
            except socket.timeout as exc:
                counts["timeouts"] += 1
                errors[type(exc).__name__] += 1
            except OSError as exc:
                counts["connection_errors"] += 1
                errors[type(exc).__name__] += 1
                streak += 1
            except Exception as exc:
                counts["handshake_errors"] += 1
                errors[f"{type(exc).__name__}: {str(exc)[:120]}"] += 1
            finally:
                if transport is not None:
                    transport.close()
            if streak >= 10:
                break

    summary = {**counts, "seconds": args.seconds, "seed": args.seed,
               "negotiated": dict(negotiated), "errors": dict(errors)}
    print(json.dumps(summary, sort_keys=True))
    with open(args.log + ".summary.json", "w", encoding="utf-8") as out:
        json.dump(summary, out, indent=2, sort_keys=True)
    if counts["identification_and_kex_complete"] == 0:
        raise SystemExit("Dropbear did not complete an SSH identification and key exchange")


if __name__ == "__main__":
    main()
