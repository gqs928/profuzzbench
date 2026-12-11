#!/usr/bin/env python3
"""Fetch the exact gRPC-Java runtime artifacts used by the direct TCP harness."""
from __future__ import annotations

import hashlib
from pathlib import Path
from urllib.request import urlopen

ARTIFACTS = [
    ("com.code-intelligence", "jazzer", "0.30.0"),
    ("com.code-intelligence", "jazzer-api", "0.30.0"),
    ("io.grpc", "grpc-api", "1.85.1"),
    ("io.grpc", "grpc-context", "1.85.1"),
    ("io.grpc", "grpc-core", "1.85.1"),
    ("io.grpc", "grpc-util", "1.85.1"),
    ("io.grpc", "grpc-stub", "1.85.1"),
    ("io.grpc", "grpc-netty-shaded", "1.85.1"),
    ("com.google.guava", "guava", "33.6.0-android"),
    ("com.google.guava", "failureaccess", "1.0.3"),
    ("com.google.guava", "listenablefuture", "9999.0-empty-to-avoid-conflict-with-guava"),
    ("com.google.errorprone", "error_prone_annotations", "2.50.0"),
    ("com.google.code.findbugs", "jsr305", "3.0.2"),
    ("com.google.code.gson", "gson", "2.14.0"),
    ("com.google.android", "annotations", "4.1.1.4"),
    ("com.google.j2objc", "j2objc-annotations", "3.1"),
    ("org.jspecify", "jspecify", "1.0.1"),
    ("org.codehaus.mojo", "animal-sniffer-annotations", "1.27"),
    ("io.perfmark", "perfmark-api", "0.27.0"),
]


def main() -> None:
    root = Path(__file__).resolve().parent
    lib = root / "lib"
    lib.mkdir(parents=True, exist_ok=True)
    lines = []
    for group, artifact, version in ARTIFACTS:
        filename = f"{artifact}-{version}.jar"
        path = lib / filename
        url = ("https://repo.maven.apache.org/maven2/" + group.replace(".", "/")
               + f"/{artifact}/{version}/{filename}")
        if not path.exists():
            with urlopen(url, timeout=60) as response, path.open("wb") as out:
                while block := response.read(1024 * 1024):
                    out.write(block)
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        lines.append(f"{digest}  {filename}  {group}:{artifact}:{version}")
    (lib / "SHA256SUMS.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"resolved_artifacts={len(ARTIFACTS)} directory={lib}")


if __name__ == "__main__":
    main()
