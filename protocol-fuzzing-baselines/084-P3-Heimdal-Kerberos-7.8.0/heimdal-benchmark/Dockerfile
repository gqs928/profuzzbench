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
COPY harness/kdc.conf /opt/benchmark/kdc.conf
COPY seeds/ /opt/benchmark/seeds/
RUN cd /tmp \
    && sha256sum -c heimdal-7.8.0.tar.gz.sha256 \
    && mkdir -p /opt/src \
    && tar -xzf /tmp/heimdal-7.8.0.tar.gz -C /opt/src \
    && rm /tmp/heimdal-7.8.0.tar.gz /tmp/heimdal-7.8.0.tar.gz.sha256

WORKDIR /opt/src/heimdal-7.8.0
ENV LD_LIBRARY_PATH=/opt/heimdal/lib \
    ASAN_SYMBOLIZER_PATH=/usr/bin/llvm-symbolizer-17
# Build the production KDC request dispatcher and its library dependencies.
RUN ac_cv_funclib_crypt=-lcrypt \
    CC=clang-17 CFLAGS='-O1 -g -fno-omit-frame-pointer -DPOSIX_GETPWNAM_R -fsanitize=fuzzer-no-link,address' \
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
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/base -j2 \
    && make -C lib/base install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/hcrypto -j2 \
    && make -C lib/hcrypto install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/libedit -j2 \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/sl -j2 \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/wind -j2 \
    && make -C lib/wind install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/ipc -j2 \
    && make -C lib/ipc install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/hx509 -j2 \
    && make -C lib/hx509 install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/krb5 -j2 \
    && make -C lib/krb5 install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/ntlm -j2 \
    && make -C lib/ntlm install \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/sqlite -j2 \
    && make -C lib/sqlite install \
    && make -C lib/kadm5 install-build-headers \
    && ASAN_OPTIONS=detect_leaks=0 make -C lib/hdb -j2 \
    && make -C lib/hdb install \
    && ASAN_OPTIONS=detect_leaks=0 make -C kdc -j2 \
    && make -C kdc install \
    && install -d /opt/benchmark \
    && clang-17 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address \
       -I/opt/heimdal/include -I/opt/src/heimdal-7.8.0 \
       -I/opt/src/heimdal-7.8.0/include \
       -I/opt/src/heimdal-7.8.0/kdc \
       -I/opt/src/heimdal-7.8.0/lib/krb5 -I/opt/src/heimdal-7.8.0/lib/hdb \
       -I/opt/src/heimdal-7.8.0/lib/roken -I/opt/src/heimdal-7.8.0/lib/asn1 \
       /opt/benchmark/harness/fuzz_kdc_requests.c \
       /opt/src/heimdal-7.8.0/kdc/config.c \
       /opt/src/heimdal-7.8.0/lib/vers/.libs/libvers.a \
       -L/opt/heimdal/lib -Wl,-rpath,/opt/heimdal/lib -lkdc -lhdb -lkrb5 -lasn1 -lroken \
       -o /opt/benchmark/fuzz_kdc_requests \
    && test -x "$ASAN_SYMBOLIZER_PATH" \
    && ! ldd /opt/benchmark/fuzz_kdc_requests | grep -q 'not found'

COPY runner/ /opt/benchmark/runner/
WORKDIR /opt/benchmark
CMD ["sh", "/opt/benchmark/runner/run-libfuzzer.sh", "preflight"]
