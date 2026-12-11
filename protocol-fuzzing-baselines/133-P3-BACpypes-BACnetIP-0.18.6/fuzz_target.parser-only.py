#!/usr/bin/env python3.13
import sys

import atheris

with atheris.instrument_imports():
    from bacpypes.analysis import decode_packet

ETHERNET_PAYLOAD_FRAME = b"\x00" * 12 + b"\xff\xff"


def TestOneInput(data):
    if len(data) <= 65521:
        try:
            decode_packet(ETHERNET_PAYLOAD_FRAME + data)
        except IndexError:
            return


atheris.Setup(sys.argv, TestOneInput)
atheris.Fuzz()
