#!/usr/bin/env python3
"""Replay SSDB input files against a fresh server and LevelDB directory."""
from __future__ import annotations
import argparse, json, os, socket, subprocess, time
from pathlib import Path

def replay(path: Path, timeout: float) -> dict[str, object]:
    data=path.read_bytes(); started=time.monotonic()
    proc=subprocess.run(['/opt/ssdb/reset-target.sh'],capture_output=True,text=True,timeout=40)
    if proc.returncode:
        return {'sample':path.name,'bytes':len(data),'status':'reset_failure','exit_code':proc.returncode,'stderr':proc.stderr[-500:]}
    event, reply_bytes, error='timeout',0,None
    try:
        with socket.create_connection(('127.0.0.1',8888),timeout=2) as sock:
            sock.settimeout(min(timeout,0.2)); sock.sendall(data)
            while reply_bytes < 1024*1024:
                chunk=sock.recv(65536)
                if not chunk: event='eof'; break
                reply_bytes += len(chunk); event='response'
    except socket.timeout: event='response' if reply_bytes else 'timeout'
    except OSError as exc: event='connect_or_io_error'; error=f'{type(exc).__name__}: {exc}'
    pidfile=Path(os.environ.get('WORKDIR','/tmp/ssdb-bench'))/'ssdb.pid'
    try:
        os.kill(int(pidfile.read_text()), 0); alive=True
    except (OSError, ValueError, FileNotFoundError): alive=False
    result={'sample':path.name,'bytes':len(data),'event':event,'response_bytes':reply_bytes,
            'target_alive_after_send':alive,'status':'pass' if alive else 'target_exited',
            'elapsed_seconds':round(time.monotonic()-started,3)}
    if error: result['error']=error
    return result

def main() -> int:
    ap=argparse.ArgumentParser(); ap.add_argument('corpus',type=Path); ap.add_argument('output',type=Path)
    ap.add_argument('--timeout',type=float,default=2); ap.add_argument('--max-cases',type=int,default=10000); args=ap.parse_args()
    if not 0<args.timeout<=30 or not 1<=args.max_cases<=10000: ap.error('invalid timeout or case limit')
    all_samples=sorted(p for p in args.corpus.rglob('*') if p.is_file() and (p.suffix=='.raw' or p.name.startswith('id:')))
    omitted=max(0,len(all_samples)-args.max_cases); samples=all_samples[:args.max_cases]
    rows=[replay(p,args.timeout) for p in samples]
    subprocess.run(['/opt/ssdb/stop-services.sh'],check=False)
    failures=[r for r in rows if r['status']!='pass']
    report={'implementation':'SSDB 1.9.9','protocol':'native SSDB TCP','replay_semantics':'fresh server and LevelDB directory per sample',
            'timeout_seconds':args.timeout,'samples_found':len(all_samples),'samples_replayed':len(rows),'samples_omitted':omitted,
            'failures':len(failures),'event_counts':{e:sum(r.get('event')==e for r in rows) for e in ('response','eof','timeout','connect_or_io_error')},'rows':rows}
    args.output.parent.mkdir(parents=True,exist_ok=True); args.output.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({k:v for k,v in report.items() if k!='rows'},indent=2)); return 1 if failures or omitted else 0

if __name__=='__main__': raise SystemExit(main())
