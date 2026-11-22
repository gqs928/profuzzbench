#!/usr/bin/env python3
"""Minimal deterministic asyncua server for OPC UA/TCP baseline testing."""
from __future__ import annotations

import asyncio
import signal

from asyncua import Server, ua, __version__


async def serve(host: str = "127.0.0.1", port: int = 4840) -> None:
    server = Server()
    await server.init()
    server.set_endpoint(f"opc.tcp://{host}:{port}/freeopcua/server/")
    server.set_server_name("asyncua baseline server")
    server.set_security_policy([ua.SecurityPolicyType.NoSecurity])
    namespace = await server.register_namespace("urn:codex:asyncua:benchmark")
    obj = await server.nodes.objects.add_object(
        ua.NodeId("BenchmarkObject", namespace), ua.QualifiedName("BenchmarkObject", namespace)
    )
    variable = await obj.add_variable(
        ua.NodeId("BenchmarkValue", namespace), ua.QualifiedName("BenchmarkValue", namespace), 42
    )
    await variable.set_writable()
    await server.start()
    loop = asyncio.get_running_loop()
    stop = asyncio.Event()
    for sig in (signal.SIGTERM, signal.SIGINT):
        loop.add_signal_handler(sig, stop.set)
    print(f"asyncua={__version__}; endpoint=opc.tcp://{host}:{port}/freeopcua/server/", flush=True)
    try:
        await stop.wait()
    finally:
        await server.stop()


if __name__ == "__main__":
    asyncio.run(serve())
