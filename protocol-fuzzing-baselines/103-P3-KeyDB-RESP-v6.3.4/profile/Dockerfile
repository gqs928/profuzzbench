ARG UBUNTU_IMAGE=ubuntu:24.04
FROM ${UBUNTU_IMAGE} AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG KEYDB_REF=v6.3.4
ARG MAKE_JOBS=2
ENV DEBIAN_FRONTEND=noninteractive AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf automake build-essential ca-certificates git libatomic1 libbz2-dev \
    libcurl4-openssl-dev libgraphviz-dev liblz4-dev libnuma-dev libsnappy-dev \
    libssl-dev libtool libzstd-dev make nasm pkg-config python3 tar gzip uuid-dev \
    && rm -rf /var/lib/apt/lists/*
RUN apt-get update && apt-get install -y --no-install-recommends zlib1g-dev && rm -rf /var/lib/apt/lists/*
RUN git clone --depth 1 --branch "${KEYDB_REF}" https://github.com/Snapchat/KeyDB.git /src/keydb && \
    git -C /src/keydb rev-parse HEAD > /tmp/keydb-commit.txt && \
    git -C /src/keydb submodule status > /tmp/keydb-submodules.txt && \
    mkdir -p /opt/keydb/source && \
    tar --exclude=.git --exclude='*/.git' -czf /opt/keydb/source/keydb-v6.3.4-source.tar.gz -C /src/keydb .
RUN make -C /src/keydb -j"${MAKE_JOBS}" BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc
COPY source/ /opt/keydb/profile/source/
COPY tests/ /opt/keydb/profile/tests/
RUN set -eux; \
    (cd /opt/keydb/profile/source && sha256sum -c SHA256SUMS); \
    mkdir -p /opt/aflnet; \
    tar -xzf /opt/keydb/profile/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for patch in aflnet-redis.patch aflnet-stateonly.patch aflnet-dumb-terminate.patch aflnet-mutation-marker.patch; do \
      git -C /opt/aflnet apply --check "/opt/keydb/profile/source/${patch}"; \
      git -C /opt/aflnet apply "/opt/keydb/profile/source/${patch}"; \
    done; \
    cp /opt/keydb/profile/source/redis_aflnet.c /opt/aflnet/redis_aflnet.c; \
    AFL_NO_X86=1 make -C /opt/aflnet -j2 all afl-fuzz afl-replay aflnet-replay
RUN set -eux; \
    cp /opt/aflnet/redis_aflnet.c /tmp/redis_aflnet-test.c; \
    cc -O2 -Wall -Wextra -Werror -I/opt/keydb/profile/tests /opt/keydb/profile/tests/redis-parser-test.c /tmp/redis_aflnet-test.c -o /tmp/redis-parser-test; \
    /tmp/redis-parser-test; grep -a -q REDIS /opt/aflnet/afl-fuzz; \
    mkdir -p /opt/keydb/locks; \
    { printf 'implementation=Snap Inc KeyDB\nrelease=%s\ncommit=' "${KEYDB_REF}"; cat /tmp/keydb-commit.txt; \
      printf 'protocol=Redis RESP2/RESP3\n'; printf 'build_flags=BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc\n'; \
      printf 'submodules:\n'; cat /tmp/keydb-submodules.txt; \
      printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n'; \
      printf 'aflnet_patches=RESP parser, state-only feedback, dumb-mode child reaping, state-loop mutation timer marker\n'; \
      printf 'aflnet_mode=-n response-state feedback; KeyDB source coverage unavailable\n'; } > /opt/keydb/locks/BUILD-LOCK.txt; \
    sha256sum /src/keydb/src/keydb-server /opt/keydb/source/keydb-v6.3.4-source.tar.gz /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c /opt/keydb/profile/source/aflnet-redis.patch /opt/keydb/profile/source/aflnet-stateonly.patch /opt/keydb/profile/source/aflnet-dumb-terminate.patch /opt/keydb/profile/source/aflnet-mutation-marker.patch > /opt/keydb/locks/BUILD-SHA256SUMS; \
    dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/keydb/locks/BUILD-PACKAGES.txt; \
    ldd /src/keydb/src/keydb-server > /opt/keydb/locks/KEYDB-LDD.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/keydb/locks/AFLNET-LDD.txt

FROM ${UBUNTU_IMAGE} AS runtime
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFLNET=/opt/aflnet AFL_PATH=/opt/aflnet \
    AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates libatomic1 libcurl4t64 libgvc6 libnuma1 libssl3t64 python3 \
    && rm -rf /var/lib/apt/lists/*
RUN apt-get update && apt-get install -y --no-install-recommends zlib1g && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/keydb/profile /opt/keydb/locks /opt/aflnet /results
COPY --from=build /src/keydb/src/keydb-server /opt/keydb/keydb-server
COPY --from=build /opt/keydb/source/ /opt/keydb/source/
COPY --from=build /opt/keydb/locks/ /opt/keydb/locks/
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/redis_aflnet.c /opt/aflnet/redis_aflnet.c
COPY source/redis.dict /opt/keydb/profile/redis.dict
COPY make-seeds.py run.sh start-keydb.sh clean.sh replay_queue.py triage_hangs.py protocol_smoke.py run_aflnet_timed.py /opt/keydb/profile/
COPY seeds/ /opt/keydb/profile/seeds/
RUN chmod 0755 /opt/keydb/profile/*.sh /opt/keydb/profile/*.py && \
    python3 /opt/keydb/profile/make-seeds.py && \
    (cd /opt/keydb/profile/seeds && sha256sum -c SHA256SUMS) && \
    sha256sum /opt/keydb/keydb-server /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c \
      /opt/keydb/profile/run.sh /opt/keydb/profile/start-keydb.sh /opt/keydb/profile/clean.sh \
      /opt/keydb/profile/replay_queue.py /opt/keydb/profile/protocol_smoke.py \
      /opt/keydb/profile/triage_hangs.py /opt/keydb/profile/run_aflnet_timed.py \
      /opt/keydb/profile/seeds/SHA256SUMS \
      /opt/keydb/profile/redis.dict > /opt/keydb/locks/RUNTIME-SHA256SUMS && \
    dpkg-query -W -f='${Package}=${Version}\n' | sort > /opt/keydb/locks/RUNTIME-PACKAGES.txt && \
    chown -R 1000:1000 /opt/keydb /opt/aflnet /results && \
    ldd /opt/keydb/keydb-server | tee /opt/keydb/locks/RUNTIME-KEYDB-LDD.txt && \
    ldd /opt/aflnet/afl-fuzz | tee /opt/keydb/locks/RUNTIME-AFLNET-LDD.txt && \
    ! grep -q 'not found' /opt/keydb/locks/RUNTIME-KEYDB-LDD.txt
USER 1000:1000
WORKDIR /opt/keydb/profile
ENTRYPOINT ["/opt/keydb/profile/run.sh"]
