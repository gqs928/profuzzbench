#!/usr/bin/env python3

# A fuzz input consists of a SSH-string header followed by the SSH stream.
# This program prepends a basic prefix.

import struct
import sys

stream = sys.stdin.buffer.read()

header = b''
# uint32 wrapfd random seed
header += struct.pack(">I", 0xafaf1234)

# prepend length
header = struct.pack(">I", len(header)) + header
sys.stdout.buffer.write(header)
sys.stdout.buffer.write(stream)
