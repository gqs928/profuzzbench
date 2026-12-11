#!/usr/bin/env python3
"""Send mutated TLS 1.3 ClientHello records to GnuTLS over loopback TCP."""
import argparse, collections, json, random, socket, time
from pathlib import Path

def recv_exact(sock, size):
    chunks=[]; remaining=size
    while remaining:
        chunk=sock.recv(remaining)
        if not chunk: break
        chunks.append(chunk); remaining-=len(chunk)
    return b"".join(chunks)

def mutate(seed, rng, iteration):
    data=bytearray(seed)
    if iteration % 4 == 0: return bytes(data)
    for _ in range(rng.randint(1,4)):
        offset=rng.randrange(9,len(data)); data[offset] ^= 1 << rng.randrange(8)
    return bytes(data)

def main():
    p=argparse.ArgumentParser(); p.add_argument('--host',default='127.0.0.1'); p.add_argument('--port',type=int,default=2446)
    p.add_argument('--seconds',type=float,default=5); p.add_argument('--seed',type=int,default=146)
    p.add_argument('--corpus',default=str(Path(__file__).resolve().parents[1]/'results/raw-clienthello-records'))
    p.add_argument('--log',required=True); p.add_argument('--summary-only',action='store_true'); a=p.parse_args()
    corpus=sorted(Path(a.corpus).glob('*.tls')); seeds=[f.read_bytes() for f in corpus]
    if not seeds: raise SystemExit('no raw TLS ClientHello records found')
    rng=random.Random(a.seed); deadline=time.monotonic()+a.seconds
    counts={'requests':0,'responses':0,'handshake_records':0,'alerts':0,'timeouts':0,'connection_errors':0,'response_bytes':0}
    shapes=collections.Counter(); streak=0
    with open(a.log,'w',encoding='utf-8') as log:
        while time.monotonic()<deadline:
            packet=mutate(seeds[counts['requests']%len(seeds)],rng,counts['requests']+1); counts['requests']+=1
            kind=None; size=0
            try:
                with socket.create_connection((a.host,a.port),timeout=1) as sock:
                    streak=0; sock.settimeout(.5); sock.sendall(packet); header=recv_exact(sock,5)
                    if len(header)==5:
                        size=int.from_bytes(header[3:5],'big'); body=recv_exact(sock,size)
                        if len(body)==size:
                            kind=header[0]; counts['responses']+=1; counts['response_bytes']+=5+len(body)
                            if kind==22: counts['handshake_records']+=1
                            elif kind==21: counts['alerts']+=1
                            shapes[f'{kind}:{size}']+=1
                if not a.summary_only: log.write(json.dumps({'request':counts['requests'],'type':kind,'record_bytes':size})+'\n'); log.flush()
            except socket.timeout: counts['timeouts']+=1
            except OSError as exc:
                counts['connection_errors']+=1; streak+=1
                if a.summary_only: log.write(json.dumps({'request':counts['requests'],'error':str(exc)})+'\n'); log.flush()
                if streak>=10: break
    summary={**counts,'seconds':a.seconds,'seed':a.seed,'corpus_files':len(corpus),'response_shapes':dict(shapes)}
    print(json.dumps(summary,sort_keys=True)); Path(a.log+'.summary.json').write_text(json.dumps(summary,indent=2,sort_keys=True))
    if not counts['requests'] or not counts['handshake_records']: raise SystemExit('GnuTLS produced no handshake response records')

if __name__=='__main__': main()
