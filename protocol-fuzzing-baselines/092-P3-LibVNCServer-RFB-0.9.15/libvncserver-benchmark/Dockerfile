FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /work

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates clang libclang-rt-18-dev cmake make pkg-config python3 libjpeg-dev libpng-dev libpixman-1-dev \
    zlib1g-dev liblzo2-dev libssl-dev libgcrypt20-dev libgnutls28-dev \
    && rm -rf /var/lib/apt/lists/*

RUN apt-get update && apt-get install -y --no-install-recommends patch \
    && rm -rf /var/lib/apt/lists/*

COPY source/ /work/source/
COPY seeds/ /work/seeds/
COPY tests/ /work/tests/
COPY run.sh /work/run.sh

RUN set -eux; \
    cd /work/source; sha256sum -c SOURCE-SHA256SUMS; \
    mkdir -p /src/libvncserver; \
    tar -xzf LibVNCServer-0.9.15.tar.gz --strip-components=1 -C /src/libvncserver; \
    patch --dry-run -d /src/libvncserver -p1 < /work/source/libvncserver-fuzzer-quiet.patch; \
    patch -d /src/libvncserver -p1 < /work/source/libvncserver-fuzzer-quiet.patch; \
    mkdir -p /src/build; \
    cd /src/build; \
    export CC=clang; \
    export CFLAGS='-O1 -g -fsanitize=address,fuzzer-no-link -DFUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION=1'; \
    export LIB_FUZZING_ENGINE='-fsanitize=fuzzer,address'; \
    cmake /src/libvncserver \
      -DCMAKE_BUILD_TYPE=RelWithDebInfo \
      -DWITH_TESTS=ON -DWITH_EXAMPLES=OFF -DWITH_SDL=OFF -DWITH_GTK=OFF \
      -DWITH_LIBSSHTUNNEL=OFF -DWITH_QT=OFF -DWITH_FFMPEG=OFF \
      -DWITH_SYSTEMD=OFF -DWITH_SASL=OFF -DWITH_WEBSOCKETS=OFF; \
    cmake --build . --target fuzz_server -j2; \
    install -D -m 0755 /src/build/fuzz_server /opt/libvncserver/fuzz_server; \
    mkdir -p /work/build-evidence /work/results; \
    printf 'target=LibVNCServer 0.9.15 official test/fuzz_server.c\n' > /work/build-evidence/build-lock.txt; \
    printf 'upstream_tag=LibVNCServer-0.9.15\n' >> /work/build-evidence/build-lock.txt; \
    printf 'engine=LLVM libFuzzer + AddressSanitizer\n' >> /work/build-evidence/build-lock.txt; \
    printf 'base_image=ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852\n' >> /work/build-evidence/build-lock.txt; \
    printf 'source_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /work/source/LibVNCServer-0.9.15.tar.gz | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    printf 'target_binary_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /opt/libvncserver/fuzz_server | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    printf 'run_script_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /work/run.sh | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    printf 'seed_builder_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /work/tests/make_seeds.py | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    printf 'seed_smoke_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /work/tests/seed-smoke.py | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    printf 'harness_logging_patch_sha256=' >> /work/build-evidence/build-lock.txt; sha256sum /work/source/libvncserver-fuzzer-quiet.patch | cut -d' ' -f1 >> /work/build-evidence/build-lock.txt; \
    (cd /work/seeds && sha256sum -c SHA256SUMS); \
    chmod +x /work/run.sh /work/tests/make_seeds.py

ENTRYPOINT ["/bin/bash"]
