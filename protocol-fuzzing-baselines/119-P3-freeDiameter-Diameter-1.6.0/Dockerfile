FROM ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /opt/freediameter-benchmark

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       bison ca-certificates clang-18 cmake flex libclang-rt-18-dev \
       libgcrypt20-dev libgnutls28-dev libidn2-dev llvm-18 make pkg-config \
    && rm -rf /var/lib/apt/lists/*

COPY upstream/freeDiameter-1.6.0.tar.gz /tmp/freeDiameter-1.6.0.tar.gz
COPY fuzzer/ /opt/freediameter-benchmark/fuzzer/
COPY seeds/corpus/ /opt/freediameter-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/freediameter-benchmark/run-campaign.sh

RUN mkdir -p /opt/freediameter-benchmark/source \
    && tar -xzf /tmp/freeDiameter-1.6.0.tar.gz -C /opt/freediameter-benchmark/source --strip-components=1 \
    && CC=clang-18 CXX=clang++-18 cmake -S /opt/freediameter-benchmark/source -B /opt/freediameter-benchmark/build \
       -DCMAKE_BUILD_TYPE=RelWithDebInfo \
       -DCMAKE_C_COMPILER=clang-18 \
       -DCMAKE_CXX_COMPILER=clang++-18 \
       -DCMAKE_C_FLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined' \
       -DCMAKE_SHARED_LINKER_FLAGS='-fsanitize=address,undefined' \
       -DBUILD_TESTING=OFF -DDISABLE_SCTP=ON -DDIAMID_IDNA_IGNORE=ON \
    && cmake --build /opt/freediameter-benchmark/build --target libfdproto -j2 \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
       -I/opt/freediameter-benchmark/source/include \
       -I/opt/freediameter-benchmark/build/include \
       /opt/freediameter-benchmark/fuzzer/diameter_parse_fuzzer.c \
       -L/opt/freediameter-benchmark/build/libfdproto \
       -Wl,-rpath,/opt/freediameter-benchmark/build/libfdproto -lfdproto \
       -lpthread -o /opt/freediameter-benchmark/diameter-parse-fuzzer \
    && clang-18 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
       -I/opt/freediameter-benchmark/source/include \
       -I/opt/freediameter-benchmark/build/include \
       /opt/freediameter-benchmark/fuzzer/diameter_parse_fuzzer.c \
       /opt/freediameter-benchmark/fuzzer/replay_corpus.c \
       -L/opt/freediameter-benchmark/build/libfdproto \
       -Wl,-rpath,/opt/freediameter-benchmark/build/libfdproto -lfdproto \
       -lpthread -o /opt/freediameter-benchmark/replay-corpus \
    && clang-18 --version > /opt/freediameter-benchmark/clang-version.txt \
    && cmake --version > /opt/freediameter-benchmark/cmake-version.txt \
    && dpkg-query -W > /opt/freediameter-benchmark/toolchain-lock.txt \
    && printf 'freeDiameter 1.6.0\ncommit=5403feb543ed5e720165a4b3a3b4a365cdee28fb\n' \
       > /opt/freediameter-benchmark/upstream-version.txt \
    && rm -f /tmp/freeDiameter-1.6.0.tar.gz

ENTRYPOINT ["/opt/freediameter-benchmark/diameter-parse-fuzzer"]
