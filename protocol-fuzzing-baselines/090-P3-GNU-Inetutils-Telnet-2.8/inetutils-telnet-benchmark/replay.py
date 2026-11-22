#!/usr/bin/env python3
import argparse
import hashlib
import json
import select
import socket
import subprocess
import time
from pathlib import Path

def recv_quiet(sock, total=0.3, quiet=0.025):
    data = bytearray()
    deadline = time.monotonic() + total
    while time.monotonic() < deadline:
        ready, _, _ = select.select([sock], [], [], quiet)
        if not ready:
            break
        try:
            chunk = sock.recv(8192)
        except OSError:
            break
        if not chunk:
            break
        data.extend(chunk)
    return bytes(data)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('corpus', type=Path)
    ap.add_argument('--output', type=Path, required=True)
    ap.add_argument('--limit', type=int, default=0, help='zero replays every regular file')
    args = ap.parse_args()
    files = sorted(p for p in args.corpus.iterdir() if p.is_file() and p.name not in {'README.txt', 'manifest.txt'})
    if args.limit:
        files = files[:args.limit]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    log = open(args.output.with_suffix('.server.log'), 'wb')
    proc = subprocess.Popen(['/opt/inetutils/inetd', '-d', '/work/inetd.conf'], stdout=log, stderr=log)
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        if proc.poll() is not None:
            raise RuntimeError(f'inetd exited early: {proc.returncode}')
        try:
            probe = socket.create_connection(('127.0.0.1', 2323), timeout=1)
            probe.close()
            break
        except OSError:
            time.sleep(0.1)
    rows = []
    try:
        for path in files:
            payload = path.read_bytes()
            row = {
                'name': path.name,
                'sha256': hashlib.sha256(payload).hexdigest(),
                'input_bytes': len(payload),
                'connect_attempts': 0,
                'connected': False,
                'fully_sent': False,
                'bytes_sent': 0,
            }
            sock = None
            connect_errors = []
            for attempt in range(1, 4):
                row['connect_attempts'] = attempt
                try:
                    sock = socket.create_connection(('127.0.0.1', 2323), timeout=5)
                    row['connected'] = True
                    break
                except OSError as exc:
                    connect_errors.append(repr(exc))
                    time.sleep(0.1)
            if sock is None:
                row.update({'error_stage': 'connect', 'connect_errors': connect_errors,
                            'server_alive': proc.poll() is None})
                rows.append(row)
                continue
            try:
                with sock:
                    sock.setblocking(False)
                    before = recv_quiet(sock, total=0.15)
                    # A single nonblocking send silently truncated some large
                    # queue inputs. Use sendall so replay records the full
                    # payload or an explicit target-side early-close error.
                    sock.settimeout(5)
                    try:
                        sock.sendall(payload)
                        row['bytes_sent'] = len(payload)
                        row['fully_sent'] = True
                    except OSError as exc:
                        row.update({'error_stage': 'send', 'error': repr(exc)})
                    sock.setblocking(False)
                    after = recv_quiet(sock, total=0.3)
                    row.update({'response_bytes': len(before) + len(after),
                                'server_alive': proc.poll() is None})
            except OSError as exc:
                row.update({'error_stage': 'receive', 'error': repr(exc),
                            'server_alive': proc.poll() is None})
            rows.append(row)
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill(); proc.wait()
        log.close()
    summary = {'target': 'GNU Inetutils 2.8 telnetd', 'corpus': str(args.corpus), 'files': len(files),
               'connected': sum(bool(r.get('connected')) for r in rows),
               'fully_sent': sum(bool(r.get('fully_sent')) for r in rows),
               'server_alive': sum(bool(r.get('server_alive')) for r in rows),
               'bytes_sent': sum(r.get('bytes_sent', 0) for r in rows),
               'response_bytes': sum(r.get('response_bytes', 0) for r in rows),
               'send_errors': sum(r.get('error_stage') == 'send' for r in rows),
               'connect_failures': sum(r.get('error_stage') == 'connect' for r in rows)}
    args.output.write_text(json.dumps({'summary': summary, 'cases': rows}, indent=2) + '\n')
    print(json.dumps(summary, indent=2))
    if summary['connected'] != len(files) or summary['server_alive'] != len(files):
        raise SystemExit('replay acceptance failed')

if __name__ == '__main__':
    main()
