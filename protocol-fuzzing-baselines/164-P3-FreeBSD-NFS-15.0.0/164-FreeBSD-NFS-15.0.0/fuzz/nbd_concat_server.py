#!/usr/bin/env python3
"""Read-only NBD export for a logical image split across multiple files."""

import argparse
import errno
import os
import socket
import struct
import threading

NBD_MAGIC = 0x4E42444D41474943
NBD_OPTS_MAGIC = 0x49484156454F5054
NBD_REQUEST_MAGIC = 0x25609513
NBD_REPLY_MAGIC = 0x67446698
NBD_OPT_EXPORT_NAME = 1
NBD_OPT_INFO = 6
NBD_OPT_GO = 7
NBD_OPT_STRUCTURED_REPLY = 8
NBD_REP_MAGIC = 0x3E889045565A9
NBD_REP_ACK = 1
NBD_REP_INFO = 3
NBD_REP_ERR_UNSUP = 0x80000001
NBD_INFO_EXPORT = 0
NBD_INFO_BLOCK_SIZE = 3
NBD_CMD_READ = 0
NBD_CMD_WRITE = 1
NBD_CMD_DISC = 2
NBD_CMD_FLUSH = 3
NBD_FLAG_HAS_FLAGS = 1
NBD_FLAG_READ_ONLY = 2
NBD_FLAG_SEND_FLUSH = 4
NBD_FLAG_C_NO_ZEROES = 2


def recv_exact(sock, size):
    chunks = bytearray()
    while len(chunks) < size:
        chunk = sock.recv(size - len(chunks))
        if not chunk:
            raise EOFError
        chunks.extend(chunk)
    return bytes(chunks)


def send_option_reply(sock, option, reply_type, payload=b""):
    sock.sendall(struct.pack(">QIII", NBD_REP_MAGIC, option, reply_type, len(payload)) + payload)


class SplitImage:
    def __init__(self, paths):
        self.paths = paths
        self.files = [os.open(path, os.O_RDONLY) for path in paths]
        self.sizes = [os.fstat(fd).st_size for fd in self.files]
        self.ends = []
        total = 0
        for size in self.sizes:
            total += size
            self.ends.append(total)
        self.size = total

    def read(self, offset, length):
        if offset + length > self.size:
            raise OSError(errno.EINVAL, "read beyond export")
        data = bytearray()
        while length:
            index = next(i for i, end in enumerate(self.ends) if offset < end)
            start = 0 if index == 0 else self.ends[index - 1]
            amount = min(length, self.ends[index] - offset)
            data.extend(os.pread(self.files[index], amount, offset - start))
            offset += amount
            length -= amount
        return data


def serve_client(sock, image):
    try:
        sock.sendall(struct.pack(">QQH", NBD_MAGIC, NBD_OPTS_MAGIC, 3))
        client_flags = struct.unpack(">I", recv_exact(sock, 4))[0]
        while True:
            magic, option, length = struct.unpack(">QII", recv_exact(sock, 16))
            if magic != NBD_OPTS_MAGIC:
                return
            payload = recv_exact(sock, length)
            if option == NBD_OPT_STRUCTURED_REPLY:
                send_option_reply(sock, option, NBD_REP_ERR_UNSUP)
                continue
            if option in (NBD_OPT_INFO, NBD_OPT_GO):
                if len(payload) < 6:
                    send_option_reply(sock, option, NBD_REP_ERR_UNSUP)
                    continue
                name_length = struct.unpack_from(">I", payload)[0]
                pos = 4 + name_length
                if pos + 2 > len(payload):
                    send_option_reply(sock, option, NBD_REP_ERR_UNSUP)
                    continue
                count = struct.unpack_from(">H", payload, pos)[0]
                pos += 2
                requests = []
                for _ in range(count):
                    if pos + 2 > len(payload):
                        break
                    requests.append(struct.unpack_from(">H", payload, pos)[0])
                    pos += 2
                if option == NBD_OPT_GO or NBD_INFO_EXPORT in requests:
                    info = struct.pack(">HQH", NBD_INFO_EXPORT, image.size,
                                       NBD_FLAG_HAS_FLAGS | NBD_FLAG_READ_ONLY | NBD_FLAG_SEND_FLUSH)
                    send_option_reply(sock, option, NBD_REP_INFO, info)
                if NBD_INFO_BLOCK_SIZE in requests:
                    info = struct.pack(">HIII", NBD_INFO_BLOCK_SIZE, 1, 4096, 32 * 1024 * 1024)
                    send_option_reply(sock, option, NBD_REP_INFO, info)
                send_option_reply(sock, option, NBD_REP_ACK)
                if option == NBD_OPT_GO:
                    break
                continue
            if option == NBD_OPT_EXPORT_NAME:
                sock.sendall(struct.pack(">QH", image.size, NBD_FLAG_HAS_FLAGS | NBD_FLAG_READ_ONLY | NBD_FLAG_SEND_FLUSH))
                if not client_flags & NBD_FLAG_C_NO_ZEROES:
                    sock.sendall(bytes(124))
                break
            send_option_reply(sock, option, NBD_REP_ERR_UNSUP)

        while True:
            magic, flags, command, handle, offset, length = struct.unpack(">IHH8sQI", recv_exact(sock, 28))
            if magic != NBD_REQUEST_MAGIC:
                return
            if command == NBD_CMD_DISC:
                return
            error = 0
            payload = b""
            if command == NBD_CMD_READ:
                try:
                    payload = image.read(offset, length)
                except OSError as exc:
                    error = exc.errno or errno.EIO
            elif command == NBD_CMD_FLUSH:
                pass
            elif command == NBD_CMD_WRITE:
                recv_exact(sock, length)
                error = errno.EROFS
            else:
                error = errno.EINVAL
            sock.sendall(struct.pack(">II8s", NBD_REPLY_MAGIC, error, handle) + payload)
    except (EOFError, ConnectionError, OSError):
        pass
    finally:
        sock.close()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--listen", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=10809)
    parser.add_argument("parts", nargs="+")
    args = parser.parse_args()
    image = SplitImage(args.parts)
    listener = socket.socket()
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.bind((args.listen, args.port))
    listener.listen(16)
    print(f"NBD_READY address={args.listen}:{args.port} bytes={image.size}", flush=True)
    while True:
        client, _ = listener.accept()
        threading.Thread(target=serve_client, args=(client, image), daemon=True).start()


if __name__ == "__main__":
    main()
