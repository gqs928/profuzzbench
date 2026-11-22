FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ARG LIBCOAP_VERSION=4.3.5
ARG BUILD_JOBS=2
ENV LD_LIBRARY_PATH=/opt/libcoap/install/lib PKG_CONFIG_PATH=/opt/libcoap/install/lib/pkgconfig
RUN apt-get -o Acquire::Retries=5 update && apt-get -o Acquire::Retries=5 install -y --no-install-recommends autoconf automake build-essential ca-certificates clang libtool make pkg-config curl && rm -rf /var/lib/apt/lists/*
RUN apt-get -o Acquire::Retries=5 update && apt-get -o Acquire::Retries=5 install -y --no-install-recommends libclang-rt-18-dev && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/libcoap/source /opt/libcoap/install /opt/libcoap/profile /results && chown -R 1000:1000 /opt/libcoap /results
COPY Dockerfile README.md make-seeds.py replay.sh fuzz-pdu.c run.sh /opt/libcoap/profile/
COPY seeds/ /opt/libcoap/profile/seeds/
RUN chmod 0755 /opt/libcoap/profile/make-seeds.py /opt/libcoap/profile/replay.sh /opt/libcoap/profile/run.sh && test -s /opt/libcoap/profile/seeds/SHA256SUMS
WORKDIR /opt/libcoap
COPY source/ /opt/libcoap/source/
RUN cd source && sha256sum -c SHA256SUMS && \
    mkdir -p tree && tar -xzf libcoap-v${LIBCOAP_VERSION}.tar.gz -C tree --strip-components=1 && \
    cd tree && ./autogen.sh && \
    CC=clang CFLAGS='-O1 -g -fsanitize=fuzzer-no-link,address,undefined -fno-omit-frame-pointer' LDFLAGS='-fsanitize=address,undefined' ./configure --prefix=/opt/libcoap/install --disable-dtls --disable-tests --disable-examples --disable-documentation --disable-manpages || { cat config.log; exit 1; } && \
    make -j${BUILD_JOBS} && make install && \
    nm -D --undefined-only /opt/libcoap/install/lib/libcoap-3-notls.so.3.2.0 | grep -E '__sanitizer_cov_(8bit_counters|pcs|trace_pc_guard)' > /opt/libcoap/profile/COVERAGE-SYMBOLS.txt && \
    clang -O1 -g -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer -I/opt/libcoap/install/include \
      /opt/libcoap/profile/fuzz-pdu.c -L/opt/libcoap/install/lib -Wl,-rpath,/opt/libcoap/install/lib \
      -lcoap-3-notls -o /opt/libcoap/profile/fuzz-coap-pdu && \
    printf 'implementation=libcoap\nversion=%s\nsource=official upstream tag v%s\nfuzz_target=coap_pdu_parse(COAP_PROTO_UDP, bytes, length, pdu)\nfuzz_engine=LLVM libFuzzer with AddressSanitizer and UndefinedBehaviorSanitizer\nlibrary_flags=-fsanitize=fuzzer-no-link,address,undefined\nharness_flags=-fsanitize=fuzzer,address,undefined\nsource_scope=CoAP UDP/datagram PDU parser; transport state and DTLS are excluded\n' "${LIBCOAP_VERSION}" "${LIBCOAP_VERSION}" > /opt/libcoap/profile/BUILD-LOCK.txt && \
    sha256sum /opt/libcoap/profile/fuzz-coap-pdu /opt/libcoap/profile/fuzz-pdu.c /opt/libcoap/install/lib/libcoap-3-notls.so.3.2.0 /opt/libcoap/profile/COVERAGE-SYMBOLS.txt /opt/libcoap/profile/seeds/SHA256SUMS > /opt/libcoap/profile/BUILD-SHA256SUMS && \
    find /opt/libcoap/install/lib -maxdepth 1 -name 'libcoap-3-notls*' -printf '%f\n' | sort > /opt/libcoap/profile/LIBCOAP-LIBRARIES.txt && \
    dpkg-query -W -f='${Package}=${Version}\n' | sort > /opt/libcoap/profile/BUILD-PACKAGES.txt && \
    /opt/libcoap/profile/fuzz-coap-pdu -help=1 > /opt/libcoap/profile/FUZZER-HELP.txt 2>&1 || test $? -eq 0
USER 1000:1000
WORKDIR /opt/libcoap/profile
ENTRYPOINT ["/opt/libcoap/profile/run.sh"]
