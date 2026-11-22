FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates libgraphviz-dev libtool make patch pkg-config python3 python3-dev && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
COPY seeds/ /tmp/profile-seeds/
COPY pymodbus_server.py /tmp/profile-source/
RUN set -eux; \
    cd /tmp/profile-source; sha256sum -c SHA256SUMS; \
    mkdir -p /opt/aflnet /opt/pymodbus /opt/pymodbus-bench/source /opt/pymodbus-bench/seeds /tmp/pymodbus-source; \
    tar -xzf aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-modbus.patch aflnet-mutation-marker.patch; do patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; done; \
    cp /tmp/profile-source/modbus_aflnet.c /opt/aflnet/; \
    AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/modbus_aflnet.o /opt/aflnet/aflnet.o -o /opt/pymodbus-bench/modbus-parser-test; \
    /opt/pymodbus-bench/modbus-parser-test; \
    tar -xzf /tmp/profile-source/pymodbus-3.16.2.tar.gz -C /tmp/pymodbus-source --strip-components=1; \
    cp -a /tmp/pymodbus-source/pymodbus /opt/pymodbus/; \
    cp /tmp/profile-source/pymodbus_server.py /opt/pymodbus-bench/; \
    cp /tmp/profile-source/SOURCE-README.md /opt/pymodbus-bench/source/; \
    cp /tmp/profile-source/*.patch /tmp/profile-source/*.c /tmp/profile-source/*.tar.gz /tmp/profile-source/SHA256SUMS /opt/pymodbus-bench/source/; \
    cp /tmp/profile-seeds/*.raw /tmp/profile-seeds/SHA256SUMS /opt/pymodbus-bench/seeds/; \
    PYTHONPATH=/opt/pymodbus python3 -c 'import pymodbus; assert pymodbus.__version__ == "3.16.2"'; \
    python3 -m compileall -q /opt/pymodbus /opt/pymodbus-bench/pymodbus_server.py; \
    printf 'implementation=PyModbus\nversion=3.16.2\nrelease_tag=v3.16.2\ncommit=21842b1eb2d3d2790d55bfbb8862b1003697488a\nsource_archive_sha256=f624c9fc6d5a5ba63eb82bac2f8c7bb6049aa1ddd2b6c0a76d1c8c140ed5c97e\ntarget=upstream PyModbus asynchronous TCP server with deterministic SimDevice registers\nprotocol=Modbus/TCP; TCP only\nfuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732; black-box MBAP-framed response-state feedback\ncoverage=target source coverage is not claimed\n' > /opt/pymodbus-bench/BUILD-LOCK.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/pymodbus-bench/AFLNET-SHARED-LIBRARIES.txt; \
    ! grep -q 'not found' /opt/pymodbus-bench/AFLNET-SHARED-LIBRARIES.txt

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1 PYTHONPATH=/opt/pymodbus
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libcgraph6 libgvc6 python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/pymodbus /opt/pymodbus-bench /opt/aflnet /results && chown -R benchmark:benchmark /opt/pymodbus /opt/pymodbus-bench /opt/aflnet /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/modbus_aflnet.c /opt/aflnet/modbus_aflnet.c
COPY --from=build /opt/pymodbus/ /opt/pymodbus/
COPY --from=build /opt/pymodbus-bench/ /opt/pymodbus-bench/
COPY source/ /opt/pymodbus-bench/source/
COPY seeds/ /opt/pymodbus-bench/seeds/
COPY Dockerfile README.md ACCEPTANCE.md requirements.txt make-seeds.py pymodbus_server.py start-services.sh stop-services.sh reset-target.sh protocol_smoke.py replay_queue.py run.sh run_aflnet_timed.py /opt/pymodbus-bench/
RUN set -eux; chmod 0755 /opt/pymodbus-bench/*.sh /opt/pymodbus-bench/*.py; python3 -m py_compile /opt/pymodbus-bench/*.py; /opt/pymodbus-bench/modbus-parser-test; PYTHONPATH=/opt/pymodbus python3 -c 'import pymodbus; print(pymodbus.__version__)'; ldd /opt/aflnet/afl-fuzz | tee /opt/pymodbus-bench/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/pymodbus-bench/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/pymodbus-bench/runtime-packages.txt; chown -R benchmark:benchmark /opt/pymodbus /opt/pymodbus-bench /opt/aflnet /results
USER 1001:1001
WORKDIR /opt/pymodbus-bench
ENTRYPOINT []
