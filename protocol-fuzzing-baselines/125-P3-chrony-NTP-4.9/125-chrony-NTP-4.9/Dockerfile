FROM ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /tmp/chrony-src

RUN sed -i 's|archive.ubuntu.com/ubuntu|us.archive.ubuntu.com/ubuntu|g' /etc/apt/sources.list.d/ubuntu.sources \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 update \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 \
       install -y --no-install-recommends \
       build-essential ca-certificates clang-18 gnupg libclang-rt-18-dev \
       llvm-18 make python3 \
    && rm -rf /var/lib/apt/lists/*

COPY source/chrony-4.9.tar.gz /tmp/chrony-4.9.tar.gz
COPY source/chrony-4.9.tar.gz.asc /tmp/chrony-4.9.tar.gz.asc
COPY source/chrony-release-signing-key.asc /tmp/chrony-release-signing-key.asc
COPY make-seeds.py /opt/benchmark/make-seeds.py
COPY build-fuzzer.sh /opt/benchmark/build-fuzzer.sh
COPY fuzzer-target.mk /opt/benchmark/fuzzer-target.mk
COPY seeds/corpus/ /opt/benchmark/seeds/corpus/
COPY seeds/SEED-MANIFEST.json /opt/benchmark/seeds/SEED-MANIFEST.json
COPY fuzz_ntp_packet.c /opt/benchmark/fuzz_ntp_packet.c
COPY run-container.sh /opt/benchmark/run-container.sh

RUN mkdir -p /tmp/chrony-gpg /tmp/chrony-reseed /opt/benchmark/build \
    && chmod 700 /tmp/chrony-gpg \
    && gpg --no-autostart --homedir /tmp/chrony-gpg --import /tmp/chrony-release-signing-key.asc \
    && gpg --no-autostart --homedir /tmp/chrony-gpg --verify /tmp/chrony-4.9.tar.gz.asc /tmp/chrony-4.9.tar.gz \
    && echo '4924c6f530105bcd5b9e9e33c48a2ae1bfd889222c8480bc41601110efc864d0  /tmp/chrony-4.9.tar.gz' | sha256sum -c - \
    && tar -xzf /tmp/chrony-4.9.tar.gz -C /tmp/chrony-src --strip-components=1 \
    && python3 /opt/benchmark/make-seeds.py /tmp/chrony-reseed/corpus /tmp/chrony-reseed/SEED-MANIFEST.json \
    && diff -r /opt/benchmark/seeds/corpus /tmp/chrony-reseed/corpus \
    && cmp /opt/benchmark/seeds/SEED-MANIFEST.json /tmp/chrony-reseed/SEED-MANIFEST.json \
    && CC=clang-18 CFLAGS='-O1 -g -fno-omit-frame-pointer -fprofile-instr-generate -fcoverage-mapping -fsanitize=fuzzer-no-link,address,undefined -ffunction-sections -fdata-sections' \
       ./configure --disable-readline --disable-nts --disable-cmdmon \
         --disable-refclock --disable-phc --disable-pps --disable-rtc \
         --disable-timestamping --without-libcap --without-seccomp \
         --without-nettle --without-gnutls --without-nss --without-tomcrypt \
    && bash /opt/benchmark/build-fuzzer.sh \
    && clang-18 --version > /opt/benchmark/clang-version.txt \
    && llvm-profdata-18 --version > /opt/benchmark/llvm-profdata-version.txt \
    && dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/benchmark/toolchain-lock.txt \
    && sha256sum /tmp/chrony-4.9.tar.gz > /opt/benchmark/source-archive-SHA256SUMS.txt \
    && cp config.log /opt/benchmark/config.log \
    && chmod +x /opt/benchmark/run-container.sh \
    && chown -R 1000:1000 /opt/benchmark

ENV CHRONY_SOURCE=/tmp/chrony-src
USER 1000:1000
WORKDIR /tmp/chrony-src
ENTRYPOINT ["/bin/bash", "/opt/benchmark/run-container.sh"]
