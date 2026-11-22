#!/usr/bin/env python3
"""Atheris adapter for telnetlib3's real asyncio Telnet server protocol."""
import asyncio
import logging
import sys

import atheris

with atheris.instrument_imports():
    from telnetlib3.server import TelnetServer

logging.disable(logging.CRITICAL)


class MemoryTransport(asyncio.Transport):
    def __init__(self):
        self.output = bytearray()
        self.closed = False
        self.protocol = None

    def write(self, data):
        self.output.extend(data)

    def writelines(self, list_of_data):
        for data in list_of_data:
            self.write(data)

    def close(self):
        self.closed = True

    def abort(self):
        self.closed = True

    def is_closing(self):
        return self.closed

    def can_write_eof(self):
        return False

    def get_extra_info(self, name, default=None):
        return {"peername": ("127.0.0.1", 2323), "sockname": ("127.0.0.1", 2323)}.get(name, default)

    def set_protocol(self, protocol):
        self.protocol = protocol

    def get_protocol(self):
        return self.protocol


def TestOneInput(data):
    """Exercise one isolated TelnetServer session with its complete parser."""
    loop = asyncio.new_event_loop()
    asyncio.set_event_loop(loop)
    transport = MemoryTransport()
    protocol = TelnetServer(term="xterm", connect_maxwait=0.02, compression=False, shell=None)
    try:
        protocol.connection_made(transport)
        loop.run_until_complete(asyncio.sleep(0))
        protocol.data_received(bytes(data))
        loop.run_until_complete(asyncio.sleep(0))
    finally:
        if not protocol._closing:
            protocol.connection_lost(None)
        pending = asyncio.all_tasks(loop)
        for task in pending:
            task.cancel()
        if pending:
            loop.run_until_complete(asyncio.gather(*pending, return_exceptions=True))
        loop.close()
        asyncio.set_event_loop(None)


def main():
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    main()
