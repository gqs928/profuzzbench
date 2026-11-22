FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG SSDB_REF=1.9.9
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates git libbz2-dev libgraphviz-dev liblz4-dev libsnappy-dev libssl-dev libtool libzstd-dev patch pkg-config python3 zlib1g-dev && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
RUN set -eux; \
    cd /tmp/profile-source; sha256sum -c SHA256SUMS; \
    mkdir -p /opt/aflnet; tar -xzf aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-ssdb.patch aflnet-mutation-marker.patch; do patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; done; \
    cp /tmp/profile-source/ssdb_aflnet.c /opt/aflnet/; \
    AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/ssdb_aflnet.o /opt/aflnet/aflnet.o -o /tmp/ssdb-parser-test; \
    /tmp/ssdb-parser-test; \
    git clone --depth 1 --branch "${SSDB_REF}" https://github.com/ideawu/ssdb.git /tmp/ssdb; \
    test "$(git -C /tmp/ssdb describe --tags --exact-match HEAD)" = "${SSDB_REF}"; \
    git -C /tmp/ssdb rev-parse HEAD > /tmp/ssdb-commit.txt; \
    mkdir -p /opt/ssdb; \
    git -C /tmp/ssdb archive --format=tar.gz --prefix="ssdb-${SSDB_REF}/" HEAD > /opt/ssdb/ssdb-${SSDB_REF}.tar.gz; \
    cd /tmp/ssdb; make -j1; \
    install -D -m 0755 ssdb-server /opt/ssdb/ssdb-server; \
    install -D -m 0755 tools/ssdb-cli /opt/ssdb/ssdb-cli; \
    cp ssdb.conf /opt/ssdb/ssdb.conf; \
    cp /tmp/ssdb-parser-test /opt/ssdb/parser-test; \
    cp /tmp/profile-source/parser-test.c /opt/ssdb/parser-test.c; \
    { printf 'implementation=SSDB\nversion=%s\nrelease_tag=%s\ncommit=' "${SSDB_REF}" "${SSDB_REF}"; cat /tmp/ssdb-commit.txt; \
      printf 'target=upstream ssdb-server, native SSDB TCP protocol, fresh LevelDB work directory per testcase\n'; \
      printf 'fuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732; custom SSDB parser; black-box response states\n'; \
      printf 'build=Ubuntu 24.04; upstream make -j1; compiler='; g++ --version | head -1; } > /opt/ssdb/BUILD-LOCK.txt; \
    sha256sum /opt/ssdb/ssdb-${SSDB_REF}.tar.gz > /opt/ssdb/SSDB-SOURCE-SHA256SUMS; \
    ldd /opt/ssdb/ssdb-server > /opt/ssdb/SHARED-LIBRARIES.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/ssdb/AFLNET-SHARED-LIBRARIES.txt; \
    if grep -q 'not found' /opt/ssdb/SHARED-LIBRARIES.txt /opt/ssdb/AFLNET-SHARED-LIBRARIES.txt; then exit 1; fi

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libbz2-1.0 libgvc6 liblz4-1 libsnappy1v5 libssl3t64 libzstd1 python3 zlib1g && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/ssdb/source /opt/ssdb/seeds /results && chown -R benchmark:benchmark /opt/ssdb /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/ssdb_aflnet.c /opt/aflnet/ssdb_aflnet.c
COPY --from=build /opt/ssdb/ /opt/ssdb/
COPY source/ /opt/ssdb/source/
COPY seeds/ /opt/ssdb/seeds/
COPY README.md ACCEPTANCE.md make-seeds.py prepare-conf.py protocol_smoke.py replay_queue.py run.sh run_aflnet_timed.py start-services.sh stop-services.sh reset-target.sh /opt/ssdb/
RUN set -eux; chmod 0755 /opt/ssdb/*.sh /opt/ssdb/*.py; python3 -m py_compile /opt/ssdb/*.py; /opt/ssdb/ssdb-server --help > /opt/ssdb/ssdb-version.txt 2>&1 || true; ldd /opt/ssdb/ssdb-server | tee /opt/ssdb/runtime-ssdb-ldd.txt; ldd /opt/aflnet/afl-fuzz | tee /opt/ssdb/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/ssdb/runtime-ssdb-ldd.txt /opt/ssdb/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/ssdb/runtime-packages.txt; chown -R benchmark:benchmark /opt/ssdb /results
USER 1001:1001
WORKDIR /opt/ssdb
ENTRYPOINT []
