# Docker build attempts — 2026-12-09

1. Initial build with the existing default command failed before target image creation: Docker Hub rejected the connection while resolving the pinned `ubuntu:24.04` manifest.
2. Pulling the exact pinned manifest through `dockerproxy.net` succeeded. HTTPS APT access through JAIST failed because the pinned Ubuntu base did not yet include CA certificates.
3. Using the canonical Ubuntu HTTP repositories with Docker host networking was extremely slow; the build was interrupted during package 111.
4. The Dockerfile and build script were made mirror-configurable while keeping the canonical archive as their defaults. The final build used `UBUNTU_MIRROR=http://ftp.jaist.ac.jp/pub/Linux/ubuntu` and `DOCKER_BUILD_NETWORK=host`. APT signature verification remained enabled; package inventory is archived in `build-logs/container-packages.tsv`. Build and Postfix source signature checks passed.

The fuzzer short check was run only after this final build succeeded. The temporary Docker registry-mirror setting was restored to the original `/etc/docker/daemon.json` after the run.
