#!/usr/bin/env python3
import json, os, socket, struct, subprocess, sys, time
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=Path(__file__).resolve().parent
queue=out/'fuzz'/'queue'
entries=sorted(p for p in queue.iterdir() if p.is_file())
records=[]
def read_bgp(sock):
    sock.settimeout(2.0)
    header=b''
    while len(header)<19:
        chunk=sock.recv(19-len(header))
        if not chunk: raise EOFError('peer closed before a full BGP header')
        header+=chunk
    length=struct.unpack('!H',header[16:18])[0]
    if length<19 or length>4096: return {'header_length':length,'type':header[18],'complete':False}
    data=header
    while len(data)<length:
        chunk=sock.recv(length-len(data))
        if not chunk: raise EOFError('peer closed before complete BGP message')
        data+=chunk
    return {'header_length':length,'type':data[18],'complete':True}
for index,entry in enumerate(entries):
    case_dir=out/'replay-evidence'/f'{index:03d}'
    case_dir.mkdir(parents=True,exist_ok=True)
    env=os.environ.copy();env['RUN_DIR']=str(case_dir/'server')
    start=subprocess.run(['bash',str(root/'start-gobgpd.sh')],env=env,text=True,capture_output=True)
    result={'file':entry.name,'size':entry.stat().st_size,'target_start_rc':start.returncode}
    (case_dir/'target-start.stdout').write_text(start.stdout)
    (case_dir/'target-start.stderr').write_text(start.stderr)
    try:
        if start.returncode:
            result['outcome']='target_start_failed'
        else:
            try:
                with socket.create_connection(('127.0.0.1',179),timeout=2) as sock:
                    payload=entry.read_bytes();sock.sendall(payload)
                    try:
                        result['response']=read_bgp(sock)
                        result['outcome']='response'
                    except socket.timeout:
                        result['outcome']='no_response_timeout'
                    except EOFError as e:
                        result['outcome']='peer_closed';result['detail']=str(e)
            except OSError as e:
                result['outcome']='transport_error';result['detail']=repr(e)
    finally:
        stop=subprocess.run(['bash',str(root/'stop-gobgpd.sh')],env=env,text=True,capture_output=True)
        result['target_stop_rc']=stop.returncode
        (case_dir/'target-stop.stdout').write_text(stop.stdout)
        (case_dir/'target-stop.stderr').write_text(stop.stderr)
    records.append(result)
    print(json.dumps(result,sort_keys=True),flush=True)
(out/'final-queue-replay.json').write_text(json.dumps({'input_count':len(entries),'records':records},indent=2,sort_keys=True)+'\n')
if any(r.get('target_start_rc') or r.get('target_stop_rc') for r in records): sys.exit(2)
