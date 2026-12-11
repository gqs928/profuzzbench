FROM dockerproxy.net/library/ubuntu@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive
ENV CC=clang-18
ENV CFLAGS=-O1\ -g\ -fno-omit-frame-pointer
WORKDIR /opt/tac-plus-benchmark

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       bison build-essential ca-certificates clang-18 flex libclang-rt-18-dev libcrypt-dev libwrap0-dev \
    && rm -rf /var/lib/apt/lists/*

COPY source/ /opt/tac-plus-benchmark/source/
COPY fuzz/ /opt/tac-plus-benchmark/fuzz/
COPY seeds/corpus/ /opt/tac-plus-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/tac-plus-benchmark/run-campaign.sh

RUN cd /opt/tac-plus-benchmark/source \
    && CC=clang-18 CFLAGS='-O1 -g -fno-omit-frame-pointer' ./configure --prefix=/opt/tac-plus-benchmark/install \
    && make -j2 \
    && (./tac_plus -v > /opt/tac-plus-benchmark/tac-plus-version.txt 2>&1 || true)

RUN cd /opt/tac-plus-benchmark \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
       -ffunction-sections -fdata-sections -Isource -Ifuzz \
       fuzz/tac_plus_packet_harness.c fuzz/tac_plus_libfuzzer.c \
       source/packet.c source/encrypt.c source/md5.c \
       -Wl,--gc-sections -o /opt/tac-plus-benchmark/tac_plus_fuzz \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
       -ffunction-sections -fdata-sections -Isource -Ifuzz \
       fuzz/tac_plus_packet_harness.c fuzz/tac_plus_replay.c \
       source/packet.c source/encrypt.c source/md5.c \
       -Wl,--gc-sections -o /opt/tac-plus-benchmark/tac_plus_replay \
    && clang-18 --version > /opt/tac-plus-benchmark/clang-version.txt \
    && dpkg-query -W > /opt/tac-plus-benchmark/toolchain-lock.txt

ENTRYPOINT ["/opt/tac-plus-benchmark/run-campaign.sh"]
