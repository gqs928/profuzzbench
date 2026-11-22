#!/usr/bin/env python3
import json, os, socket, subprocess, sys, time
TARGET = sys.argv[1] if len(sys.argv) > 1 else '/opt/uftpd-install/sbin/uftpd'
PORT = int(os.environ.get('FTP_PORT', '2121'))
ROOT = os.environ.get('FTPSHARE', '/opt/ftproot')
cmd=[TARGET,'-n','-o',f'ftp={PORT},tftp=0,writable','-p','/tmp/uftpd-smoke.pid',ROOT]
p=subprocess.Popen(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
result={'target_command':cmd,'port':PORT,'passed':False}

def recv_line(sock):
  data=bytearray()
  while b'\n' not in data:
    chunk=sock.recv(4096)
    if not chunk: break
    data.extend(chunk)
  return bytes(data)

try:
  deadline=time.monotonic()+5
  while time.monotonic()<deadline:
    if p.poll() is not None: raise RuntimeError(f'target exited before listener: {p.returncode}')
    try:
      s=socket.create_connection(('127.0.0.1',PORT),timeout=.3); break
    except OSError: time.sleep(.05)
  else: raise RuntimeError('FTP listener readiness timeout')
  with s:
    s.settimeout(.5)
    chunks=[]
    try: chunks.append(recv_line(s))
    except TimeoutError: pass
    result['banner']=b''.join(chunks).decode('latin1','replace')
    # UFTPD's protocol reader consumes one command per recv(). Keep each FTP
    # request/reply turn separate; pipelining several commands in one write
    # makes the target parse only the first command from that TCP read.
    for command in (b'USER anonymous\r\n', b'PASS guest\r\n', b'PWD\r\n', b'QUIT\r\n'):
      s.sendall(command)
      chunks.append(recv_line(s))
    result['responses']=b''.join(chunks).decode('latin1','replace')
    result['response_codes']=[line[:3] for line in result['responses'].splitlines() if len(line)>=3 and line[:3].isdigit()]
  target_output,_=p.communicate(timeout=2)
  result['target_exit_code']=p.returncode
  result['target_output']=target_output[-4000:]
  result['passed']=result['responses'].startswith('220') and '230' in result['response_codes'] and '257' in result['response_codes'] and '221' in result['response_codes'] and p.returncode==0
except Exception as e:
  result['error']=repr(e)
  if p.poll() is None: p.terminate()
  try: p.wait(timeout=2)
  except subprocess.TimeoutExpired: p.kill(); p.wait()
  result['target_exit_code']=p.returncode
finally:
  print(json.dumps(result,indent=2))
if not result['passed']: sys.exit(1)
