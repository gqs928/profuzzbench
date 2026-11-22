#!/usr/bin/env python3
"""Minimal local Modbus/TCP service built on the official modbus-tk server API."""
from __future__ import annotations
import argparse
import signal
import threading
from modbus_tk import defines
from modbus_tk import modbus_tcp


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=1503)
    args = ap.parse_args()
    stopping = threading.Event()
    server = modbus_tcp.TcpServer(address="127.0.0.1", port=args.port, timeout_in_sec=0.25)
    slave = server.add_slave(1)
    slave.add_block("coils", defines.COILS, 0, 128)
    slave.add_block("discrete_inputs", defines.DISCRETE_INPUTS, 0, 128)
    slave.add_block("holding_registers", defines.HOLDING_REGISTERS, 0, 128)
    slave.add_block("input_registers", defines.ANALOG_INPUTS, 0, 128)
    slave.set_values("holding_registers", 0, list(range(128)))
    def stop(_signum: int, _frame: object) -> None:
        stopping.set()
    signal.signal(signal.SIGTERM, stop)
    signal.signal(signal.SIGINT, stop)
    server.start()
    try:
        while not stopping.wait(0.2):
            pass
    finally:
        server.stop()
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
