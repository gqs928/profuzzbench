FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive AFL_PATH=/opt/aflnet AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 TFTP_IMPL=dnsmasq
WORKDIR /work

RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf automake bison build-essential ca-certificates flex gettext \
    graphviz libcap-dev libgraphviz-dev libtool make patch pkg-config python3 xz-utils \
    && rm -rf /var/lib/apt/lists/*

COPY source/ /work/source/
COPY seeds/ /work/seeds/
COPY tests/ /work/tests/
COPY tftp-root/ /work/tftp-root/
COPY Dockerfile run.sh smoke.py replay.py tftp.dict /work/

RUN set -eux; \
    cd /work/source; sha256sum -c SOURCE-SHA256SUMS; sha256sum -c AFLNET-SHA256SUMS; \
    mkdir -p /opt/aflnet /opt/dnsmasq/sbin /src/dnsmasq /work/build-evidence /work/results; \
    tar -xzf /work/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/aflnet.c /opt/aflnet/afl-fuzz.c; \
    patch --dry-run -d /opt/aflnet -p1 < /work/source/aflnet-tftp-udp.patch; \
    patch -d /opt/aflnet -p1 < /work/source/aflnet-tftp-udp.patch; \
    AFL_NO_X86=1 CFLAGS='-O3 -funroll-loops -Wall -D_GNU_SOURCE -g -Wno-pointer-sign -Wno-unused-result' \
      make -C /opt/aflnet -j2 afl-fuzz afl-gcc afl-showmap afl-as; \
    gcc -O1 -Wall -Wextra -ffunction-sections -fdata-sections -I/opt/aflnet \
      /work/tests/aflnet-tftp-test.c /opt/aflnet/aflnet.c -Wl,--gc-sections \
      -o /tmp/aflnet-tftp-test; timeout 5 /tmp/aflnet-tftp-test > /work/build-evidence/tftp-parser-tests.txt; \
    tar -xJf /work/source/dnsmasq-2.93.tar.xz --strip-components=1 -C /src/dnsmasq; \
    make -C /src/dnsmasq -j2 CC=/opt/aflnet/afl-gcc \
      CFLAGS='-O1 -g -fno-omit-frame-pointer -Wall -W' COPTS=''; \
    install -m 0755 /src/dnsmasq/src/dnsmasq /opt/dnsmasq/sbin/dnsmasq; \
    mkdir -p /work/results; \
    printf 'target=dnsmasq TFTP server\nversion=2.93\n' > /work/build-evidence/build-lock.txt; \
    printf 'source_sha256=%s\n' "$(sha256sum /work/source/dnsmasq-2.93.tar.xz | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n' >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_tftp_patch_sha256=%s\n' "$(sha256sum /work/source/aflnet-tftp-udp.patch | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'target_binary_sha256=%s\n' "$(sha256sum /opt/dnsmasq/sbin/dnsmasq | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'scope=TFTP UDP/69; --tftp-single-port keeps replies on the well-known port for one-datagram inputs\n' >> /work/build-evidence/build-lock.txt; \
    printf 'run_script_sha256=%s\n' "$(sha256sum /work/run.sh | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'smoke_script_sha256=%s\n' "$(sha256sum /work/smoke.py | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'replay_script_sha256=%s\n' "$(sha256sum /work/replay.py | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'seed_manifest_sha256=%s\n' "$(sha256sum /work/seeds/SHA256SUMS | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'base_image=ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852\n' >> /work/build-evidence/build-lock.txt; \
    (cd /work/seeds && sha256sum -c SHA256SUMS); \
    chmod +x /work/run.sh /work/smoke.py /work/replay.py

ENTRYPOINT ["/bin/bash"]
