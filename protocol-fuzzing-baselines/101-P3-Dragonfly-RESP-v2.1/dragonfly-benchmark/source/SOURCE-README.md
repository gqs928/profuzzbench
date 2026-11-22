# Pinned Dragonfly source archives

`dragonfly-v2.1.tar.gz` is the official Dragonfly `v2.1` Git tag archive. The pinned main-repository commit is `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`.

The recursive Helio submodule is stored separately as `helio-16aae6974599ba91f6df9bbe0146d9f17678f942.tar.gz`. Its exact revision is `16aae6974599ba91f6df9bbe0146d9f17678f942`. Git archives do not inline submodule contents; the benchmark Dockerfile therefore clones the upstream tag recursively and records the submodule lock in `BUILD-LOCK.txt`.

Verify these packaged archives with `sha256sum -c SHA256SUMS` from this directory. The Dockerfile is the reproducible build recipe and verifies the release tag, commit-derived runtime banner, AFL adapter symbols, and build lock.
