FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
ARG LIBMODBUS_REF=v3.2.0
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates curl git libgraphviz-dev libtool make pkg-config python3 python3-dev && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
COPY seeds/ /tmp/profile-source/seeds/
COPY make-seeds.py modbus_tk_server.py source/libmodbus_server.c /tmp/profile-source/
RUN set -eux; \
    cd /tmp/profile-source; sha256sum -c SHA256SUMS; \
    mkdir -p /opt/aflnet /opt/modbus/source /opt/modbus/seeds /opt/modbus/python /opt/libmodbus; \
    tar -xzf aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; \
    for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-modbus.patch aflnet-mutation-marker.patch; do patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; done; \
    cp /tmp/profile-source/modbus_aflnet.c /opt/aflnet/; \
    AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; \
    cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/modbus_aflnet.o /opt/aflnet/aflnet.o -o /opt/modbus/modbus-parser-test; \
    /opt/modbus/modbus-parser-test; \
    git clone --depth 1 --branch "${LIBMODBUS_REF}" https://github.com/stephane/libmodbus.git /tmp/libmodbus; \
    test "$(git -C /tmp/libmodbus describe --tags --exact-match HEAD)" = "${LIBMODBUS_REF}"; \
    git -C /tmp/libmodbus rev-parse HEAD > /tmp/libmodbus-commit.txt; \
    git -C /tmp/libmodbus archive --format=tar.gz --prefix="libmodbus-${LIBMODBUS_REF}/" HEAD > /opt/modbus/libmodbus-${LIBMODBUS_REF}.tar.gz; \
    sha256sum /opt/modbus/libmodbus-${LIBMODBUS_REF}.tar.gz > /opt/modbus/libmodbus-SOURCE-SHA256SUMS; \
    cd /tmp/libmodbus; ./autogen.sh; \
    CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined' ./configure --prefix=/opt/libmodbus --disable-shared --enable-static; \
    make -j1; timeout 600s make -j1 check; make install; \
    cc -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Wall -Wextra -Werror -I/opt/libmodbus/include /tmp/profile-source/libmodbus_server.c /opt/libmodbus/lib/libmodbus.a -lpthread -lm -o /opt/modbus/libmodbus-server; \
    /opt/modbus/libmodbus-server --version > /opt/modbus/libmodbus-version.txt; \
    curl -fsSL --retry 3 --retry-all-errors 'https://files.pythonhosted.org/packages/53/28/bdfb29ce9bec76015bf3d3ad6103324a0575843ee4b20663c53cc389c227/modbus_tk-1.1.5.tar.gz' -o /opt/modbus/modbus_tk-1.1.5.tar.gz; \
    echo '77a72a3ad9d5d32a1d2110bc04216680ca57d7522912e0f271e9bf5f1b701b36  /opt/modbus/modbus_tk-1.1.5.tar.gz' | sha256sum -c -; \
    mkdir -p /tmp/modbus-tk-dist; tar -xzf /opt/modbus/modbus_tk-1.1.5.tar.gz -C /tmp/modbus-tk-dist --strip-components=1; \
    grep -Fq 'Version: 1.1.5' /tmp/modbus-tk-dist/PKG-INFO; \
    cp -a /tmp/modbus-tk-dist/modbus_tk /opt/modbus/python/; \
    cp /tmp/profile-source/modbus_tk_server.py /opt/modbus/; \
    cp /tmp/profile-source/make-seeds.py /opt/modbus/; \
    PYTHONPATH=/opt/modbus/python python3 -m py_compile /opt/modbus/modbus_tk_server.py; \
    { printf 'implementation=libmodbus\nversion=%s\nrelease_tag=%s\ncommit=' "${LIBMODBUS_REF#v}" "${LIBMODBUS_REF}"; cat /tmp/libmodbus-commit.txt; \
      printf 'target=upstream libmodbus static library and the included single-client TCP server harness\n'; \
      printf 'build=Ubuntu 24.04; official autogen.sh/configure/make/check; CFLAGS=-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined\n'; \
      printf 'fuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732; custom MODBUS MBAP parser; black-box response-state feedback\n'; } > /opt/modbus/libmodbus-BUILD-LOCK.txt; \
    printf 'implementation=modbus-tk\nversion=1.1.5\nsource=official PyPI sdist\nsource_sha256=77a72a3ad9d5d32a1d2110bc04216680ca57d7522912e0f271e9bf5f1b701b36\ntarget=modbus-tk TcpServer and the included Modbus/TCP service harness\npython=' > /opt/modbus/modbus-tk-BUILD-LOCK.txt; \
    python3 --version >> /opt/modbus/modbus-tk-BUILD-LOCK.txt; \
    cp /tmp/profile-source/SOURCE-README.md /opt/modbus/source/; \
    cp /tmp/profile-source/*.patch /tmp/profile-source/*.c /tmp/profile-source/*.tar.gz /tmp/profile-source/SHA256SUMS /opt/modbus/source/; \
    cp /tmp/profile-source/libmodbus_server.c /opt/modbus/source/; \
    cp /tmp/profile-source/seeds/*.raw /opt/modbus/seeds/; cp /tmp/profile-source/seeds/SHA256SUMS /opt/modbus/seeds/; \
    ldd /opt/modbus/libmodbus-server > /opt/modbus/libmodbus-SHARED-LIBRARIES.txt; \
    ldd /opt/aflnet/afl-fuzz > /opt/modbus/AFLNET-SHARED-LIBRARIES.txt; \
    if grep -q 'not found' /opt/modbus/libmodbus-SHARED-LIBRARIES.txt /opt/modbus/AFLNET-SHARED-LIBRARIES.txt; then exit 1; fi

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1 PYTHONPATH=/opt/modbus/python
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libcgraph6 libasan8 libgvc6 libubsan1 python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/modbus /opt/aflnet /results && chown -R benchmark:benchmark /opt/modbus /opt/aflnet /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/modbus_aflnet.c /opt/aflnet/modbus_aflnet.c
COPY --from=build /opt/modbus/ /opt/modbus/
COPY source/ /opt/modbus/source/
COPY seeds/ /opt/modbus/seeds/
COPY Dockerfile README.md ACCEPTANCE.md requirements.txt make-seeds.py modbus_tk_server.py start-services.sh stop-services.sh reset-target.sh protocol_smoke.py replay_queue.py run.sh run_aflnet_timed.py /opt/modbus/
RUN set -eux; chmod 0755 /opt/modbus/*.sh /opt/modbus/*.py; python3 -m py_compile /opt/modbus/*.py; /opt/modbus/modbus-parser-test; /opt/modbus/libmodbus-server --version; PYTHONPATH=/opt/modbus/python python3 -c 'import modbus_tk; print("modbus-tk import OK")'; ldd /opt/modbus/libmodbus-server | tee /opt/modbus/runtime-libmodbus-ldd.txt; ldd /opt/aflnet/afl-fuzz | tee /opt/modbus/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/modbus/runtime-libmodbus-ldd.txt /opt/modbus/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/modbus/runtime-packages.txt; chown -R benchmark:benchmark /opt/modbus /opt/aflnet /results
USER 1001:1001
WORKDIR /opt/modbus
ENTRYPOINT []
