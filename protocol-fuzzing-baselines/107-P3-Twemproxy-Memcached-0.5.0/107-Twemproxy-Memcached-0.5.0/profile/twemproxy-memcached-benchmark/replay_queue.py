#!/usr/bin/env python3
"""Replay each Memcached ASCII sample against a fresh proxy/backend pair."""
from __future__ import annotations

import argparse
import json
import socket
import os
import subprocess
import time
from pathlib import Path


def replay(path: Path, timeout: float, index: int) -> dict[str, object]:
    data = path.read_bytes()
    started = time.monotonic()
    workdir = Path(os.environ.get('WORKDIR', '/tmp/twemproxy-bench'))
    logdir = Path(os.environ.get('TARGET_LOG_DIR', str(workdir / 'logs')))
    before = set(logdir.glob('*.log')) if logdir.exists() else set()
    start = subprocess.run(['/opt/benchmark/reset-target.sh'], capture_output=True, text=True, timeout=30)
    if start.returncode:
        return {'sample': path.name, 'bytes': len(data), 'status': 'reset_failure',
                'reset_exit_code': start.returncode, 'reset_stderr': start.stderr[-500:]}
    event = 'timeout'
    reply_bytes = 0
    error = None
    try:
        with socket.create_connection(('127.0.0.1', 11211), timeout=2) as sock:
            sock.settimeout(min(timeout, 0.2))
            sock.sendall(data)
            while reply_bytes < 1024 * 1024:
                block = sock.recv(65536)
                if not block:
                    event = 'eof'
                    break
                reply_bytes += len(block)
                event = 'response'
    except socket.timeout:
        event = 'response' if reply_bytes else 'timeout'
    except OSError as exc:
        event = 'connect_or_io_error'
        error = f'{type(exc).__name__}: {exc}'
    logs = set(logdir.glob('*.log')) - before if logdir.exists() else set()
    try:
        os.kill(int((workdir / 'nutcracker.pid').read_text()), 0)
        target_alive = True
    except (OSError, ValueError, FileNotFoundError):
        target_alive = False
    sanitizer = False
    for log in logs:
        try:
            contents = log.read_bytes()
        except OSError:
            continue
        if b'AddressSanitizer' in contents or b'UndefinedBehaviorSanitizer' in contents:
            sanitizer = True
    status = 'sanitizer_failure' if sanitizer else 'pass'
    return {
        'sample': path.name, 'bytes': len(data), 'event': event, 'response_bytes': reply_bytes,
        'target_alive_after_send': target_alive, 'sanitizer_diagnostic': sanitizer,
        'status': status, 'elapsed_seconds': round(time.monotonic() - started, 3),
        **({'error': error} if error else {}),
    }


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument('corpus', type=Path)
    ap.add_argument('output', type=Path)
    ap.add_argument('--timeout', type=float, default=2.0)
    ap.add_argument('--max-cases', type=int, default=10000)
    args = ap.parse_args()
    if not 0 < args.timeout <= 30 or not 1 <= args.max_cases <= 10000:
        ap.error('timeout must be in (0,30], max-cases in [1,10000]')
    samples = sorted(p for p in args.corpus.rglob('*') if p.is_file() and
                     (p.name.endswith('.raw') or p.name.startswith('id:')))
    omitted = max(0, len(samples) - args.max_cases)
    samples = samples[:args.max_cases]
    rows = [replay(path, args.timeout, i) for i, path in enumerate(samples, 1)]
    subprocess.run(['/opt/benchmark/stop-services.sh'], check=False)
    failures = [row for row in rows if row['status'] != 'pass']
    args.output.parent.mkdir(parents=True, exist_ok=True)
    report = {
        'implementation': 'Twemproxy 0.5.0', 'protocol': 'Memcached ASCII over TCP',
        'replay_semantics': 'fresh Twemproxy and Memcached backend for every sample',
        'timeout_seconds': args.timeout, 'samples_found': len(samples) + omitted,
        'samples_replayed': len(rows), 'samples_omitted': omitted, 'failures': len(failures),
        'event_counts': {name: sum(row.get('event') == name for row in rows)
                         for name in ('response', 'eof', 'timeout', 'connect_or_io_error')},
        'rows': rows,
    }
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in report.items() if k != 'rows'}, indent=2))
    return 1 if failures or omitted else 0


if __name__ == '__main__':
    raise SystemExit(main())
