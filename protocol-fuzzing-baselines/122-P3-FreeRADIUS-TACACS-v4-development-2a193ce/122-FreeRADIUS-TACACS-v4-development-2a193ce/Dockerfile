FROM dockerproxy.net/library/ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /tmp/freeradius-src

RUN sed -i 's|archive.ubuntu.com/ubuntu|us.archive.ubuntu.com/ubuntu|g' /etc/apt/sources.list.d/ubuntu.sources \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 update \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 \
       install -y --no-install-recommends \
       autoconf automake bison build-essential ca-certificates clang-18 git \
       flex libcap-dev libclang-rt-18-dev libpcre2-dev libreadline-dev \
       libssl-dev libtalloc-dev libtool llvm-18 make pkg-config python3 \
    && rm -rf /var/lib/apt/lists/*

# FreeRADIUS v4 requires libkqueue on Linux; install it separately so the
# base compiler/dependency layer remains reusable while fixing this package.
RUN apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 update \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=2 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 \
       install -y --no-install-recommends libkqueue-dev \
    && rm -rf /var/lib/apt/lists/*

COPY freeradius-v4-dev-2a193ce9307aa548456efcbb4a873e0027531fe6.tar.gz /tmp/freeradius.tar.gz
COPY prepare_seeds.py /opt/benchmark/prepare_seeds.py
COPY enable-tcp-fuzzer.py /opt/benchmark/enable-tcp-fuzzer.py
COPY seeds/corpus/ /opt/benchmark/seeds/corpus/
COPY seeds/SEED-MANIFEST.json /opt/benchmark/seeds/SEED-MANIFEST.json
COPY run-container.sh /opt/benchmark/run-container.sh

RUN mkdir -p /tmp/freeradius-src \
    && tar -xzf /tmp/freeradius.tar.gz -C /tmp/freeradius-src --strip-components=1 \
    && mkdir -p /tmp/reseed \
    && python3 /opt/benchmark/prepare_seeds.py /tmp/reseed/corpus /tmp/reseed/SEED-MANIFEST.json \
    && diff -r /opt/benchmark/seeds/corpus /tmp/reseed/corpus \
    && cmp /opt/benchmark/seeds/SEED-MANIFEST.json /tmp/reseed/SEED-MANIFEST.json \
    && CC=clang-18 CXX=clang++-18 CFLAGS='-O1 -g' \
       ./configure --enable-fuzzer --enable-address-sanitizer \
         --enable-undefined-behaviour-sanitizer --enable-coverage \
         --with-docdir=no --disable-openssl-version-check \
    # This v4 snapshot has one empty version macro; upstream's sed rule emits
    # an invalid bare Make token, so pre-generate the same file with it empty.
    && mkdir -p build \
    && grep '^#define' src/include/autoconf.h | sed 's/#define /AC_/;s/ / := /' > build/autoconf.mk \
    && sed -i -E 's/^(AC_[A-Za-z0-9_]+)$/\1 :=/' build/autoconf.mk \
    && make -j2 FUZZER_PROTO_LIBS=libfreeradius-tacacs.la build/bin/local/fuzzer_tacacs \
    && python3 /opt/benchmark/enable-tcp-fuzzer.py \
    && make -j2 FUZZER_PROTO_LIBS=libfreeradius-tacacs.la build/bin/local/fuzzer_tacacs \
    && test -x build/bin/local/fuzzer_tacacs \
    && install -d /opt/benchmark/share/dictionary \
    && cp -a share/dictionary/. /opt/benchmark/share/dictionary/ \
    && clang-18 --version > /opt/benchmark/clang-version.txt \
    && llvm-profdata-18 --version > /opt/benchmark/llvm-profdata-version.txt \
    && dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/benchmark/toolchain-lock.txt \
    && cp -a config.log /opt/benchmark/config.log \
    && chmod +x /opt/benchmark/run-container.sh \
    && chown -R 1000:1000 /opt/benchmark

ENV FR_DICTIONARY_DIR=/opt/benchmark/share/dictionary
USER 1000:1000
WORKDIR /tmp/freeradius-src
ENTRYPOINT ["/bin/bash", "/opt/benchmark/run-container.sh"]
