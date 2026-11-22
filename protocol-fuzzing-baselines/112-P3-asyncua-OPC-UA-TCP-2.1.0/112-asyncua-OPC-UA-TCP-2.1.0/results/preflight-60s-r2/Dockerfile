FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates libgraphviz-dev libtool make patch pkg-config python3 python3-dev python3-pip python3-venv && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
COPY seeds/source-corpus/ /tmp/profile-seeds/source-corpus/
COPY asyncua_server.py /tmp/profile-source/
RUN set -eux; \
    cd /tmp/profile-source; sha256sum -c SHA256SUMS; \
    cd /tmp/profile-seeds/source-corpus; sha256sum -c SHA256SUMS; cd /tmp/profile-source; \
    mkdir -p /opt/aflnet /opt/asyncua-bench/source /opt/asyncua-bench/seeds/source-corpus /opt/asyncua-venv /tmp/asyncua-source; \
    tar -xzf asyncua-2.1.0.tar.gz -C /tmp/asyncua-source --strip-components=1; \
    tar -xzf aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-mutation-marker.patch aflnet-opcua.patch; do patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; done; \
    cp /tmp/profile-source/opcua_aflnet.c /opt/aflnet/; \
    AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/opcua_aflnet.o /opt/aflnet/aflnet.o -o /opt/asyncua-bench/opcua-parser-test; \
    /opt/asyncua-bench/opcua-parser-test; \
    python3 -m venv /opt/asyncua-venv; \
    /opt/asyncua-venv/bin/pip install --no-cache-dir /tmp/asyncua-source; \
    cp /tmp/profile-source/asyncua_server.py /opt/asyncua-bench/; \
    cp /tmp/profile-source/SOURCE-README.md /opt/asyncua-bench/source/; \
    cp /tmp/profile-source/*.patch /tmp/profile-source/*.c /tmp/profile-source/*.tar.gz /tmp/profile-source/SHA256SUMS /opt/asyncua-bench/source/; \
    cp -a /tmp/profile-seeds/source-corpus/. /opt/asyncua-bench/seeds/source-corpus/; \
    /opt/asyncua-venv/bin/python -c 'import asyncua; assert asyncua.__version__ == "2.1.0"'; \
    /opt/asyncua-venv/bin/python -m compileall -q /opt/asyncua-venv/lib/python3.12/site-packages/asyncua /opt/asyncua-bench/asyncua_server.py; \
    /opt/asyncua-venv/bin/pip freeze | sort > /opt/asyncua-bench/python-packages.txt; \
    printf 'implementation=asyncua\nversion=2.1.0\nrelease_tag=v2.1.0\ntag_object=709d35b31e84d84673984225f2ea37c19735b1a4\ncommit=a5a3ce0f6c012e8b09d3e9a948e25a64b2e29b37\nsource_archive_sha256=259483c7919c01e02261e03956089750088af777607e607ea4f732e52980590e\ntarget=upstream asyncua OPC UA server with deterministic benchmark variable\nprotocol=OPC UA Binary over TCP; SecurityPolicy None only\nfuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732; UACP frame and MSG service response-state feedback\ncoverage=target source coverage is not claimed\n' > /opt/asyncua-bench/BUILD-LOCK.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/asyncua-bench/AFLNET-SHARED-LIBRARIES.txt; \
    ! grep -q 'not found' /opt/asyncua-bench/AFLNET-SHARED-LIBRARIES.txt

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1 PATH=/opt/asyncua-venv/bin:$PATH
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libcgraph6 libgvc6 python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/asyncua-bench /opt/aflnet /results && chown -R benchmark:benchmark /opt/asyncua-bench /opt/aflnet /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/opcua_aflnet.c /opt/aflnet/opcua_aflnet.c
COPY --from=build /opt/asyncua-venv /opt/asyncua-venv
COPY --from=build /opt/asyncua-bench/ /opt/asyncua-bench/
COPY source/ /opt/asyncua-bench/source/
COPY seeds/source-corpus/ /opt/asyncua-bench/seeds/source-corpus/
COPY Dockerfile README.md ACCEPTANCE.md requirements.txt make-seeds.py asyncua_server.py start-services.sh stop-services.sh reset-target.sh protocol_smoke.py replay_queue.py run.sh run_aflnet_timed.py /opt/asyncua-bench/
RUN set -eux; chmod 0755 /opt/asyncua-bench/*.sh /opt/asyncua-bench/*.py; python3 -m py_compile /opt/asyncua-bench/*.py; /opt/asyncua-bench/opcua-parser-test; /opt/asyncua-venv/bin/python -c 'import asyncua; print(asyncua.__version__)'; ldd /opt/aflnet/afl-fuzz | tee /opt/asyncua-bench/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/asyncua-bench/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/asyncua-bench/runtime-packages.txt; chown -R benchmark:benchmark /opt/asyncua-bench /opt/asyncua-venv /opt/aflnet /results
USER 1001:1001
WORKDIR /opt/asyncua-bench
ENTRYPOINT []
