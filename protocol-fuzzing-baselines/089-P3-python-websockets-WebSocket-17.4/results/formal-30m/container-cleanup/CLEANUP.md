# Docker cleanup record

Cleanup completed at 2026-11-16 12:00 UTC, after the initial independent package passed ZIP CRC validation and SHA-256 calculation (`89-python-websockets-WebSocket-17.4.zip`, pre-cleanup SHA-256 `5422561c91138068c3772ab17bc73241b2597e6feb2bb8c8ef05981296a47795`).

- Formal container ID: `1a25a4667db68fa4296b23167f7d18ae6d9c92591e0037a59526f43a89a1794f`. Final inspect recorded `exited`, exit code 0, `OOMKilled=false`. It was removed by exact ID with `docker rm`.
- Dedicated image ID: `sha256:853dca7e1f8f07c730b3222eecfe541f6138c876759a97620b2afb912587c47a`, size 159,837,625 bytes. It was removed by exact ID with `docker image rm` after the container was removed.
- The Docker command output confirmed both removals. No global image/container prune was used. The final package is rebuilt after this record and its CRC/SHA-256 are verified again.
