FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    afl++ autoconf automake build-essential ca-certificates clang-17 \
    libcap-dev libclang-rt-17-dev libcurl4-openssl-dev libfcgi-dev \
    libgmp-dev libkrb5-dev libldap2-dev libnm-dev libpam0g-dev libpcap-dev \
    libsqlite3-dev libssl-dev libsystemd-dev libtss2-dev libunbound-dev \
    libtool llvm-17-tools pkg-config python3 \
    && rm -rf /var/lib/apt/lists/*

COPY source/strongswan-6.1.0.tar.bz2 /tmp/strongswan-6.1.0.tar.bz2
COPY source/upstream-fuzzer/fuzz_ike.c /tmp/fuzz_ike.c
RUN mkdir -p /opt/src && tar -xjf /tmp/strongswan-6.1.0.tar.bz2 -C /opt/src \
    && rm /tmp/strongswan-6.1.0.tar.bz2 \
    && mkdir -p /opt/src/strongswan-6.1.0/fuzz \
    && cp /tmp/fuzz_ike.c /opt/src/strongswan-6.1.0/fuzz/fuzz_ike.c \
    && rm /tmp/fuzz_ike.c

WORKDIR /opt/src/strongswan-6.1.0
RUN CC=clang-17 CXX=clang++-17 \
    CFLAGS='-O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' \
    LDFLAGS='-fsanitize=address' \
    ./configure --disable-defaults --enable-fuzzing \
      --with-libfuzzer=-fsanitize=fuzzer --enable-asan --enable-static --disable-shared \
    && make -j2 -C src/libstrongswan \
    && make -j2 -C src/libradius \
    && make -j2 -C src/libcharon \
    && make -j2 -C fuzz fuzz_ike \
    && install -D -m 0755 fuzz/fuzz_ike /opt/benchmark/fuzz_ike

COPY runner/ /opt/benchmark/runner/
COPY seeds/ /opt/benchmark/seeds/
ENV ASAN_SYMBOLIZER_PATH=/usr/bin/llvm-symbolizer-17
WORKDIR /opt/benchmark
CMD ["sh", "/opt/benchmark/runner/run-libfuzzer.sh", "preflight"]
