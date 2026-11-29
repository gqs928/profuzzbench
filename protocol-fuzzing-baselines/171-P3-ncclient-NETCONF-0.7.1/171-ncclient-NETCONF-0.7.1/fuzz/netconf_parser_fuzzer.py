#!/usr/bin/env python3
import io
import sys

import atheris

with atheris.instrument_imports():
    from lxml import etree
    from ncclient import xml_ as ncxml
    from ncclient.transport.errors import NetconfFramingError
    from ncclient.transport.parser import DefaultXMLParser
    from ncclient.transport.session import NetconfBase


class FuzzSession:
    def __init__(self, base):
        self._base = base
        self._buffer = io.BytesIO()
        self._message_list = []
        self.parser = None
        self.messages = []

    def _dispatch_message(self, raw):
        ncxml.parse_root(raw)
        ncxml.to_ele(raw)
        self.messages.append(raw)


def run_one(data):
    if not data or len(data) > 65536:
        return 0
    base = NetconfBase.BASE_11 if data[0] == ord("1") else NetconfBase.BASE_10
    session = FuzzSession(base)
    parser = DefaultXMLParser(session)
    session.parser = parser
    wire = data[1:]
    for offset in range(0, len(wire), 17):
        parser.parse(wire[offset:offset + 17])
    return len(session.messages)


def TestOneInput(data):
    try:
        run_one(data)
    except (UnicodeDecodeError, etree.XMLSyntaxError, NetconfFramingError, ValueError, OverflowError):
        return


def main():
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    main()
