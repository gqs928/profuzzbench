#!/usr/bin/env python3
import argparse
import json
import os
import socket
import subprocess
import time
from pathlib import Path

def recv_available(sock, timeout=0.3):
    sock.settimeout(timeout)
    out = bytearray()
    while True:
        try:
            block = sock.recv(4096)
        except (TimeoutError, socket.timeout):
            break
        if not block:
            break
        out.extend(block)
    return bytes(out)

def telnet_replies(data):
    """Answer the server's option requests as a small RFC 854 client would."""
    out = bytearray()
    i = 0
    while i < len(data):
        if data[i] != 255:
            i += 1
            continue
        if i + 1 >= len(data):
            break
        command = data[i + 1]
        if command == 250:  # Answer standard terminal/environment requests.
            end = data.find(b"\xff\xf0", i + 2)
            if end < 0:
                break
            body = data[i + 2:end]
            if len(body) >= 2 and body[0] == 24 and body[1] == 1:  # TTYPE SEND
                out.extend((255, 250, 24, 0))
                out.extend(b"xterm")
                out.extend((255, 240))
            elif len(body) >= 2 and body[0] == 39 and body[1] == 1:  # NEW-ENVIRON SEND
                out.extend((255, 250, 39, 0, 0))
                out.extend(b"USER")
                out.extend((1,))
                out.extend(b"fuzzer")
                out.extend((255, 240))
            i = end + 2
            continue
        if command == 255:  # Escaped IAC data.
            i += 2
            continue
        if command in (251, 252, 253, 254) and i + 2 < len(data):
            option = data[i + 2]
            if command == 253:  # DO: agree to options needed for a terminal client.
                if option in (24, 31, 39):
                    out.extend((255, 251, option))  # WILL TTYPE/NAWS/NEW-ENVIRON
                    if option == 31:
                        out.extend((255, 250, 31, 0, 80, 0, 24, 255, 240))
                else:
                    out.extend((255, 252, option))  # WONT unsupported option
            elif command == 251:  # WILL: accept server-side suppress-go-ahead.
                out.extend((255, 253 if option == 3 else 254, option))
            elif command == 254:  # DONT
                out.extend((255, 252, option))
            else:  # WONT
                out.extend((255, 254, option))
            i += 3
            continue
        i += 2
    return bytes(out)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--output', required=True)
    args = ap.parse_args()
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    log = open(out.with_suffix('.server.log'), 'wb')
    proc = subprocess.Popen(['/opt/inetutils/inetd', '-d', '/work/inetd.conf'], stdout=log, stderr=log)
    record = {'target': '/opt/inetutils/telnetd through inetd', 'address': '127.0.0.1:2323'}
    try:
        deadline = time.monotonic() + 10
        sock = None
        while time.monotonic() < deadline:
            if proc.poll() is not None:
                raise RuntimeError(f'inetd exited early with {proc.returncode}')
            try:
                sock = socket.create_connection(('127.0.0.1', 2323), timeout=1)
                break
            except OSError:
                time.sleep(0.1)
        if sock is None:
            raise RuntimeError('Telnet listener did not become ready')
        sock.settimeout(2)
        initial = recv_available(sock, timeout=0.5)
        # Answer the target's option requests before sending application data.
        response = bytearray(initial)
        replies = telnet_replies(initial)
        if replies:
            sock.sendall(replies)
        for _ in range(5):
            new_data = recv_available(sock, timeout=0.15)
            if not new_data:
                break
            response.extend(new_data)
            replies = telnet_replies(new_data)
            if replies:
                sock.sendall(replies)
        sock.sendall(b'test-user\r\n')
        response.extend(recv_available(sock, timeout=1))
        sock.close()
        record.update({'connected': True, 'initial_bytes': len(initial), 'response_bytes': len(response),
                       'received_iac': 255 in response, 'received_login_prompt': b'login:' in response.lower(),
                       'response_hex': bytes(response).hex()})
        if not record['received_iac'] or not record['received_login_prompt']:
            raise RuntimeError(f'expected Telnet negotiation and login prompt, got {bytes(response[:200])!r}')
        record['passed'] = True
    except Exception as exc:
        record.update({'passed': False, 'error': repr(exc), 'inetd_exit': proc.poll()})
        out.write_text(json.dumps(record, indent=2) + '\n')
        raise
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
        log.close()
    out.write_text(json.dumps(record, indent=2) + '\n')
    print(json.dumps(record, indent=2))

if __name__ == '__main__':
    main()
