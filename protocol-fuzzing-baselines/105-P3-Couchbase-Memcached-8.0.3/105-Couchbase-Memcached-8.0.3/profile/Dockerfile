ARG UBUNTU_IMAGE=ubuntu:24.04
FROM ${UBUNTU_IMAGE} AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG MAKE_JOBS=1
ENV DEBIAN_FRONTEND=noninteractive AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential ca-certificates git libgraphviz-dev make patch python3 tar gzip \
    && rm -rf /var/lib/apt/lists/*
COPY source/ /opt/couchbase/source/
COPY tests/ /opt/couchbase/profile/tests/
RUN set -eux; \
    (cd /opt/couchbase/source && sha256sum -c SHA256SUMS); \
    mkdir -p /opt/aflnet; \
    tar -xzf /opt/couchbase/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for patch in aflnet-stateonly.patch aflnet-dumb-terminate.patch aflnet-mutation-marker.patch aflnet-couchbase.patch; do \
      git -C /opt/aflnet apply --check "/opt/couchbase/source/${patch}"; \
      git -C /opt/aflnet apply "/opt/couchbase/source/${patch}"; \
    done; \
    cp /opt/couchbase/source/couchbase_binary_aflnet.c /opt/aflnet/couchbase_binary_aflnet.c; \
    AFL_NO_X86=1 make -C /opt/aflnet -j"${MAKE_JOBS}" all afl-fuzz afl-replay aflnet-replay
RUN set -eux; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /opt/couchbase/profile/tests/parser-test.c \
      /opt/aflnet/couchbase_binary_aflnet.c -o /tmp/couchbase-parser-test; \
    /tmp/couchbase-parser-test; \
    grep -a -q COUCHBASE /opt/aflnet/afl-fuzz; \
    mkdir -p /opt/couchbase/locks; \
    printf 'implementation=Couchbase Server\nrelease=8.0.3\nprotocol=classic Memcached binary KV (0x80/0x81)\n' > /opt/couchbase/locks/BUILD-LOCK.txt; \
    printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n' >> /opt/couchbase/locks/BUILD-LOCK.txt; \
    printf 'feedback=AFLNet black-box response-state; no source coverage\nreset=one persistent single-node service; authenticated Couchbase REST bucket flush before each testcase\n' >> /opt/couchbase/locks/BUILD-LOCK.txt; \
    sha256sum /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay \
      /opt/aflnet/couchbase_binary_aflnet.c /opt/couchbase/source/aflnet-couchbase.patch \
      /opt/couchbase/source/aflnet-stateonly.patch /opt/couchbase/source/aflnet-dumb-terminate.patch \
      /opt/couchbase/source/aflnet-mutation-marker.patch \
      > /opt/couchbase/locks/BUILD-SHA256SUMS; \
    dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/couchbase/locks/BUILD-PACKAGES.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/couchbase/locks/AFLNET-LDD.txt

FROM ${UBUNTU_IMAGE} AS runtime
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFLNET=/opt/aflnet AFL_PATH=/opt/aflnet \
    AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 \
    COUCHBASE_HOST=127.0.0.1 COUCHBASE_PORT=11210 \
    COUCHBASE_USER=Administrator COUCHBASE_PASSWORD=password COUCHBASE_BUCKET=default
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates libgvc6 python3 \
    && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/couchbase/profile /opt/couchbase/locks /opt/couchbase/source /opt/aflnet /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/couchbase_binary_aflnet.c /opt/aflnet/couchbase_binary_aflnet.c
COPY --from=build /opt/couchbase/locks/ /opt/couchbase/locks/
COPY --from=build /opt/couchbase/source/ /opt/couchbase/source/
COPY --from=build /opt/couchbase/profile/tests/parser-test.c /opt/couchbase/profile/tests/parser-test.c
COPY Dockerfile README.md target-setup.md make-seeds.py couchbase_client.py protocol_smoke.py \
    replay_queue.py run_aflnet_timed.py run.sh clean.sh /opt/couchbase/profile/
COPY source/ /opt/couchbase/profile/source/
COPY seeds/ /opt/couchbase/profile/seeds/
RUN chmod 0755 /opt/couchbase/profile/*.sh /opt/couchbase/profile/*.py && \
    python3 /opt/couchbase/profile/make-seeds.py && \
    (cd /opt/couchbase/profile/seeds && sha256sum -c SHA256SUMS) && \
    sha256sum /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay \
      /opt/aflnet/couchbase_binary_aflnet.c /opt/couchbase/profile/couchbase_client.py \
      /opt/couchbase/profile/run.sh /opt/couchbase/profile/clean.sh /opt/couchbase/profile/make-seeds.py \
      /opt/couchbase/profile/protocol_smoke.py /opt/couchbase/profile/replay_queue.py \
      /opt/couchbase/profile/run_aflnet_timed.py /opt/couchbase/profile/seeds/SHA256SUMS \
      /opt/couchbase/profile/source/memcached-binary.dict > /opt/couchbase/locks/RUNTIME-SHA256SUMS && \
    dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/couchbase/locks/RUNTIME-PACKAGES.txt && \
    ldd /opt/aflnet/afl-fuzz | tee /opt/couchbase/locks/RUNTIME-AFLNET-LDD.txt && \
    ! grep -q 'not found' /opt/couchbase/locks/RUNTIME-AFLNET-LDD.txt && \
    chown -R 1000:1000 /opt/couchbase /opt/aflnet /results
USER 1000:1000
WORKDIR /opt/couchbase/profile
ENTRYPOINT ["/opt/couchbase/profile/run.sh"]
