#!/usr/bin/env python3
"""Drive Impacket 0.13.1's production SMB2 TCP server over loopback."""

import logging
import json
import os
import hashlib
import socket
import struct
import sys
from pathlib import Path

import atheris

with atheris.instrument_imports():
    from impacket.smbserver import SimpleSMBServer


MAX_PDU = 8192
_server = None
_tcp = None
_counts = {"tcp_pdus_sent": 0, "processed_pdus": 0, "response_bytes_generated": 0, "response_bytes_received": 0}
_target_exception = None
_EXPECTED_REJECTIONS = (struct.error, IndexError, KeyError, ValueError, UnicodeError)
_metrics_path = os.environ.get("DIRECT_SMB_METRICS_PATH")
_findings_dir = os.environ.get("DIRECT_SMB_FINDINGS_DIR")
_findings = {}


def _write_metrics():
    if not _metrics_path:
        return
    tmp = _metrics_path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as stream:
        json.dump(_counts, stream, indent=2)
        stream.write("\n")
    os.replace(tmp, _metrics_path)


def _record_finding(exc, data):
    raw = bytes(data)
    digest = hashlib.sha256(raw).hexdigest()
    error = f"{type(exc).__name__}: {exc}"
    signature = hashlib.sha256(error.encode("utf-8", "replace")).hexdigest()
    entry = _findings.setdefault(signature, {
        "exception": error,
        "exception_type": type(exc).__name__,
        "occurrences": 0,
        "sample_sha256": digest,
        "sample_bytes": len(raw),
    })
    entry["occurrences"] += 1
    if _findings_dir:
        os.makedirs(_findings_dir, exist_ok=True)
        if entry["occurrences"] == 1:
            sample_path = os.path.join(_findings_dir, f"{signature}.bin")
            Path(sample_path).write_bytes(raw)
            Path(sample_path + ".json").write_text(json.dumps(entry, indent=2) + "\n")
            print(f"DIRECT_SMB_FINDING {entry['exception_type']} {exc} sample={signature}.bin", file=sys.stderr, flush=True)
        index_path = os.path.join(_findings_dir, "index.json")
        tmp = index_path + ".tmp"
        Path(tmp).write_text(json.dumps(list(_findings.values()), indent=2) + "\n")
        os.replace(tmp, index_path)


def _start_server():
    global _server, _tcp
    logging.getLogger().setLevel(logging.CRITICAL)
    _server = SimpleSMBServer("127.0.0.1", 0)
    _server.setSMB2Support(True)
    _tcp = _server.getServer()
    _tcp.timeout = 0.25
    _tcp.daemon_threads = True
    _tcp.block_on_close = False

    # Run the upstream Impacket request handler synchronously on the fuzzer
    # thread so Atheris observes production parser bytecode coverage.
    _tcp.process_request = lambda request, address: _tcp.process_request_thread(request, address)
    original = _tcp.processRequest

    def counted_process_request(connection_id, packet):
        global _target_exception
        _counts["processed_pdus"] += 1
        try:
            result = original(connection_id, packet)
        except _EXPECTED_REJECTIONS:
            return []
        except Exception as exc:
            message = exc.args[0] if exc.args else str(exc)
            if type(exc) is Exception and isinstance(message, str) and message.startswith(
                ("Unpacked data doesn't match constant value", "Field ")
            ):
                return []
            if type(exc) is Exception and isinstance(message, str) and "not NUL-" in message:
                return []
            if type(exc) is Exception and isinstance(message, str) and message.startswith(
                ("Unknown NTLMSSP MessageType ", "Unsupported SMB MessageType ")
            ):
                return []
            _target_exception = exc
            return []
        if result:
            _counts["response_bytes_generated"] += sum(
                len(item) if isinstance(item, (bytes, bytearray)) else len(item.getData())
                for item in result
            )
        return result

    _tcp.processRequest = counted_process_request


def _shutdown_and_report():
    try:
        _tcp.server_close()
    except Exception:
        pass
    print(
        "DIRECT_SMB_METRICS "
        f"tcp_pdus_sent={_counts['tcp_pdus_sent']} "
        f"processed_pdus={_counts['processed_pdus']} "
        f"response_bytes_generated={_counts['response_bytes_generated']} "
        f"response_bytes_received={_counts['response_bytes_received']}",
        file=sys.stderr,
        flush=True,
    )


def _wire_pdu(data):
    if len(data) >= 8 and data[0] == 0 and data[4:8] in (b"\xfeSMB", b"\xfdSMB", b"\xfcSMB"):
        declared = int.from_bytes(data[1:4], "big")
        if declared == len(data) - 4:
            return data
    if data.startswith(b"\xffSMB"):
        return None  # SMB1 is outside this SMB2/3 target profile.
    if len(data) >= 8 and data[0] == 0 and data[4:8] == b"\xffSMB":
        return None
    body = data[:MAX_PDU]
    return b"\x00" + len(body).to_bytes(3, "big") + body


def TestOneInput(data):
    if not data or len(data) > MAX_PDU:
        return
    global _server
    if _server is None:
        _start_server()

    wire = _wire_pdu(data)
    if wire is None:
        return
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.settimeout(0.25)
    try:
        client.connect(_tcp.server_address)
        client.sendall(wire)
        # Let the production handler observe end-of-request after this PDU;
        # the half-close still allows its response to reach the client.
        client.shutdown(socket.SHUT_WR)
        _counts["tcp_pdus_sent"] += 1
        _tcp.handle_request()
        if _target_exception is not None:
            exc = _target_exception
            globals()["_target_exception"] = None
            _record_finding(exc, data)
        try:
            response = client.recv(65536)
            if response:
                _counts["response_bytes_received"] += len(response)
        except (TimeoutError, socket.timeout, ConnectionError, OSError):
            pass
    except (TimeoutError, socket.timeout, ConnectionError, OSError):
        pass
    finally:
        client.close()
        _write_metrics()


def main():
    atheris.Setup(sys.argv, TestOneInput)
    try:
        atheris.Fuzz()
    finally:
        if _server is not None:
            _shutdown_and_report()


if __name__ == "__main__":
    main()
