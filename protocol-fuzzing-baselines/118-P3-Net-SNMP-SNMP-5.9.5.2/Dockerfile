FROM ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /opt/net-snmp-benchmark

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       autoconf automake build-essential ca-certificates clang-18 libclang-rt-18-dev \
       libelf-dev libnl-3-dev libnl-route-3-dev libpci-dev libssl-dev libtirpc-dev \
       libtool libwrap0-dev llvm-18 make perl pkg-config python3 \
    && rm -rf /var/lib/apt/lists/*

COPY upstream/net-snmp-5.9.5.2.tar.gz /tmp/net-snmp-5.9.5.2.tar.gz
COPY fuzzer/ /opt/net-snmp-benchmark/fuzzer/
COPY seeds/corpus/ /opt/net-snmp-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/net-snmp-benchmark/run-campaign.sh

RUN mkdir -p /opt/net-snmp-benchmark/source /opt/net-snmp-benchmark/results \
    && tar -xzf /tmp/net-snmp-5.9.5.2.tar.gz -C /opt/net-snmp-benchmark/source --strip-components=1 \
    && cd /opt/net-snmp-benchmark/source \
    && CC=clang-18 \
       CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined' \
       LDFLAGS='-fsanitize=address,undefined' \
       ./configure --prefix=/opt/net-snmp --enable-static --disable-shared \
          --disable-applications --disable-manuals --disable-mibs --disable-embedded-perl \
          --with-defaults --with-openssl=/usr --without-rpm --without-pcre \
    && make -j2 \
    && make install \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
       $(/opt/net-snmp/bin/net-snmp-config --cflags) \
       /opt/net-snmp-benchmark/fuzzer/snmp_parse_fuzzer.c \
       -o /opt/net-snmp-benchmark/snmp-parse-fuzzer \
       $(/opt/net-snmp/bin/net-snmp-config --libs) \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
       $(/opt/net-snmp/bin/net-snmp-config --cflags) \
       /opt/net-snmp-benchmark/fuzzer/snmp_parse_fuzzer.c \
       /opt/net-snmp-benchmark/fuzzer/replay_corpus.c \
       -o /opt/net-snmp-benchmark/replay-corpus \
       $(/opt/net-snmp/bin/net-snmp-config --libs) \
    && clang-18 --version > /opt/net-snmp-benchmark/clang-version.txt \
    && /opt/net-snmp/bin/net-snmp-config --version > /opt/net-snmp-benchmark/net-snmp-version.txt \
    && dpkg-query -W > /opt/net-snmp-benchmark/toolchain-lock.txt \
    && rm -f /tmp/net-snmp-5.9.5.2.tar.gz

ENTRYPOINT ["/opt/net-snmp-benchmark/snmp-parse-fuzzer"]
