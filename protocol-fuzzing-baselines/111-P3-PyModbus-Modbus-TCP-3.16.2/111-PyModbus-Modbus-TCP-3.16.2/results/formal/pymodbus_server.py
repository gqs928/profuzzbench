#!/usr/bin/env python3
"""Run the pinned upstream PyModbus TCP server with deterministic registers."""
from __future__ import annotations

import argparse
import asyncio

from pymodbus import ModbusDeviceIdentification, __version__
from pymodbus.server import StartAsyncTcpServer
from pymodbus.simulator import DataType, SimData, SimDevice


def make_device() -> SimDevice:
    return SimDevice(
        id=1,
        simdata=(
            [SimData(address=0, count=128, values=False, datatype=DataType.BITS)],
            [SimData(address=0, count=128, values=True, datatype=DataType.BITS)],
            [SimData(address=0, count=128, values=0x0102, datatype=DataType.REGISTERS)],
            [SimData(address=0, count=128, values=0x0304, datatype=DataType.REGISTERS)],
        ),
    )


async def serve(host: str, port: int) -> None:
    identity = ModbusDeviceIdentification(
        info_name={
            "VendorName": "PyModbus benchmark",
            "ProductCode": "PM",
            "ProductName": "PyModbus TCP server",
            "MajorMinorRevision": __version__,
        }
    )
    await StartAsyncTcpServer(
        context=make_device(),
        identity=identity,
        address=(host, port),
    )


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=1502)
    args = parser.parse_args()
    asyncio.run(serve(args.host, args.port))


if __name__ == "__main__":
    main()
