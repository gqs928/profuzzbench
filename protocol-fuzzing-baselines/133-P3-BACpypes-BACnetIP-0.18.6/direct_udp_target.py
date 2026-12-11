#!/usr/bin/env python3.13
"""Drive BACpypes' production BACnet/IP UDP and service path on loopback."""
import atexit
import socket
import sys
import time
import os

import asyncore
import atheris

with atheris.instrument_imports():
    from bacpypes import core
    from bacpypes.app import BIPSimpleApplication
    from bacpypes.appservice import ApplicationServiceAccessPoint
    from bacpypes.bvllservice import BIPSimple
    from bacpypes.local.device import LocalDeviceObject
    from bacpypes.udp import UDPDirector

MAX_DATAGRAM = 1476
INPUTS = UDP_SENT = UDP_RECEIVED = BVLC_ACCEPTED = APDU_DISPATCHED = 0
WHO_IS_HANDLED = OUTBOUND_SENT = RESPONSES = SOCKET_ERRORS = 0

_original_response = UDPDirector._response


def _count_response(self, pdu):
    global UDP_RECEIVED
    UDP_RECEIVED += 1
    return _original_response(self, pdu)


UDPDirector._response = _count_response
_original_write = UDPDirector.handle_write


def _count_write(self):
    global OUTBOUND_SENT
    queued = self.request.qsize()
    _original_write(self)
    if queued > self.request.qsize():
        OUTBOUND_SENT += 1


UDPDirector.handle_write = _count_write

_original_bip_confirmation = BIPSimple.confirmation


def _count_bvlc(self, pdu):
    global BVLC_ACCEPTED
    BVLC_ACCEPTED += 1
    return _original_bip_confirmation(self, pdu)


BIPSimple.confirmation = _count_bvlc
_original_apdu_indication = ApplicationServiceAccessPoint.indication


def _count_apdu_dispatch(self, pdu):
    global APDU_DISPATCHED
    APDU_DISPATCHED += 1
    return _original_apdu_indication(self, pdu)


ApplicationServiceAccessPoint.indication = _count_apdu_dispatch

_reservation = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
_reservation.bind(("127.0.0.1", 0))
SERVER_PORT = _reservation.getsockname()[1]
_reservation.close()
APP = BIPSimpleApplication(
    LocalDeviceObject(
        objectName="BACpypesDirectDrive",
        objectIdentifier=12345,
        maxApduLengthAccepted=1024,
        segmentationSupported="segmentedBoth",
        vendorIdentifier=15,
        vendorName="BACpypes",
    ),
    "127.0.0.1:%d" % SERVER_PORT,
)

_original_do_whois = APP.do_WhoIsRequest


def _count_whois(apdu):
    global WHO_IS_HANDLED
    WHO_IS_HANDLED += 1
    return _original_do_whois(apdu)


APP.do_WhoIsRequest = _count_whois
CLIENT = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
CLIENT.setblocking(False)


def _close():
    try:
        CLIENT.close()
        APP.close_socket()
    except Exception:
        pass


atexit.register(_close)


def TestOneInput(data):
    global INPUTS, UDP_SENT, BVLC_ACCEPTED, APDU_DISPATCHED, RESPONSES, SOCKET_ERRORS
    INPUTS += 1
    if len(data) > MAX_DATAGRAM:
        data = data[:MAX_DATAGRAM]
    if not data:
        return
    try:
        CLIENT.sendto(data, ("127.0.0.1", SERVER_PORT))
        UDP_SENT += 1
    except OSError:
        SOCKET_ERRORS += 1
        return

    # UDPDirector defers its confirmation; advance BACpypes' real asyncore and
    # deferred callback loops until the datagram reaches service dispatch.
    deadline = time.monotonic() + 0.006
    while time.monotonic() < deadline:
        asyncore.loop(timeout=0, count=1)
        core.run_once()

    try:
        while True:
            CLIENT.recvfrom(65535)
            RESPONSES += 1
    except BlockingIOError:
        pass
    except OSError:
        SOCKET_ERRORS += 1
    if INPUTS <= 20 or INPUTS % 100 == 0:
        _stats()


def _stats():
    line = (
        "BACPYPES_DIRECT_FINAL inputs=%d udp_sent=%d udp_received=%d "
        "bvlc_npdu_dispatched=%d apdu_dispatched=%d who_is_handled=%d "
        "outbound_sent=%d responses=%d "
        "socket_errors=%d\n"
    ) % (INPUTS, UDP_SENT, UDP_RECEIVED, BVLC_ACCEPTED, APDU_DISPATCHED,
         WHO_IS_HANDLED, OUTBOUND_SENT, RESPONSES, SOCKET_ERRORS)
    sys.stderr.write(line + "\n")
    sys.stderr.flush()
    metrics_path = os.environ.get("BACPYPES_METRICS_FILE")
    if metrics_path:
        with open(metrics_path, "w", encoding="utf-8") as metrics_file:
            metrics_file.write(line + "\n")


atexit.register(_stats)
if os.environ.get("BACPYPES_REPLAY_CORPUS"):
    from pathlib import Path
    corpus = Path(os.environ["BACPYPES_REPLAY_CORPUS"])
    replayed = 0
    for input_path in sorted(path for path in corpus.iterdir() if path.is_file()):
        TestOneInput(input_path.read_bytes())
        replayed += 1
    sys.stderr.write("BACPYPES_REPLAY_FILES=%d\n" % replayed)
    _stats()
else:
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()
    _stats()
