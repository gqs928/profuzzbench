#!/usr/bin/env python3
import socket
import threading
import time
import re
import sys
import os
import json

import atheris
import lxml.etree as ET
import paramiko

with atheris.instrument_imports():
    import ncclient.manager
    from ncclient.operations.rpc import RPC
    from ncclient.transport.errors import TransportError
    from ncclient.operations.rpc import OperationError, RPCError, TimeoutExpiredError, XMLError


DELIMITER = b"]]>]]>"
BASE_NS = b"urn:ietf:params:xml:ns:netconf:base:1.0"
HELLO = (
    b'<?xml version="1.0" encoding="UTF-8"?>'
    b'<hello xmlns="urn:ietf:params:xml:ns:netconf:base:1.0"><capabilities>'
    b'<capability>urn:ietf:params:netconf:base:1.0</capability>'
    b'</capabilities></hello>' + DELIMITER
)
KEY = paramiko.RSAKey.generate(2048)
COUNTERS = {"sessions": 0, "hellos": 0, "rpc_requests": 0,
            "reply_bytes": 0, "parsed_replies": 0, "expected_errors": 0,
            "peer_errors": 0}
LOCK = threading.Lock()
EXPECTED_ERRORS = (TransportError, OperationError, RPCError,
                   TimeoutExpiredError, XMLError, ET.XMLSyntaxError,
                   paramiko.SSHException, OSError, TimeoutError, EOFError,
                   ValueError)


class MockNetconfServer(paramiko.ServerInterface):
    def check_auth_none(self, username):
        return paramiko.AUTH_SUCCESSFUL

    def check_auth_password(self, username, password):
        return paramiko.AUTH_SUCCESSFUL

    def get_allowed_auths(self, username):
        return "none"

    def check_channel_request(self, kind, chanid):
        if kind == "session":
            return paramiko.OPEN_SUCCEEDED
        return paramiko.OPEN_FAILED_ADMINISTRATIVELY_PROHIBITED


class NetconfSubsystem(paramiko.SubsystemHandler):
    def __init__(self, channel, name, transport, payload, peer_done, event):
        super().__init__(channel, name, transport)
        self.payload = payload
        self.peer_done = peer_done
        self.event = event

    def start_subsystem(self, name, transport, channel):
        try:
            channel.settimeout(3)
            client_hello = read_frame(channel)
            if client_hello:
                with LOCK:
                    COUNTERS["hellos"] += 1
                self.event["hello"] = True
            channel.sendall(HELLO)
            request = read_frame(channel)
            if request:
                with LOCK:
                    COUNTERS["rpc_requests"] += 1
                self.event["rpc_request"] = True
            match = re.search(rb'message-id="([^"]+)"', request)
            if not match:
                raise ValueError("client RPC has no message-id")
            request_id = match.group(1)
            reply = (b'<rpc-reply xmlns="' + BASE_NS + b'" message-id="' +
                     request_id + b'">' + self.payload + b'</rpc-reply>' + DELIMITER)
            channel.sendall(reply)
            with LOCK:
                COUNTERS["reply_bytes"] += len(reply)
            self.event["reply_bytes"] = len(reply)
        except (OSError, EOFError, paramiko.SSHException, ValueError):
            with LOCK:
                COUNTERS["peer_errors"] += 1
            self.event["peer_error"] = True
        finally:
            self.peer_done.set()
            try:
                channel.close()
            except (OSError, EOFError, paramiko.SSHException):
                pass


def read_frame(channel):
    data = bytearray()
    while len(data) <= 131072:
        chunk = channel.recv(4096)
        if not chunk:
            return bytes(data)
        data.extend(chunk)
        end = data.find(DELIMITER)
        if end >= 0:
            return bytes(data[:end])
    return bytes(data)


def peer_main(listener, payload, event):
    conn = None
    transport = None
    done = threading.Event()
    try:
        conn, _ = listener.accept()
        conn.settimeout(5)
        transport = paramiko.Transport(conn)
        transport.add_server_key(KEY)
        transport.set_subsystem_handler("netconf", NetconfSubsystem,
                                        payload=payload, peer_done=done,
                                        event=event)
        transport.start_server(server=MockNetconfServer())
        with LOCK:
            COUNTERS["sessions"] += 1
        event["ssh_session"] = True
        deadline = time.monotonic() + 6
        while transport.is_active() and not done.is_set() and time.monotonic() < deadline:
            done.wait(0.01)
        if done.is_set():
            close_deadline = time.monotonic() + 1.0
            while transport.is_active() and time.monotonic() < close_deadline:
                time.sleep(0.005)
    except (OSError, EOFError, paramiko.SSHException):
        with LOCK:
            COUNTERS["peer_errors"] += 1
        event["peer_error"] = True
    finally:
        if transport is not None:
            transport.close()
        if conn is not None:
            try:
                conn.close()
            except OSError:
                pass
        listener.close()


class FuzzRPC(RPC):
    def request(self):
        root = ET.Element("get-config")
        source = ET.SubElement(root, "source")
        ET.SubElement(source, "running")
        return self._request(root)


def TestOneInput(data):
    payload = bytes(data[:65536])
    event = {"ssh_session": False, "hello": False, "rpc_request": False,
             "reply_bytes": 0, "parsed_reply": False,
             "expected_error": None, "peer_error": False}
    listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.bind(("127.0.0.1", 0))
    listener.listen(1)
    port = listener.getsockname()[1]
    peer = threading.Thread(target=peer_main, args=(listener, payload, event), daemon=True)
    peer.start()
    manager = None
    try:
        manager = ncclient.manager.connect_ssh(
            host="127.0.0.1", port=port, username="fuzz", password="mock-only",
            allow_agent=False, look_for_keys=False, hostkey_verify=False,
            timeout=3, manager_params={"timeout": 3},
        )
        reply = manager.execute(FuzzRPC)
        if reply is not None:
            event["parsed_reply"] = True
            with LOCK:
                COUNTERS["parsed_replies"] += 1
    except EXPECTED_ERRORS as exc:
        event["expected_error"] = type(exc).__name__
        with LOCK:
            COUNTERS["expected_errors"] += 1
    finally:
        if manager is not None:
            manager._session.close()
        peer.join(timeout=7)
        if os.environ.get("NCCLIENT_EVENT_LOG"):
            with open(os.environ["NCCLIENT_EVENT_LOG"], "a", encoding="utf-8") as log:
                log.write(json.dumps(event, sort_keys=True) + "\n")


def report():
    print("NCCLIENT_SSH_NETCONF_FUZZ " + " ".join(
        f"{key}={value}" for key, value in COUNTERS.items()), file=sys.stderr, flush=True)


def main():
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    try:
        main()
    finally:
        report()
