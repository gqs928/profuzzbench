ARG DOTNET_SDK_IMAGE=mcr.microsoft.com/dotnet/sdk:10.0
FROM ${DOTNET_SDK_IMAGE} AS build
ARG GARNET_REF=v2.2.13
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
ENV DEBIAN_FRONTEND=noninteractive DOTNET_CLI_TELEMETRY_OPTOUT=1 DOTNET_NOLOGO=1
RUN apt-get update && apt-get install -y --no-install-recommends build-essential ca-certificates git libgraphviz-dev libgvc6 patch python3 tar gzip && rm -rf /var/lib/apt/lists/*
WORKDIR /src
RUN git clone --depth 1 --branch "${GARNET_REF}" https://github.com/microsoft/garnet.git garnet && git -C garnet rev-parse HEAD > /tmp/garnet-commit.txt && git -C garnet archive --format=tar.gz --prefix=garnet-${GARNET_REF}/ "${GARNET_REF}" > /tmp/garnet-source.tar.gz
WORKDIR /src/garnet
RUN dotnet publish main/GarnetServer/GarnetServer.csproj -c Release -f net10.0 -o /opt/garnet/publish --no-self-contained -p:EnableSourceLink=false -p:EnableSourceControlManagerQueries=false --nologo && mkdir -p /opt/garnet/source && cp /tmp/garnet-source.tar.gz /opt/garnet/source/garnet-v2.2.13.tar.gz && cp /tmp/garnet-commit.txt /opt/garnet/source/commit.txt
COPY source/ /opt/garnet/profile/source/
COPY tests/ /opt/garnet/profile/tests/
RUN set -eux; (cd /opt/garnet/profile/source && sha256sum -c SHA256SUMS); cd /opt/garnet/profile; mkdir -p /opt/aflnet; tar -xzf source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; git -C /opt/aflnet apply --check /opt/garnet/profile/source/aflnet-redis.patch; git -C /opt/aflnet apply /opt/garnet/profile/source/aflnet-redis.patch; git -C /opt/aflnet apply --check /opt/garnet/profile/source/aflnet-stateonly.patch; git -C /opt/aflnet apply /opt/garnet/profile/source/aflnet-stateonly.patch; git -C /opt/aflnet apply --check /opt/garnet/profile/source/aflnet-dumb-terminate.patch; git -C /opt/aflnet apply /opt/garnet/profile/source/aflnet-dumb-terminate.patch; git -C /opt/aflnet apply --check /opt/garnet/profile/source/aflnet-mutation-marker.patch; git -C /opt/aflnet apply /opt/garnet/profile/source/aflnet-mutation-marker.patch; cp source/redis_aflnet.c /opt/aflnet/redis_aflnet.c; AFL_NO_X86=1 make -C /opt/aflnet -j2 all afl-fuzz afl-replay aflnet-replay
RUN set -eux; cp /opt/aflnet/redis_aflnet.c /tmp/redis_aflnet-test.c; cc -O2 -Wall -Wextra -Werror -I/opt/garnet/profile/tests /opt/garnet/profile/tests/redis-parser-test.c /tmp/redis_aflnet-test.c -o /tmp/redis-parser-test; /tmp/redis-parser-test; grep -a -q REDIS /opt/aflnet/afl-fuzz; mkdir -p /opt/garnet/locks; { printf 'implementation=Microsoft Garnet\nrelease=%s\ncommit=' "${GARNET_REF}"; cat /tmp/garnet-commit.txt; printf 'framework=net10.0\n'; dotnet --info | sed -n '1,30p'; printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n'; printf 'aflnet_patches=RESP parser, state-only feedback, dumb-mode child reaping, state-loop mutation timer marker\n'; printf 'aflnet_mode=-n response-state feedback; Garnet assembly not coverage-instrumented\n'; } > /opt/garnet/locks/BUILD-LOCK.txt; sha256sum /opt/garnet/publish/GarnetServer.dll /opt/garnet/source/garnet-v2.2.13.tar.gz /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c /opt/garnet/profile/source/aflnet-redis.patch /opt/garnet/profile/source/aflnet-stateonly.patch /opt/garnet/profile/source/aflnet-dumb-terminate.patch /opt/garnet/profile/source/aflnet-mutation-marker.patch > /opt/garnet/locks/BUILD-SHA256SUMS; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/garnet/locks/BUILD-PACKAGES.txt; ldd /opt/aflnet/afl-fuzz > /opt/garnet/locks/AFLNET-LDD.txt
FROM mcr.microsoft.com/dotnet/runtime:10.0 AS runtime
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFLNET=/opt/aflnet AFL_PATH=/opt/aflnet AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 DOTNET_CLI_TELEMETRY_OPTOUT=1 DOTNET_NOLOGO=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates libaio1t64 libgvc6 liblua5.4-0 liburing2 python3 && ARCH="$(uname -m)" && case "$ARCH" in x86_64) MULTIARCH="x86_64-linux-gnu";; aarch64) MULTIARCH="aarch64-linux-gnu";; *) MULTIARCH="$ARCH-linux-gnu";; esac && ln -sf "/usr/lib/${MULTIARCH}/libaio.so.1t64" "/usr/lib/${MULTIARCH}/libaio.so.1" && DN_DIR=$(ls -d /usr/share/dotnet/shared/Microsoft.NETCore.App/* 2>/dev/null | head -n1 || true) && if [ -n "$DN_DIR" ]; then ln -sf "/usr/lib/${MULTIARCH}/liblua5.4.so.0" "$DN_DIR/liblua54.so"; fi && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/garnet/profile /opt/garnet/locks /results
COPY --from=build /opt/garnet/publish/ /opt/garnet/publish/
COPY --from=build /opt/garnet/source/ /opt/garnet/source/
COPY --from=build /opt/garnet/locks/ /opt/garnet/locks/
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/redis_aflnet.c /opt/aflnet/redis_aflnet.c
COPY --from=build /opt/garnet/profile/source/redis.dict /opt/garnet/profile/redis.dict
COPY make-seeds.py run.sh start-garnet.sh clean.sh replay_queue.py triage_hangs.py protocol_smoke.py run_aflnet_timed.py /opt/garnet/profile/
COPY seeds/ /opt/garnet/profile/seeds/
RUN chmod 0755 /opt/garnet/profile/*.sh /opt/garnet/profile/*.py && sha256sum /opt/garnet/publish/GarnetServer.dll /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c /opt/garnet/profile/run.sh /opt/garnet/profile/start-garnet.sh /opt/garnet/profile/clean.sh /opt/garnet/profile/replay_queue.py /opt/garnet/profile/triage_hangs.py /opt/garnet/profile/protocol_smoke.py /opt/garnet/profile/run_aflnet_timed.py /opt/garnet/profile/seeds/SHA256SUMS /opt/garnet/profile/redis.dict > /opt/garnet/locks/RUNTIME-SHA256SUMS && dpkg-query -W -f='${Package}=${Version}\n' | sort > /opt/garnet/locks/RUNTIME-PACKAGES.txt && chown -R 1000:1000 /opt/garnet /opt/aflnet /results && ldd /opt/aflnet/afl-fuzz | tee /opt/garnet/locks/RUNTIME-AFLNET-LDD.txt
USER 1000:1000
WORKDIR /opt/garnet/profile
ENTRYPOINT ["/opt/garnet/profile/run.sh"]
