#!/usr/bin/env python3
import selectors
import socket
import socketserver
import sys
import time

listen_port = int(sys.argv[1]) if len(sys.argv) > 1 else 3261
target_host = sys.argv[2] if len(sys.argv) > 2 else "127.0.0.1"
target_port = int(sys.argv[3]) if len(sys.argv) > 3 else 3260


class RelayHandler(socketserver.BaseRequestHandler):
    def handle(self):
        client_bytes = 0
        target_bytes = 0
        started = time.monotonic()
        try:
            with socket.create_connection((target_host, target_port), timeout=10) as upstream:
                upstream.setblocking(False)
                client = self.request
                client.setblocking(False)
                peers = {client: upstream, upstream: client}
                closed = set()
                with selectors.DefaultSelector() as selector:
                    selector.register(client, selectors.EVENT_READ)
                    selector.register(upstream, selectors.EVENT_READ)
                    while len(closed) < 2:
                        for key, _ in selector.select(timeout=30):
                            source = key.fileobj
                            destination = peers[source]
                            try:
                                data = source.recv(65536)
                            except OSError:
                                data = b""
                            if not data:
                                selector.unregister(source)
                                closed.add(source)
                                try:
                                    destination.shutdown(socket.SHUT_WR)
                                except OSError:
                                    pass
                                continue
                            try:
                                destination.sendall(data)
                                if source is client:
                                    client_bytes += len(data)
                                else:
                                    target_bytes += len(data)
                            except OSError:
                                break
        except OSError as error:
            print(f"relay_error peer={self.client_address} error={error}", flush=True)
            return
        finally:
            print(
                f"relay peer={self.client_address} client_to_target={client_bytes} "
                f"target_to_client={target_bytes} elapsed_seconds={time.monotonic() - started:.3f}",
                flush=True,
            )


class RelayServer(socketserver.ThreadingTCPServer):
    allow_reuse_address = True
    daemon_threads = True


if __name__ == "__main__":
    with RelayServer(("0.0.0.0", listen_port), RelayHandler) as server:
        server.serve_forever()
