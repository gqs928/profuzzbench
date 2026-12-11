#!/usr/bin/env python3
"""NFSv3 RPC fuzzer using per-request FreeBSD DTrace FBT function feedback."""

import argparse
import os
import random
import fcntl
import socket
import struct
import subprocess
import sys
import time

RPC_HEADER = 72
MAX_INPUT = 2048


def u32(value):
    return struct.pack(">I", value & 0xFFFFFFFF)


def get32(data, offset):
    return struct.unpack_from(">I", data, offset)[0]


def pad(data):
    return data + bytes((-len(data)) % 4)


def auth_header(xid, program, version, procedure):
    machine = b"freebsd-fuzz"
    return b"".join((
        u32(xid), u32(0), u32(2), u32(program), u32(version), u32(procedure),
        u32(1), u32(8 + len(pad(machine)) + 12), u32(0), u32(len(machine)), pad(machine),
        u32(0), u32(0), u32(0), u32(0), u32(0),
    ))


class DTraceFeedback:
    def __init__(self, ssh):
        probe = "fbt::nfsrvd_*:entry, fbt::nfsvno_*:entry, fbt::nfsd_fhtovp:entry { printf(\"%s\\n\", probefunc); }"
        command = ["ssh", *ssh, f"dtrace -q -n '{probe}'"]
        self.proc = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                     text=False, bufsize=0)
        flags = fcntl.fcntl(self.proc.stdout.fileno(), fcntl.F_GETFL)
        fcntl.fcntl(self.proc.stdout.fileno(), fcntl.F_SETFL, flags | os.O_NONBLOCK)
        self.pending = b""
        time.sleep(1)
        self.drain()

    def drain(self):
        features = set()
        while True:
            try:
                chunk = os.read(self.proc.stdout.fileno(), 65536)
            except BlockingIOError:
                break
            if not chunk:
                break
            self.pending += chunk
        lines = self.pending.split(b"\n")
        self.pending = lines.pop()
        for line in lines:
            fields = line.strip().split()
            if fields:
                feature = fields[-1].decode("ascii", "replace")
                if feature.startswith(("nfsrvd_", "nfsvno_", "nfsd_fhtovp")):
                    features.add(feature)
        return features

    def stop(self):
        self.proc.terminate()
        try:
            self.proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            self.proc.kill()
            self.proc.wait()


def rpc_call(host, port, request, timeout=2.0):
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(timeout)
    for local_port in range(800, 1024):
        try:
            sock.bind(("0.0.0.0", local_port))
            break
        except OSError:
            continue
    else:
        sock.close()
        sock = socket.create_connection((host, port), timeout=timeout)
        sock.settimeout(timeout)
    sock.connect((host, port))
    sock.sendall(u32(0x80000000 | len(request)) + request)
    marker = recv_exact(sock, 4)
    length = struct.unpack(">I", marker)[0] & 0x7FFFFFFF
    response = recv_exact(sock, length)
    sock.close()
    return response


def recv_exact(sock, length):
    data = bytearray()
    while len(data) < length:
        part = sock.recv(length - len(data))
        if not part:
            raise EOFError("RPC connection closed before complete reply")
        data.extend(part)
    return bytes(data)


def mount_filehandle(host, port):
    path = b"/export"
    request = auth_header(random.getrandbits(32), 100005, 3, 1) + u32(len(path)) + pad(path)
    reply = rpc_call(host, port, request)
    if len(reply) < 28 or get32(reply, 4) != 1 or get32(reply, 8) != 0:
        raise RuntimeError(f"MOUNT failed: {reply.hex()}")
    pos = 12
    verifier_len = get32(reply, pos + 4)
    pos += 8 + ((verifier_len + 3) & ~3)
    if get32(reply, pos) != 0 or get32(reply, pos + 4) != 0:
        raise RuntimeError(f"MOUNT returned NFS error: {reply.hex()}")
    fh_len = get32(reply, pos + 8)
    pos += 12
    if not 1 <= fh_len <= 64 or pos + fh_len > len(reply):
        raise RuntimeError(f"invalid MOUNT filehandle length {fh_len}")
    return reply[pos:pos + fh_len]


def make_seed(fh):
    return auth_header(0x16400001, 100003, 3, 1) + u32(len(fh)) + pad(fh)


def mutate(base, rng):
    data = bytearray(base)
    for _ in range(1 + rng.randrange(5)):
        if rng.randrange(4) == 0:
            struct.pack_into(">I", data, 20, rng.randrange(22))
            continue
        at = rng.randrange(RPC_HEADER, len(data))
        data[at] = rng.choice((data[at] ^ (1 << rng.randrange(8)), rng.randrange(256), 0, 1))
    struct.pack_into(">I", data, 0, rng.getrandbits(32))
    return bytes(data[:MAX_INPUT])


def trace_one(feedback, send):
    before = feedback.drain()
    response = send()
    time.sleep(0.02)
    observed = feedback.drain()
    return response, observed - before


def save_sample(directory, number, sample):
    os.makedirs(directory, exist_ok=True)
    with open(os.path.join(directory, f"{number:06d}"), "wb") as out:
        out.write(sample)


def run(args):
    rng = random.Random(args.seed)
    fh = mount_filehandle(args.host, args.mount_port)
    seed = make_seed(fh)
    feedback = DTraceFeedback(args.ssh)
    corpus_dir = args.corpus
    os.makedirs(corpus_dir, exist_ok=True)
    try:
        if args.mode == "campaign":
            corpus = [seed]
            known = set()
            executions = responses = accepted = 0
            save_sample(corpus_dir, 0, seed)
            started = time.monotonic()
            deadline = started + args.duration
            while time.monotonic() < deadline:
                sample = mutate(rng.choice(corpus), rng)
                try:
                    response, features = trace_one(feedback, lambda: rpc_call(args.host, args.nfs_port, sample))
                    responses += bool(response)
                except (OSError, EOFError):
                    features = set()
                executions += 1
                fresh = features - known
                if fresh and len(corpus) < args.max_corpus:
                    known.update(fresh)
                    corpus.append(sample)
                    save_sample(corpus_dir, len(corpus) - 1, sample)
                    accepted += 1
                if executions % args.report_every == 0:
                    print(f"NFS_FUZZ seconds={int(time.monotonic()-started)} executions={executions} responses={responses} features={len(known)} corpus={len(corpus)} added={accepted}", flush=True)
            print(f"NFS_FUZZ_DONE seconds={int(time.monotonic()-started)} executions={executions} responses={responses} features={len(known)} corpus={len(corpus)} added={accepted}")
            return 0 if executions and known else 1
        if args.mode == "replay":
            files = sorted(name for name in os.listdir(corpus_dir) if not name.startswith("."))
            answered = 0
            for name in files:
                with open(os.path.join(corpus_dir, name), "rb") as source:
                    sample = source.read(MAX_INPUT + 1)
                if len(sample) <= MAX_INPUT:
                    try:
                        response, _ = trace_one(feedback, lambda: rpc_call(args.host, args.nfs_port, sample))
                        answered += bool(response)
                    except (OSError, EOFError):
                        pass
            print(f"NFS_REPLAY files={len(files)} responses={answered}")
            return 0 if files and len(files) == answered else 1
        if args.mode == "smoke":
            answered = 0
            for _ in range(args.runs):
                try:
                    response, _ = trace_one(feedback, lambda: rpc_call(args.host, args.nfs_port, seed))
                    answered += bool(response)
                except (OSError, EOFError):
                    pass
            print(f"NFS_SMOKE runs={args.runs} responses={answered}")
            return 0 if answered == args.runs else 1
    finally:
        feedback.stop()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--mode", choices=("campaign", "replay", "smoke"), default="campaign")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--nfs-port", type=int, default=2049)
    parser.add_argument("--mount-port", type=int, default=20048)
    parser.add_argument("--duration", type=int, default=1800)
    parser.add_argument("--runs", type=int, default=100)
    parser.add_argument("--seed", type=int, default=164)
    parser.add_argument("--max-corpus", type=int, default=512)
    parser.add_argument("--report-every", type=int, default=100)
    parser.add_argument("--corpus", default="results/corpus")
    parser.add_argument("--ssh", nargs="+", default=[
        "-o", "StrictHostKeyChecking=no", "-o", "UserKnownHostsFile=/dev/null",
        "-i", os.environ.get("FREEBSD_NFS_SSH_KEY", "/tmp/164_guest_key"),
        "-p", os.environ.get("FREEBSD_NFS_SSH_PORT", "2222"), "nfsfuzz@127.0.0.1",
    ])
    args = parser.parse_args()
    raise SystemExit(run(args))


if __name__ == "__main__":
    main()
