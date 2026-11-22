#!/usr/bin/env python3
"""Rewrite only the SSDB work-directory and server listener in its stock config."""
from __future__ import annotations
import argparse
from pathlib import Path

def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument('source', type=Path)
    ap.add_argument('output', type=Path)
    ap.add_argument('--work-dir', required=True)
    ap.add_argument('--port', type=int, default=8888)
    args = ap.parse_args()
    lines = args.source.read_text(encoding='utf-8').splitlines()
    section = ''
    out = []
    seen = {'work_dir': False, 'pidfile': False, 'ip': False, 'port': False}
    for line in lines:
        stripped = line.strip()
        if line and not line[0].isspace() and stripped.endswith(':'):
            section = stripped[:-1]
        if stripped.startswith('work_dir') and '=' in stripped:
            out.append(f'work_dir = {args.work_dir}'); seen['work_dir'] = True; continue
        if stripped.startswith('pidfile') and '=' in stripped:
            out.append(f'pidfile = {args.work_dir}/ssdb.pid'); seen['pidfile'] = True; continue
        if section == 'server' and stripped.startswith('ip:'):
            out.append('\tip: 127.0.0.1'); seen['ip'] = True; continue
        if section == 'server' and stripped.startswith('port:'):
            out.append(f'\tport: {args.port}'); seen['port'] = True; continue
        if section == 'logger' and stripped.startswith('output:'):
            out.append('\toutput: stdout'); continue
        out.append(line)
    missing = [key for key, value in seen.items() if not value]
    if missing:
        raise SystemExit('stock SSDB config was missing expected fields: ' + ', '.join(missing))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text('\n'.join(out) + '\n', encoding='utf-8')
    return 0

if __name__ == '__main__':
    raise SystemExit(main())
