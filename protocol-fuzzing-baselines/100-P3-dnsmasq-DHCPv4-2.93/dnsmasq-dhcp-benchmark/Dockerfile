FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ENV DEBIAN_FRONTEND=noninteractive AFL_PATH=/opt/aflnet AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
WORKDIR /work
RUN apt-get -o Acquire::Retries=5 update && apt-get -o Acquire::Retries=5 install -y --no-install-recommends \
    autoconf automake bison build-essential ca-certificates flex gettext \
    graphviz libcap-dev libgraphviz-dev libtool make patch pkg-config python3 xz-utils \
    && rm -rf /var/lib/apt/lists/*
COPY source/ /work/source/
COPY seeds/ /work/seeds/
COPY tests/ /work/tests/
COPY Dockerfile README.md dhcp_codec.py make-seeds.py replay.py run.sh smoke.py /work/
RUN set -eux; \
    cd /work/source; sha256sum -c SOURCE-SHA256SUMS; sha256sum -c AFLNET-SHA256SUMS; \
    mkdir -p /opt/aflnet /opt/dnsmasq/sbin /src/dnsmasq /work/build-evidence /work/results; \
    tar -xzf aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/aflnet.c /opt/aflnet/afl-fuzz.c; \
    patch --dry-run -d /opt/aflnet -p1 < /work/source/aflnet-tftp-udp.patch; \
    patch -d /opt/aflnet -p1 < /work/source/aflnet-tftp-udp.patch; \
    patch --dry-run -d /opt/aflnet -p1 < /work/source/aflnet-dhcp-udp.patch; \
    patch -d /opt/aflnet -p1 < /work/source/aflnet-dhcp-udp.patch; \
    AFL_NO_X86=1 CFLAGS='-O3 -funroll-loops -Wall -D_GNU_SOURCE -g -Wno-pointer-sign -Wno-unused-result' \
      make -C /opt/aflnet -j2 afl-fuzz afl-gcc afl-showmap afl-as; \
    gcc -O1 -Wall -Wextra -ffunction-sections -fdata-sections -I/opt/aflnet \
      /work/tests/aflnet-dhcp-test.c /opt/aflnet/aflnet.c -Wl,--gc-sections \
      -o /tmp/aflnet-dhcp-test; timeout 5 /tmp/aflnet-dhcp-test > /work/build-evidence/dhcp-parser-tests.txt; \
    tar -xJf /work/source/dnsmasq-2.93.tar.xz --strip-components=1 -C /src/dnsmasq; \
    make -C /src/dnsmasq -j2 CC=/opt/aflnet/afl-gcc \
      CFLAGS='-O1 -g -fno-omit-frame-pointer -Wall -W' COPTS=''; \
    install -m 0755 /src/dnsmasq/src/dnsmasq /opt/dnsmasq/sbin/dnsmasq; \
    printf 'target=dnsmasq DHCPv4 server\nversion=2.93\n' > /work/build-evidence/build-lock.txt; \
    printf 'dnsmasq_source_sha256=%s\n' "$(sha256sum /work/source/dnsmasq-2.93.tar.xz | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n' >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_tftp_patch_sha256=%s\n' "$(sha256sum /work/source/aflnet-tftp-udp.patch | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_dhcp_patch_sha256=%s\n' "$(sha256sum /work/source/aflnet-dhcp-udp.patch | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'target_binary_sha256=%s\n' "$(sha256sum /opt/dnsmasq/sbin/dnsmasq | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'scope=DHCPv4 UDP/67; AFLNet client source port 68; one BOOTP datagram per testcase\n' >> /work/build-evidence/build-lock.txt; \
    sha256sum /opt/aflnet/afl-fuzz /opt/aflnet/afl-gcc /opt/dnsmasq/sbin/dnsmasq \
      /work/dhcp_codec.py /work/make-seeds.py /work/smoke.py /work/replay.py /work/run.sh \
      /work/seeds/SHA256SUMS > /work/build-evidence/BUILD-SHA256SUMS; \
    dpkg-query -W -f='${Package}=${Version}\n' | sort > /work/build-evidence/BUILD-PACKAGES.txt; \
    (cd /work/seeds && sha256sum -c SHA256SUMS); \
    chmod 0755 /work/run.sh /work/smoke.py /work/replay.py /work/make-seeds.py
ENTRYPOINT ["/bin/bash"]
