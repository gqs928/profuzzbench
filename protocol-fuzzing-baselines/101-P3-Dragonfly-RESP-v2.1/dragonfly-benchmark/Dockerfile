FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG DRAGONFLY_REF=v2.1
ARG BUILD_JOBS=1
ENV DEBIAN_FRONTEND=noninteractive
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends afl++ autoconf autoconf-archive automake bison build-essential ca-certificates clang cmake git gperf libboost-context-dev libclang-rt-17-dev libssl-dev libtool libunwind-dev liburing-dev make ninja-build pkg-config python3 zlib1g-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /src
RUN git clone --recursive --depth 1 --branch "${DRAGONFLY_REF}" https://github.com/dragonflydb/dragonfly.git dragonfly && git -C dragonfly describe --tags --exact-match HEAD > /tmp/dragonfly-tag.txt && test "$(cat /tmp/dragonfly-tag.txt)" = "${DRAGONFLY_REF}" && git -C dragonfly rev-parse HEAD > /tmp/dragonfly-commit.txt && git -C dragonfly submodule status --recursive > /tmp/dragonfly-submodules.txt
WORKDIR /src/dragonfly
RUN apt-get update && apt-get install -y --no-install-recommends lld && rm -rf /var/lib/apt/lists/*
RUN export AFL_USE_ASAN=1 CC=afl-clang-fast CXX=afl-clang-fast++ && ./helio/blaze.sh -release -DUSE_AFL=ON -DWITH_AWS=OFF -DWITH_GCP=OFF -DWITH_SEARCH=OFF -DWITH_COLLECTION_CMDS=ON -DWITH_EXTENSION_CMDS=ON -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld && AFL_USE_ASAN=1 cmake -L -B build-opt -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=/usr/bin/afl-clang-fast++ -DCMAKE_C_COMPILER=/usr/bin/afl-clang-fast -GNinja -DUSE_AFL=ON -DENABLE_GIT_VERSION=ON -DWITH_AWS=OFF -DWITH_GCP=OFF -DWITH_SEARCH=OFF -DWITH_COLLECTION_CMDS=ON -DWITH_EXTENSION_CMDS=ON -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld && if ninja -C build-opt -j${BUILD_JOBS} dragonfly; then touch /tmp/dragonfly-build-success; else echo 'Dragonfly compile/link will be retried in the next layer for complete diagnostics.' >&2; touch /tmp/dragonfly-build-retry; fi
COPY build-smoke-target.py /tmp/build-smoke-target.py
RUN set -eux; \
    if [ -f /tmp/dragonfly-build-retry ]; then \
      if ! AFL_USE_ASAN=1 CC=afl-clang-fast CXX=afl-clang-fast++ ninja -C build-opt dragonfly > /tmp/dragonfly-relink.log 2>&1; then \
        echo 'Dragonfly final link diagnostics:' >&2; tail -n 80 /tmp/dragonfly-relink.log >&2; exit 1; \
      fi; \
    else \
      test -f /tmp/dragonfly-build-success; \
    fi; \
    python3 /tmp/build-smoke-target.py; \
    install -D -m 0755 build-opt/dragonfly /opt/dragonfly/dragonfly; \
    install -D -m 0755 build-opt/dragonfly-smoke /opt/dragonfly/dragonfly-smoke; \
    { printf 'implementation=Dragonfly\nversion=%s\nrelease_tag=%s\nruntime_version=df-%s\n' "${DRAGONFLY_REF}" "${DRAGONFLY_REF}" "${DRAGONFLY_REF}"; printf 'commit='; cat /tmp/dragonfly-commit.txt; \
      printf 'compiler='; afl-clang-fast++ --version | head -1; \
      printf 'source_build=helio/blaze.sh -release -DUSE_AFL=ON; then cmake -L -B build-opt -DCMAKE_CXX_COMPILER=/usr/bin/afl-clang-fast++ -DCMAKE_C_COMPILER=/usr/bin/afl-clang-fast -DUSE_AFL=ON -DENABLE_GIT_VERSION=ON\n'; \
      printf 'instrumentation=afl-clang-fast++ with AFL_USE_ASAN=1 exported for CMake and Ninja\n'; \
      printf 'runtime_version_identity=enabled from exact Git tag and commit; no synthetic dev banner\n'; \
      printf 'linker=LLVM lld (-fuse-ld=lld)\n'; \
      printf 'target=upstream dfly_main.cc USE_AFL persistent-mode adapter; stdin testcase forwarded over loopback TCP/RESP\n'; \
      printf 'protocol_smoke_target=normal Dragonfly server entrypoint compiled from the same dfly_main.cc with only USE_AFL adapter disabled; linked to cached release objects; never used for fuzzing\n'; \
      printf '\nrecursive_submodules:\n'; cat /tmp/dragonfly-submodules.txt; } > /opt/dragonfly/BUILD-LOCK.txt; \
    cp /tmp/dragonfly-submodules.txt /opt/dragonfly/SUBMODULES.txt; \
    ldd /opt/dragonfly/dragonfly > /opt/dragonfly/SHARED-LIBRARIES.txt; \
    ldd /opt/dragonfly/dragonfly-smoke > /opt/dragonfly/SMOKE-SHARED-LIBRARIES.txt; \
    nm -a /opt/dragonfly/dragonfly > /tmp/dragonfly.symbols; \
    grep -q 'FLAGS_afl_loop_limit' /tmp/dragonfly.symbols; \
    grep -q '__afl_area_ptr' /tmp/dragonfly.symbols; \
    grep -q '__afl_persistent_loop' /tmp/dragonfly.symbols; \
    strings /opt/dragonfly/dragonfly > /tmp/dragonfly.strings; \
    grep -qx "df-${DRAGONFLY_REF}" /tmp/dragonfly.strings; \
    echo 'Dragonfly build, runtime dependencies, upstream AFL persistent adapter and coverage symbols verified.'
FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends afl++ ca-certificates libboost-context1.83.0 libboost-system1.83.0 libssl3t64 libunwind8 liburing2 python3 && rm -rf /var/lib/apt/lists/* && mkdir -p /opt/dragonfly/profile /results && useradd --uid 1001 --create-home --shell /bin/bash benchmark
COPY --from=build /opt/dragonfly/dragonfly /opt/dragonfly/dragonfly
COPY --from=build /opt/dragonfly/dragonfly-smoke /opt/dragonfly/dragonfly-smoke
COPY --from=build /opt/dragonfly/BUILD-LOCK.txt /opt/dragonfly/BUILD-LOCK.txt
COPY --from=build /opt/dragonfly/SUBMODULES.txt /opt/dragonfly/SUBMODULES.txt
COPY --from=build /opt/dragonfly/SHARED-LIBRARIES.txt /opt/dragonfly/SHARED-LIBRARIES.txt
COPY --from=build /opt/dragonfly/SMOKE-SHARED-LIBRARIES.txt /opt/dragonfly/SMOKE-SHARED-LIBRARIES.txt
COPY make-seeds.py run.sh replay.py protocol_smoke.py README.md /opt/dragonfly/profile/
COPY seeds/ /opt/dragonfly/profile/seeds/
RUN chmod 0755 /opt/dragonfly/profile/make-seeds.py /opt/dragonfly/profile/run.sh /opt/dragonfly/profile/replay.py /opt/dragonfly/profile/protocol_smoke.py && sha256sum /opt/dragonfly/dragonfly /opt/dragonfly/dragonfly-smoke /opt/dragonfly/BUILD-LOCK.txt /opt/dragonfly/SUBMODULES.txt /opt/dragonfly/profile/run.sh /opt/dragonfly/profile/replay.py /opt/dragonfly/profile/protocol_smoke.py /opt/dragonfly/profile/README.md /opt/dragonfly/profile/seeds/SHA256SUMS > /opt/dragonfly/BUILD-SHA256SUMS && chown -R benchmark:benchmark /opt/dragonfly /results && ldd /opt/dragonfly/dragonfly | tee /opt/dragonfly/RUNTIME-LDD.txt && ldd /opt/dragonfly/dragonfly-smoke | tee /opt/dragonfly/SMOKE-RUNTIME-LDD.txt
USER 1001:1001
WORKDIR /opt/dragonfly/profile
ENTRYPOINT ["/opt/dragonfly/profile/run.sh"]
