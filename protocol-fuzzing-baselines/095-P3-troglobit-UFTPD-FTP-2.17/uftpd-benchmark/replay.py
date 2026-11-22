#!/usr/bin/env python3
import argparse
import json
import re
import socket
import struct
import subprocess
import time
from pathlib import Path


def listener_ready(port):
    port_hex = f"{port:04X}"
    for table in (Path('/proc/net/tcp'), Path('/proc/net/tcp6')):
        try:
            lines = table.read_text().splitlines()[1:]
        except OSError:
            continue
        for line in lines:
            fields = line.split()
            if len(fields) > 3 and fields[1].rsplit(':', 1)[-1].upper() == port_hex and fields[3] == '0A':
                return True
    return False


def messages_from_file(path):
    data = path.read_bytes()
    # Only original seed files use the raw-transcript form. AFLNet may retain
    # the original ".raw" suffix in queue names, but those files are still
    # little-endian length-prefixed packet streams.
    if path.suffix == '.raw' and path.name.startswith('seed_'):
        messages = data.splitlines(keepends=True)
        if not messages or any(not message.endswith(b'\r\n') for message in messages):
            raise ValueError('raw FTP seed must contain CRLF-terminated commands')
        return messages, 'raw FTP CRLF transcript'

    messages = []
    offset = 0
    while offset < len(data):
        if len(data) - offset < 4:
            raise ValueError(f'truncated AFLNet message length at byte {offset}')
        size = struct.unpack_from('<I', data, offset)[0]
        offset += 4
        if size == 0 or size > len(data) - offset:
            raise ValueError(f'invalid AFLNet message size {size} at byte {offset - 4}')
        messages.append(data[offset:offset + size])
        offset += size
    if not messages:
        raise ValueError('no FTP messages found')
    return messages, 'AFLNet little-endian uint32 length-prefixed messages'


def read_reply(reader):
    first = reader.readline()
    if not first:
        raise ConnectionError('control connection closed before FTP reply')
    lines = [first]
    match = re.match(rb'^(\d{3})([- ])', first)
    if match and match.group(2) == b'-':
        terminator = match.group(1) + b' '
        while len(lines) < 64:
            line = reader.readline()
            if not line:
                raise ConnectionError('control connection closed during multiline FTP reply')
            lines.append(line)
            if line.startswith(terminator):
                break
        else:
            raise TimeoutError('too many lines in FTP multiline reply')
    text = b''.join(lines)
    code_match = re.match(rb'^(\d{3})', first)
    return (int(code_match.group(1)) if code_match else None), text


def passive_socket(reply, control, timeout):
    epsv = re.search(rb'\(\|\|\|(\d+)\|\)', reply)
    if epsv:
        host = control.getpeername()[0]
        port = int(epsv.group(1))
    else:
        pasv = re.search(rb'\((\d+),(\d+),(\d+),(\d+),(\d+),(\d+)\)', reply)
        if not pasv:
            raise ValueError('PASV/EPSV reply did not contain a data endpoint')
        a, b, c, d, p1, p2 = (int(x) for x in pasv.groups())
        host, port = f'{a}.{b}.{c}.{d}', p1 * 256 + p2
        if host == '0.0.0.0':
            host = control.getpeername()[0]
    deadline = time.monotonic() + timeout
    last_error = None
    while time.monotonic() < deadline:
        try:
            data = socket.create_connection((host, port), timeout=min(.25, timeout))
            data.settimeout(timeout)
            return data
        except OSError as error:
            last_error = error
            time.sleep(.03)
    raise ConnectionError(f'could not connect to FTP passive endpoint {host}:{port}: {last_error}')


def active_listener(command, timeout):
    text = command.decode('latin1', 'replace').strip()
    address_family = socket.AF_INET
    if text.upper().startswith('PORT '):
        fields = text[5:].split(',')
        if len(fields) != 6:
            raise ValueError(f'invalid PORT command: {text!r}')
        nums = [int(x) for x in fields]
        host, port = '.'.join(map(str, nums[:4])), nums[4] * 256 + nums[5]
    elif text.upper().startswith('EPRT '):
        match = re.match(r'EPRT ([^\d\w])([12])\|([^|]+)\|(\d+)\|', text, re.IGNORECASE)
        if not match:
            raise ValueError(f'invalid EPRT command: {text!r}')
        address_family = socket.AF_INET if match.group(2) == '1' else socket.AF_INET6
        host, port = match.group(3), int(match.group(4))
    else:
        return None
    listener = socket.socket(address_family, socket.SOCK_STREAM)
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.settimeout(timeout)
    listener.bind((host, port))
    listener.listen(1)
    return listener


def transfer_command(command):
    text = command.decode('latin1', 'replace').strip()
    verb = text.split(None, 1)[0].upper() if text else ''
    return verb in {'LIST', 'NLST', 'MLSD', 'RETR', 'STOR', 'STOU', 'APPE'}


def replay_session(path, args):
    messages, encoding = messages_from_file(path)
    subprocess.run(['/opt/uftpd-benchmark/clean.sh'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    log_path = Path(args.log)
    log_path.parent.mkdir(parents=True, exist_ok=True)
    log_offset = log_path.stat().st_size if log_path.exists() else 0
    server = subprocess.Popen(
        [args.target, '-n', '-o', f'ftp={args.port},tftp=0,writable', '-p', '/tmp/uftpd-replay.pid', args.root],
        stdout=(log_stream := log_path.open('ab')), stderr=subprocess.STDOUT)
    control = None
    reader = None
    passive = None
    active = None
    record = {
        'name': path.name,
        'size': path.stat().st_size,
        'message_count': len(messages),
        'replay_encoding': encoding,
        'server_started': False,
        'reply_codes': [],
        'data_bytes': 0,
        'data_endpoint_setup_errors': [],
        'transport_error': None,
        'target_exit_code': None,
        'target_crash': False,
        'sanitizer_finding': False,
    }
    try:
        deadline = time.monotonic() + args.case_timeout
        while time.monotonic() < deadline and server.poll() is None and not listener_ready(args.port):
            time.sleep(.02)
        record['server_started'] = listener_ready(args.port)
        if not record['server_started']:
            raise TimeoutError('FTP listener did not become ready')

        control = socket.create_connection(('127.0.0.1', args.port), timeout=args.case_timeout)
        control.settimeout(args.case_timeout)
        reader = control.makefile('rb')
        code, reply = read_reply(reader)
        record['reply_codes'].append(code)
        record['banner'] = reply.decode('latin1', 'replace')

        for message in messages:
            command = message.decode('latin1', 'replace').strip('\r\n')
            verb = command.split(None, 1)[0].upper() if command.strip() else ''
            if active is not None and verb in {'PORT', 'EPRT'}:
                active.close()
                active = None
            if verb in {'PORT', 'EPRT'}:
                try:
                    active = active_listener(message, args.case_timeout)
                except (OSError, ValueError) as error:
                    # Mutated PORT/EPRT bytes still need to reach the target.
                    # A replay helper that insists every mutated endpoint be
                    # locally bindable would silently skip exactly those inputs.
                    record['data_endpoint_setup_errors'].append(repr(error))
                    active = None

            control.sendall(message)
            code, reply = read_reply(reader)
            record['reply_codes'].append(code)

            if verb in {'PASV', 'EPSV'} and code in (227, 229):
                if passive is not None:
                    passive.close()
                passive = passive_socket(reply, control, args.case_timeout)

            if transfer_command(message) and code in (125, 150):
                data = passive
                if data is None and active is not None:
                    data, _ = active.accept()
                    data.settimeout(args.case_timeout)
                if data is None:
                    raise ConnectionError(f'{verb} received {code} but no FTP data endpoint was negotiated')
                try:
                    if verb in {'STOR', 'STOU', 'APPE'}:
                        payload = b'benchmark-seed-data\n'
                        data.sendall(payload)
                        record['data_bytes'] += len(payload)
                        data.shutdown(socket.SHUT_WR)
                        while data.recv(4096):
                            pass
                    else:
                        while True:
                            chunk = data.recv(4096)
                            if not chunk:
                                break
                            record['data_bytes'] += len(chunk)
                finally:
                    data.close()
                    if data is passive:
                        passive = None
                code, reply = read_reply(reader)
                record['reply_codes'].append(code)

        record['replay_exit_code'] = 0
    except Exception as error:
        record['transport_error'] = repr(error)
        record['replay_exit_code'] = 1
    finally:
        if passive is not None:
            passive.close()
        if active is not None:
            active.close()
        if reader is not None:
            reader.close()
        if control is not None:
            control.close()
        if server.poll() is None:
            try:
                server.wait(timeout=1)
                record['forced_cleanup'] = False
            except subprocess.TimeoutExpired:
                server.terminate()
                try:
                    server.wait(timeout=1)
                except subprocess.TimeoutExpired:
                    server.kill()
                    server.wait()
                record['forced_cleanup'] = True
        record['target_exit_code'] = server.returncode
        log_stream.close()
        with log_path.open('rb') as stream:
            stream.seek(log_offset)
            target_log = stream.read().decode('utf-8', 'replace')
        record['target_log'] = target_log[-6000:]
        record['sanitizer_finding'] = bool(re.search(r'ERROR: (?:AddressSanitizer|LeakSanitizer)|runtime error:', target_log))
        record['target_crash'] = record['sanitizer_finding'] or server.returncode not in (0, -15, -9)
        record['server_survived_case'] = not record['target_crash']
    return record


parser = argparse.ArgumentParser()
parser.add_argument('input_dir')
parser.add_argument('--target', default='/opt/uftpd-install/sbin/uftpd')
parser.add_argument('--root', default='/opt/ftproot')
parser.add_argument('--port', type=int, default=2121)
parser.add_argument('--out', required=True)
parser.add_argument('--log')
parser.add_argument('--case-timeout', type=float, default=5)
args = parser.parse_args()
if not args.log:
    args.log = str(Path(args.out).with_suffix('.server.log'))

indir = Path(args.input_dir)
files = sorted(path for path in indir.iterdir() if path.is_file() and not path.name.startswith('.')
               and (path.suffix == '.raw' if indir.name == 'seeds' else path.name != 'SHA256SUMS'))
results = [replay_session(path, args) for path in files]
summary = {
    'implementation': 'troglobit/uftpd',
    'protocol': 'FTP control channel/TCP with local active/passive data endpoint support',
    'input_dir': str(indir),
    'input_count': len(results),
    'sent_count': sum(record.get('replay_exit_code') == 0 for record in results),
    'data_endpoint_setup_error_count': sum(len(record.get('data_endpoint_setup_errors', [])) for record in results),
    'transport_error_count': sum(bool(record.get('transport_error')) for record in results),
    'target_crash_count': sum(bool(record.get('target_crash')) for record in results),
    'sanitizer_finding_count': sum(bool(record.get('sanitizer_finding')) for record in results),
    'server_survived_all': all(record.get('server_survived_case') for record in results),
    'cases': results,
}
Path(args.out).write_text(json.dumps(summary, indent=2) + '\n')
print(json.dumps({key: value for key, value in summary.items() if key != 'cases'}, indent=2))
if summary['input_count'] == 0 or summary['transport_error_count'] or summary['target_crash_count'] or not summary['server_survived_all']:
    raise SystemExit(1)
