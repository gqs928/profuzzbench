#!/usr/bin/env python3
import socket, struct, sys
host=sys.argv[1] if len(sys.argv)>1 else "127.0.0.1"
port=int(sys.argv[2]) if len(sys.argv)>2 else 179
marker=b"\xff"*16
caps=bytes([1,4])+struct.pack("!HBB",1,0,1)+bytes([65,4])+struct.pack("!I",65001)
params=bytes([2,len(caps)])+caps
payload=struct.pack("!BHH4sB",4,2342,90,b"\x0a\x00\x00\x02",len(params))+params
open_msg=marker+struct.pack("!HB",19+len(payload),1)+payload
keepalive=marker+struct.pack("!HB",19,4)
def recv_msg(sock):
    data=b""
    while len(data)<19:
        part=sock.recv(19-len(data))
        if not part: raise RuntimeError("peer closed before BGP header")
        data+=part
    size=struct.unpack("!H",data[16:18])[0]
    while len(data)<size:
        part=sock.recv(size-len(data))
        if not part: raise RuntimeError("peer closed before full BGP message")
        data+=part
    return data
with socket.create_connection((host,port),timeout=5) as s:
    s.settimeout(5);s.sendall(open_msg);response_open=recv_msg(s)
    if response_open[18]!=1: raise RuntimeError(f"expected OPEN(1), received type {response_open[18]}")
    s.sendall(keepalive);response_keepalive=recv_msg(s)
    if len(response_keepalive)!=19 or response_keepalive[18]!=4: raise RuntimeError("expected KEEPALIVE(4)")
print(f"PASS peer={host}:{port} received=OPEN({len(response_open)} bytes),KEEPALIVE({len(response_keepalive)} bytes)")
