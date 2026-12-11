#!/usr/bin/env python3
import socket,struct,sys
host=sys.argv[1] if len(sys.argv)>1 else '127.0.0.1';port=int(sys.argv[2]) if len(sys.argv)>2 else 179
marker=b'\xff'*16
caps=bytes([1,4])+struct.pack('!HBB',1,0,1)+bytes([65,4])+struct.pack('!I',65001)
params=bytes([2,len(caps)])+caps
payload=struct.pack('!BHH4sB',4,65001,90,b'\x0a\x00\x00\x02',len(params))+params
opened=marker+struct.pack('!HB',19+len(payload),1)+payload
keepalive=marker+struct.pack('!HB',19,4)
def recvmsg(s):
 data=b''
 while len(data)<19:
  b=s.recv(19-len(data))
  if not b:raise RuntimeError('target closed before BGP header')
  data+=b
 n=struct.unpack('!H',data[16:18])[0]
 while len(data)<n:
  b=s.recv(n-len(data))
  if not b:raise RuntimeError('target closed before complete BGP message')
  data+=b
 return data
with socket.create_connection((host,port),timeout=5) as s:
 s.settimeout(5);s.sendall(opened);r1=recvmsg(s)
 if r1[18]!=1:raise RuntimeError(f'expected BGP OPEN, got type {r1[18]}')
 s.sendall(keepalive);r2=recvmsg(s)
 if len(r2)!=19 or r2[18]!=4:raise RuntimeError(f'expected BGP KEEPALIVE, got type {r2[18] if len(r2)>18 else "short"}')
print(f'PASS peer={host}:{port} received=OPEN({len(r1)} bytes),KEEPALIVE({len(r2)} bytes)')
