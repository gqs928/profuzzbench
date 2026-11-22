FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG TWEMPROXY_REF=0.5.0
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates git libgraphviz-dev libtool libyaml-dev patch pkg-config python3 && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
RUN set -eux; \
    (cd /tmp/profile-source && sha256sum -c SHA256SUMS); \
    mkdir -p /opt/aflnet /opt/twemproxy; \
    tar -xzf /tmp/profile-source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-memcached.patch aflnet-mutation-marker.patch; do \
      patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; \
    done; \
    cp /tmp/profile-source/memcached_aflnet.c /opt/aflnet/; \
    AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/memcached_aflnet.o /opt/aflnet/aflnet.o -o /tmp/memcached-parser-test; \
    /tmp/memcached-parser-test; \
    git clone --depth 1 --branch "${TWEMPROXY_REF}" https://github.com/twitter/twemproxy.git /tmp/twemproxy; \
    test "$(git -C /tmp/twemproxy describe --tags --exact-match HEAD)" = "${TWEMPROXY_REF}"; \
    git -C /tmp/twemproxy rev-parse HEAD > /tmp/twemproxy-commit.txt; \
    git -C /tmp/twemproxy archive --format=tar.gz --prefix="twemproxy-${TWEMPROXY_REF}/" HEAD > /opt/twemproxy/twemproxy-${TWEMPROXY_REF}.tar.gz; \
    cd /tmp/twemproxy; \
    autoreconf -fvi; \
    CFLAGS='-O1 -g -fno-omit-frame-pointer -Wall' ./configure --disable-dependency-tracking; \
    make -j1; \
    make check; \
    install -D -m 0755 src/nutcracker /opt/twemproxy/nutcracker; \
    { printf 'implementation=Twemproxy\nversion=%s\nrelease_tag=%s\ncommit=' "${TWEMPROXY_REF}" "${TWEMPROXY_REF}"; cat /tmp/twemproxy-commit.txt; \
      printf 'target=nutcracker Memcached ASCII proxy; listen 127.0.0.1:11211; single backend 127.0.0.1:11212\n'; \
      printf 'fuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732; black-box response states\n'; \
      printf 'build=CFLAGS=-O1 -g -fno-omit-frame-pointer -Wall; autoreconf; configure; make check\n'; \
      printf 'twemproxy_version_output='; /opt/twemproxy/nutcracker -V 2>&1 | head -1; \
    } > /opt/twemproxy/BUILD-LOCK.txt; \
    ldd /opt/twemproxy/nutcracker > /opt/twemproxy/SHARED-LIBRARIES.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/twemproxy/AFLNET-SHARED-LIBRARIES.txt; \
    if grep -q 'not found' /opt/twemproxy/SHARED-LIBRARIES.txt /opt/twemproxy/AFLNET-SHARED-LIBRARIES.txt; then exit 1; fi; \
    cp /tmp/profile-source/parser-test.c /opt/twemproxy/parser-test.c; \
    cp /tmp/memcached-parser-test /opt/twemproxy/parser-test

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libgvc6 libyaml-0-2 memcached python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/benchmark/source /opt/benchmark/seeds /results && chown -R benchmark:benchmark /opt/benchmark /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/memcached_aflnet.c /opt/aflnet/memcached_aflnet.c
COPY --from=build /opt/twemproxy/nutcracker /opt/twemproxy/nutcracker
COPY --from=build /opt/twemproxy/BUILD-LOCK.txt /opt/twemproxy/BUILD-LOCK.txt
COPY --from=build /opt/twemproxy/twemproxy-0.5.0.tar.gz /opt/twemproxy/twemproxy-0.5.0.tar.gz
COPY --from=build /opt/twemproxy/SHARED-LIBRARIES.txt /opt/twemproxy/SHARED-LIBRARIES.txt
COPY --from=build /opt/twemproxy/AFLNET-SHARED-LIBRARIES.txt /opt/twemproxy/AFLNET-SHARED-LIBRARIES.txt
COPY --from=build /tmp/profile-source/ /opt/benchmark/source/
COPY --from=build /opt/twemproxy/parser-test /opt/twemproxy/parser-test
COPY --from=build /opt/twemproxy/parser-test.c /opt/twemproxy/parser-test.c
COPY make-seeds.py run_aflnet_timed.py nutcracker.yml README.md ACCEPTANCE.md /opt/benchmark/
COPY seeds/ /opt/benchmark/seeds/
COPY start-services.sh stop-services.sh reset-target.sh protocol_smoke.py replay_queue.py run.sh /opt/benchmark/
RUN set -eux; chmod 0755 /opt/benchmark/*.sh /opt/benchmark/*.py; /opt/twemproxy/nutcracker -V > /opt/benchmark/twemproxy-version.txt 2>&1; grep -Fq '0.5.0' /opt/benchmark/twemproxy-version.txt; /usr/bin/memcached -h 2>&1 | head -1 > /opt/benchmark/memcached-backend-version.txt; ldd /opt/twemproxy/nutcracker | tee /opt/benchmark/runtime-twemproxy-ldd.txt; ldd /opt/aflnet/afl-fuzz | tee /opt/benchmark/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/benchmark/runtime-twemproxy-ldd.txt /opt/benchmark/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/benchmark/runtime-packages.txt; chown -R benchmark:benchmark /opt/benchmark /results
USER 1001:1001
WORKDIR /opt/benchmark
ENTRYPOINT []
