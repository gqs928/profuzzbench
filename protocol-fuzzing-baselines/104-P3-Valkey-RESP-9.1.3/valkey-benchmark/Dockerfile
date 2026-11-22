ARG UBUNTU_IMAGE=ubuntu:24.04
FROM ${UBUNTU_IMAGE} AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG VALKEY_REF=9.1.3
ARG MAKE_JOBS=2
ENV DEBIAN_FRONTEND=noninteractive AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf automake build-essential ca-certificates git libatomic1 libbz2-dev \
    libcurl4-openssl-dev libgraphviz-dev liblz4-dev libnuma-dev libsnappy-dev \
    libssl-dev libtool libzstd-dev make nasm pkg-config python3 tar gzip uuid-dev \
    && rm -rf /var/lib/apt/lists/*
RUN apt-get update && apt-get install -y --no-install-recommends zlib1g-dev && rm -rf /var/lib/apt/lists/*
RUN git clone --depth 1 --branch "${VALKEY_REF}" https://github.com/valkey-io/valkey.git /src/valkey && \
    git -C /src/valkey rev-parse HEAD > /tmp/valkey-commit.txt && \
    mkdir -p /opt/valkey/source && \
    tar --exclude=.git --exclude='*/.git' -czf /opt/valkey/source/valkey-9.1.3-source.tar.gz -C /src/valkey .
RUN make -C /src/valkey -j"${MAKE_JOBS}" BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc
COPY source/ /opt/valkey/profile/source/
COPY tests/ /opt/valkey/profile/tests/
RUN set -eux; \
    (cd /opt/valkey/profile/source && sha256sum -c SHA256SUMS); \
    mkdir -p /opt/aflnet; \
    tar -xzf /opt/valkey/profile/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for patch in aflnet-redis.patch aflnet-stateonly.patch aflnet-dumb-terminate.patch aflnet-mutation-marker.patch; do \
      git -C /opt/aflnet apply --check "/opt/valkey/profile/source/${patch}"; \
      git -C /opt/aflnet apply "/opt/valkey/profile/source/${patch}"; \
    done; \
    cp /opt/valkey/profile/source/redis_aflnet.c /opt/aflnet/redis_aflnet.c; \
    AFL_NO_X86=1 make -C /opt/aflnet -j"${MAKE_JOBS}" all afl-fuzz afl-replay aflnet-replay
RUN set -eux; \
    cp /opt/aflnet/redis_aflnet.c /tmp/redis_aflnet-test.c; \
    cc -O2 -Wall -Wextra -Werror -I/opt/valkey/profile/tests /opt/valkey/profile/tests/redis-parser-test.c /tmp/redis_aflnet-test.c -o /tmp/redis-parser-test; \
    /tmp/redis-parser-test; grep -a -q REDIS /opt/aflnet/afl-fuzz; \
    mkdir -p /opt/valkey/locks; \
    { printf 'implementation=Valkey project\nrelease=%s\ncommit=' "${VALKEY_REF}"; cat /tmp/valkey-commit.txt; \
      printf 'protocol=Redis RESP2/RESP3\n'; printf 'build_flags=BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc\n'; \
      printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n'; \
      printf 'aflnet_patches=RESP parser, state-only feedback, dumb-mode child reaping, state-loop mutation timer marker\n'; \
      printf 'aflnet_mode=-n response-state feedback; Valkey source coverage unavailable\n'; } > /opt/valkey/locks/BUILD-LOCK.txt; \
    sha256sum /src/valkey/src/valkey-server /opt/valkey/source/valkey-9.1.3-source.tar.gz /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c /opt/valkey/profile/source/aflnet-redis.patch /opt/valkey/profile/source/aflnet-stateonly.patch /opt/valkey/profile/source/aflnet-dumb-terminate.patch /opt/valkey/profile/source/aflnet-mutation-marker.patch > /opt/valkey/locks/BUILD-SHA256SUMS; \
    dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/valkey/locks/BUILD-PACKAGES.txt; \
    ldd /src/valkey/src/valkey-server > /opt/valkey/locks/VALKEY-LDD.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/valkey/locks/AFLNET-LDD.txt

FROM ${UBUNTU_IMAGE} AS runtime
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFLNET=/opt/aflnet AFL_PATH=/opt/aflnet \
    AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates libatomic1 libcurl4t64 libgvc6 libnuma1 libssl3t64 python3 \
    && rm -rf /var/lib/apt/lists/*
RUN apt-get update && apt-get install -y --no-install-recommends zlib1g && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/valkey/profile /opt/valkey/locks /opt/aflnet /results
COPY --from=build /src/valkey/src/valkey-server /opt/valkey/valkey-server
COPY --from=build /opt/valkey/source/ /opt/valkey/source/
COPY --from=build /opt/valkey/locks/ /opt/valkey/locks/
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/redis_aflnet.c /opt/aflnet/redis_aflnet.c
COPY source/redis.dict /opt/valkey/profile/redis.dict
COPY make-seeds.py run.sh start-valkey.sh clean.sh replay_queue.py triage_hangs.py protocol_smoke.py run_aflnet_timed.py /opt/valkey/profile/
COPY seeds/ /opt/valkey/profile/seeds/
RUN chmod 0755 /opt/valkey/profile/*.sh /opt/valkey/profile/*.py && \
    python3 /opt/valkey/profile/make-seeds.py && \
    (cd /opt/valkey/profile/seeds && sha256sum -c SHA256SUMS) && \
    sha256sum /opt/valkey/valkey-server /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c \
      /opt/valkey/profile/run.sh /opt/valkey/profile/start-valkey.sh /opt/valkey/profile/clean.sh \
      /opt/valkey/profile/replay_queue.py /opt/valkey/profile/protocol_smoke.py \
      /opt/valkey/profile/triage_hangs.py /opt/valkey/profile/run_aflnet_timed.py \
      /opt/valkey/profile/seeds/SHA256SUMS \
      /opt/valkey/profile/redis.dict > /opt/valkey/locks/RUNTIME-SHA256SUMS && \
    dpkg-query -W -f='${Package}=${Version}\n' | sort > /opt/valkey/locks/RUNTIME-PACKAGES.txt && \
    chown -R 1000:1000 /opt/valkey /opt/aflnet /results && \
    ldd /opt/valkey/valkey-server | tee /opt/valkey/locks/RUNTIME-VALKEY-LDD.txt && \
    ldd /opt/aflnet/afl-fuzz | tee /opt/valkey/locks/RUNTIME-AFLNET-LDD.txt && \
    ! grep -q 'not found' /opt/valkey/locks/RUNTIME-VALKEY-LDD.txt
USER 1000:1000
WORKDIR /opt/valkey/profile
ENTRYPOINT ["/opt/valkey/profile/run.sh"]
