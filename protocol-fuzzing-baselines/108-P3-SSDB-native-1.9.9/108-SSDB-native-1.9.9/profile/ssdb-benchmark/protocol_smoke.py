#!/usr/bin/env python3
"""Exercise the native SSDB length-prefixed TCP protocol against the real server."""
from __future__ import annotations
import argparse, json, socket, subprocess, time
from pathlib import Path

def block(value: bytes) -> bytes:
    return str(len(value)).encode() + b'\n' + value + b'\n'

def packet(*fields: bytes) -> bytes:
    return b''.join(block(x) for x in fields) + b'\n'

def read_packet(sock: socket.socket) -> tuple[bytes, list[bytes]]:
    data = bytearray()
    fields: list[bytes] = []
    cursor = 0
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        while cursor < len(data):
            line_end = data.find(b'\n', cursor)
            if line_end < 0: break
            raw_len = bytes(data[cursor:line_end]).rstrip(b'\r')
            if not raw_len.isdigit(): raise RuntimeError(f'invalid SSDB length line: {raw_len!r}')
            size = int(raw_len)
            start = line_end + 1
            end = start + size
            if end >= len(data): break
            if data[end:end+2] == b'\r\n': next_cursor = end + 2
            elif data[end:end+1] == b'\n': next_cursor = end + 1
            else: break
            fields.append(bytes(data[start:end]))
            cursor = next_cursor
            if data[cursor:cursor+2] == b'\r\n': return bytes(data[:cursor+2]), fields
            if data[cursor:cursor+1] == b'\n': return bytes(data[:cursor+1]), fields
        sock.settimeout(max(0.05, deadline - time.monotonic()))
        chunk = sock.recv(65536)
        if not chunk: raise RuntimeError('EOF before complete SSDB response packet')
        data.extend(chunk)
    raise TimeoutError('SSDB response packet did not terminate')

def main() -> int:
    ap = argparse.ArgumentParser(); ap.add_argument('--report', type=Path); args = ap.parse_args()
    report = {'implementation': 'SSDB 1.9.9', 'protocol': 'native SSDB TCP', 'status': 'failed', 'checks': []}
    started = time.monotonic(); rc = 0
    try:
        subprocess.run(['/opt/ssdb/reset-target.sh'], check=True, timeout=30)
        with socket.create_connection(('127.0.0.1', 8888), timeout=5) as sock:
            sock.sendall(packet(b'version')); _, fields = read_packet(sock)
            if len(fields) < 2 or fields[0] != b'ok': raise RuntimeError(f'version returned {fields!r}')
            report['checks'].append({'check':'version', 'reported_version':fields[1].decode('utf-8','replace')})
            sock.sendall(packet(b'set', b'smoke:key', b'value')); _, fields = read_packet(sock)
            if fields[:1] != [b'ok']: raise RuntimeError(f'set returned {fields!r}')
            report['checks'].append({'check':'set', 'status':fields[0].decode()})
            sock.sendall(packet(b'get', b'smoke:key')); _, fields = read_packet(sock)
            if fields[:2] != [b'ok', b'value']: raise RuntimeError(f'get returned {fields!r}')
            report['checks'].append({'check':'get', 'value_length':len(fields[1])})
            sock.sendall(packet(b'set', b'smoke:binary', b'a\nb')); _, fields = read_packet(sock)
            if fields[:1] != [b'ok']: raise RuntimeError(f'binary set returned {fields!r}')
            sock.sendall(packet(b'get', b'smoke:binary')); _, fields = read_packet(sock)
            if fields[:2] != [b'ok', b'a\nb']: raise RuntimeError(f'embedded-LF get returned {fields!r}')
            report['checks'].append({'check':'embedded-LF value', 'value_length':len(fields[1])})
            sock.sendall(packet(b'del', b'smoke:key')); _, fields = read_packet(sock)
            if fields[:1] != [b'ok']: raise RuntimeError(f'del returned {fields!r}')
            sock.sendall(packet(b'get', b'smoke:key')); _, fields = read_packet(sock)
            if fields[:1] != [b'not_found']: raise RuntimeError(f'missing get returned {fields!r}')
            report['checks'].append({'check':'delete/missing-key', 'status':fields[0].decode()})
        report['status'] = 'pass'
    except Exception as exc:
        report['error'] = f'{type(exc).__name__}: {exc}'; rc = 1
    finally:
        subprocess.run(['/opt/ssdb/stop-services.sh'], check=False)
        report['elapsed_seconds'] = round(time.monotonic()-started, 3)
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True); args.report.write_text(json.dumps(report, indent=2)+'\n')
        print(json.dumps(report, indent=2))
    return rc

if __name__ == '__main__': raise SystemExit(main())
