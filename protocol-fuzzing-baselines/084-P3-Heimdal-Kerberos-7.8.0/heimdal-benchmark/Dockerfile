FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf automake bison build-essential ca-certificates clang-17 flex \
    libclang-rt-17-dev libedit-dev libsqlite3-dev libssl-dev libtool llvm-17 pkg-config \
    && rm -rf /var/lib/apt/lists/*

RUN apt-get update && apt-get install -y --no-install-recommends python3 \
    && rm -rf /var/lib/apt/lists/*

COPY source/heimdal-7.8.0.tar.gz /tmp/heimdal-7.8.0.tar.gz
COPY source/heimdal-7.8.0.tar.gz.sha256 /tmp/heimdal-7.8.0.tar.gz.sha256
COPY harness/ /opt/benchmark/harness/
COPY seeds/ /opt/benchmark/seeds/
RUN cd /tmp \
    && sha256sum -c heimdal-7.8.0.tar.gz.sha256 \
    && mkdir -p /opt/src \
    && tar -xzf /tmp/heimdal-7.8.0.tar.gz -C /opt/src \
    && rm /tmp/heimdal-7.8.0.tar.gz /tmp/heimdal-7.8.0.tar.gz.sha256

WORKDIR /opt/src/heimdal-7.8.0
ENV LD_LIBRARY_PATH=/opt/heimdal/lib \
    ASAN_SYMBOLIZER_PATH=/usr/bin/llvm-symbolizer-17
# Build only the decoder library and its direct dependencies; libkrb5 is not in the harness path.
RUN ac_cv_funclib_crypt=-lcrypt \
    CC=clang-17 CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address' \
    CXX=clang++-17 CXXFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address' \
    LDFLAGS='-fsanitize=address' \
    ./configure --prefix=/opt/heimdal --without-openldap --disable-sqlite-cache --disable-heimdal-documentation \
    && ASAN_OPTIONS=detect_leaks=0 make -C include -j2 \
    && make -C include install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/roken -j2 \
    && make -C lib/roken install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/vers -j2 \
    && make -C lib/vers install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/com_err -j2 \
    && make -C lib/com_err install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/asn1 -j2 \
    && make -C lib/asn1 install \
    && install -d /opt/benchmark \
    && clang-17 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address \
       -I/opt/heimdal/include /opt/benchmark/harness/fuzz_kdc_requests.c \
       -L/opt/heimdal/lib -Wl,-rpath,/opt/heimdal/lib -lasn1 \
       -o /opt/benchmark/fuzz_kdc_requests \
    && test -x "$ASAN_SYMBOLIZER_PATH" \
    && ! ldd /opt/benchmark/fuzz_kdc_requests | grep -q 'not found'

COPY runner/ /opt/benchmark/runner/
WORKDIR /opt/benchmark
CMD ["sh", "/opt/benchmark/runner/run-libfuzzer.sh", "preflight"]
