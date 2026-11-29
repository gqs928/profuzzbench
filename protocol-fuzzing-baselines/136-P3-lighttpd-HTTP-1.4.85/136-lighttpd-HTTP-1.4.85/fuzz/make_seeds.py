#!/usr/bin/env python3
from pathlib import Path

root = Path(__file__).resolve().parents[1] / "seeds"
root.mkdir(parents=True, exist_ok=True)
cases = {
    "get-http11": b"\x00GET / HTTP/1.1\r\nHost: example.test\r\nConnection: close\r\n\r\n",
    "post-content-length": b"\x01POST /submit HTTP/1.1\r\nHost: example.test\r\nContent-Length: 4\r\n\r\ndata",
    "absolute-uri": b"\x02GET http://example.test/a%2fb?q=x HTTP/1.1\r\nHost: example.test\r\n\r\n",
    "duplicate-header": b"\x04GET / HTTP/1.0\r\nX-Test: a\r\nX-Test: b\r\n\r\n",
    "malformed-line": b"\x08GET / HTTP/1.1\nHost: example.test\n\n",
}
for name, data in cases.items():
    (root / name).write_bytes(data)
