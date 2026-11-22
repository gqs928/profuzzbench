FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852 AS build
ARG DEBIAN_FRONTEND=noninteractive
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends autoconf automake build-essential ca-certificates libgraphviz-dev libtool make patch pkg-config python3 python3-dev python3-pip python3-venv && rm -rf /var/lib/apt/lists/*
COPY source/ /tmp/profile-source/
COPY seeds/source-corpus/ /tmp/profile-seeds/source-corpus/
COPY package.json package-lock.json /opt/node-opcua-bench/
RUN set -eux; cd /tmp/profile-source; sha256sum -c SHA256SUMS; sha256sum -c NODE-BINARY-SHA256.txt; cd /tmp/profile-seeds/source-corpus; sha256sum -c SHA256SUMS; mkdir -p /opt/aflnet /opt/node-opcua-bench/source /opt/node-opcua-bench/seeds/source-corpus /opt/node-v26.13.0; tar -xJf /tmp/profile-source/node-v26.13.0-linux-x64.tar.xz -C /opt/node-v26.13.0 --strip-components=1; tar -xzf /tmp/profile-source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/afl-fuzz.c /opt/aflnet/aflnet.c /opt/aflnet/afl-replay.c /opt/aflnet/aflnet-replay.c; for p in aflnet-cleanup-status.patch aflnet-dumb-terminate.patch aflnet-mutation-marker.patch aflnet-opcua.patch; do patch --batch --forward --fuzz=0 -p1 -d /opt/aflnet -i "/tmp/profile-source/$p"; done; cp /tmp/profile-source/opcua_aflnet.c /opt/aflnet/; AFL_NO_X86=1 make -C /opt/aflnet -j1 all afl-fuzz afl-replay aflnet-replay; cc -O2 -Wall -Wextra -Werror -I/opt/aflnet /tmp/profile-source/parser-test.c /opt/aflnet/opcua_aflnet.o /opt/aflnet/aflnet.o -o /opt/node-opcua-bench/opcua-parser-test; /opt/node-opcua-bench/opcua-parser-test; cd /opt/node-opcua-bench; export PATH=/opt/node-v26.13.0/bin:$PATH; npm ci --omit=dev --no-audit --no-fund; node -p 'process.version' > node-runtime-version.txt; npm --version > npm-runtime-version.txt; node -p "require('./node_modules/node-opcua/package.json').version" | grep -qx '2.187.3'; npm ls --omit=dev --all --json > npm-dependency-tree.json; cp /tmp/profile-source/SOURCE-README.md source/; cp /tmp/profile-source/*.patch /tmp/profile-source/*.c /tmp/profile-source/*.tar.gz /tmp/profile-source/*.txt /tmp/profile-source/SHA256SUMS source/; cp -a /tmp/profile-seeds/source-corpus/. seeds/source-corpus/; { printf 'implementation=node-opcua\nversion=2.187.3\nrelease_tag=v2.187.3\ntag_object=49e2e87f0d631dde365e879276eef019dc950805\ncommit=126ee937fe6d49403b6a5a8b84e01d5869be91ab\nsource_archive_sha256=ef6da99fcfe93cad7b1e517494815b2417837bf4339a78c3560de526540066e4\nnpm_package=node-opcua@2.187.3\n'; printf 'node='; node --version; printf 'npm='; npm --version; printf 'node_binary_sha256='; sha256sum /tmp/profile-source/node-v26.13.0-linux-x64.tar.xz | cut -d' ' -f1; } > BUILD-LOCK.txt; ldd /opt/aflnet/afl-fuzz > AFLNET-SHARED-LIBRARIES.txt; ! grep -q 'not found' AFLNET-SHARED-LIBRARIES.txt

FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1 AFL_NO_FORKSRV=1 PATH=/usr/local/bin:$PATH
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates libatomic1 libcgraph6 libgvc6 python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/node-opcua-bench /opt/aflnet /results && chown -R benchmark:benchmark /opt/node-opcua-bench /opt/aflnet /results
COPY --from=build /opt/aflnet/afl-fuzz /opt/aflnet/afl-fuzz
COPY --from=build /opt/aflnet/afl-replay /opt/aflnet/afl-replay
COPY --from=build /opt/aflnet/aflnet-replay /opt/aflnet/aflnet-replay
COPY --from=build /opt/aflnet/opcua_aflnet.c /opt/aflnet/opcua_aflnet.c
COPY --from=build /opt/node-v26.13.0/bin/node /usr/local/bin/node
COPY --from=build /opt/node-opcua-bench/node_modules /opt/node-opcua-bench/node_modules
COPY --from=build /opt/node-opcua-bench/package.json /opt/node-opcua-bench/package-lock.json /opt/node-opcua-bench/npm-dependency-tree.json /opt/node-opcua-bench/BUILD-LOCK.txt /opt/node-opcua-bench/node-runtime-version.txt /opt/node-opcua-bench/npm-runtime-version.txt /opt/node-opcua-bench/AFLNET-SHARED-LIBRARIES.txt /opt/node-opcua-bench/
COPY --from=build /opt/node-opcua-bench/opcua-parser-test /opt/node-opcua-bench/opcua-parser-test
COPY source/ /opt/node-opcua-bench/source/
COPY seeds/source-corpus/ /opt/node-opcua-bench/seeds/source-corpus/
COPY Dockerfile README.md ACCEPTANCE.md make-seeds.py validate_replay.py server.mjs protocol_smoke.mjs start-services.sh stop-services.sh reset-target.sh replay_queue.py run.sh run_aflnet_timed.py package.json package-lock.json /opt/node-opcua-bench/
RUN set -eux; chmod 0755 /opt/node-opcua-bench/*.sh /opt/node-opcua-bench/*.py /opt/node-opcua-bench/*.mjs; python3 -m py_compile /opt/node-opcua-bench/*.py; node --check /opt/node-opcua-bench/server.mjs; node --check /opt/node-opcua-bench/protocol_smoke.mjs; /opt/node-opcua-bench/opcua-parser-test; node -p "require('/opt/node-opcua-bench/node_modules/node-opcua/package.json').version" | grep -qx '2.187.3'; ldd /usr/local/bin/node | tee /opt/node-opcua-bench/runtime-node-ldd.txt; ! grep -q 'not found' /opt/node-opcua-bench/runtime-node-ldd.txt; ldd /opt/aflnet/afl-fuzz | tee /opt/node-opcua-bench/runtime-aflnet-ldd.txt; ! grep -q 'not found' /opt/node-opcua-bench/runtime-aflnet-ldd.txt; dpkg-query -W -f='${binary:Package}=${Version}\\n' | sort > /opt/node-opcua-bench/runtime-packages.txt; chown -R benchmark:benchmark /opt/node-opcua-bench /opt/aflnet /results
USER 1001:1001
WORKDIR /opt/node-opcua-bench
ENTRYPOINT []
