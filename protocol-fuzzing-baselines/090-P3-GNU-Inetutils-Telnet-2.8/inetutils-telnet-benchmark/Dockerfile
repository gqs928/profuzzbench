FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive AFL_PATH=/opt/aflnet AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
WORKDIR /work

RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf automake autopoint bison build-essential ca-certificates flex gettext \
    libcrypt-dev libgraphviz-dev libidn2-dev libncurses-dev libpam0g-dev libtool libtool-bin libwrap0-dev \
    make patch pkg-config python3 texinfo xz-utils zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*

COPY source/inetutils-2.8.tar.gz source/inetutils-2.8.tar.gz.sig source/SOURCE-SHA256SUMS /work/source/
COPY source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz source/aflnet-telnet.patch source/AFLNET-SHA256SUMS /work/source/
COPY seeds/ /work/seeds/
COPY tests/ /work/tests/
COPY telnet.dict Dockerfile login-stub.sh inetd.conf smoke.py run.sh replay.py /work/

RUN set -eux; \
    (cd /work/source && sha256sum -c SOURCE-SHA256SUMS && sha256sum -c AFLNET-SHA256SUMS); \
    mkdir -p /opt/aflnet /opt/inetutils /src/inetutils /work/build-evidence /work/results /work/tftp-root; \
    tar -xzf /work/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C /opt/aflnet; \
    sed -i 's/\r$//' /opt/aflnet/Makefile /opt/aflnet/aflnet.h /opt/aflnet/aflnet.c /opt/aflnet/afl-fuzz.c; \
    patch -d /opt/aflnet -p1 < /work/source/aflnet-telnet.patch; \
    AFL_NO_X86=1 CFLAGS='-O3 -funroll-loops -Wall -D_GNU_SOURCE -g -Wno-pointer-sign -Wno-unused-result' \
      make -C /opt/aflnet -j2 afl-fuzz afl-gcc afl-showmap afl-as; \
    gcc -O1 -Wall -Wextra -Wno-unused-parameter -ffunction-sections -fdata-sections \
      -I/opt/aflnet /work/tests/aflnet-telnet-test.c /opt/aflnet/aflnet.c \
      -Wl,--gc-sections -o /tmp/aflnet-telnet-test; \
    timeout 5 /tmp/aflnet-telnet-test > /work/build-evidence/telnet-parser-tests.txt; \
    tar -xzf /work/source/inetutils-2.8.tar.gz --strip-components=1 -C /src/inetutils; \
    cd /src/inetutils; \
    CC=/opt/aflnet/afl-gcc CFLAGS='-O1 -g -fno-omit-frame-pointer' ./configure \
      --disable-clients --enable-inetd --enable-telnetd --disable-nls; \
    make -j2 -C lib; \
    make -j2 -C libinetutils; \
    make -j2 -C libtelnet; \
    make -j2 -C src inetd; \
    make -j2 -C telnetd telnetd; \
    install -m 0755 /src/inetutils/src/inetd /opt/inetutils/inetd; \
    install -m 0755 /src/inetutils/telnetd/telnetd /opt/inetutils/telnetd; \
    printf 'target=GNU Inetutils Telnet server (telnetd)\nversion=2.8\n' > /work/build-evidence/build-lock.txt; \
    printf 'release_archive=inetutils-2.8.tar.gz\n' >> /work/build-evidence/build-lock.txt; \
    printf 'source_sha256=%s\n' "$(sha256sum /work/source/inetutils-2.8.tar.gz | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'aflnet_commit=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n' >> /work/build-evidence/build-lock.txt; \
    printf 'telnet_parser_patch_sha256=%s\n' "$(sha256sum /work/source/aflnet-telnet.patch | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'inetd_binary_sha256=%s\n' "$(sha256sum /opt/inetutils/inetd | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'telnetd_binary_sha256=%s\n' "$(sha256sum /opt/inetutils/telnetd | cut -d' ' -f1)" >> /work/build-evidence/build-lock.txt; \
    printf 'compiler=%s\n' "$(gcc --version | head -1)" >> /work/build-evidence/build-lock.txt; \
    printf 'base_image=ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852\n' >> /work/build-evidence/build-lock.txt; \
    chmod +x /work/run.sh /work/replay.py /work/smoke.py /work/login-stub.sh

ENTRYPOINT ["/bin/bash"]
