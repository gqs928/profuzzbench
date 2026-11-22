#!/usr/bin/env python3
"""Atheris target for aiocoap's upstream CoAP datagram parser."""
from __future__ import annotations

import atheris

with atheris.instrument_imports():
    from aiocoap.error import Error as CoAPError
    from aiocoap.message import Message


def TestOneInput(data: bytes) -> None:
    try:
        Message.decode(bytes(data))
    except CoAPError:
        # aiocoap documents these as ordinary protocol/library failures for
        # malformed or semantically unacceptable messages.
        return
    except UnicodeDecodeError:
        # Some text-valued CoAP options are decoded as UTF-8 by aiocoap and
        # malformed byte sequences currently escape as this built-in error.
        # Treat that specific wire-format rejection as invalid input; retain
        # visibility of unrelated exceptions as possible target findings.
        return


def main() -> None:
    atheris.Setup(__import__("sys").argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    main()
