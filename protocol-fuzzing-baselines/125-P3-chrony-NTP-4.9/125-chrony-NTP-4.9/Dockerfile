FROM dockerproxy.net/library/ubuntu@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /opt/chrony-benchmark

# Use Canonical's registered US country archive mirror and retain the official
# Ubuntu security pocket. Bound retries and waits to keep unattended builds finite.
RUN sed -i 's|archive.ubuntu.com/ubuntu|us.archive.ubuntu.com/ubuntu|g' /etc/apt/sources.list.d/ubuntu.sources \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=1 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 update \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=1 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 \
       install -y --no-install-recommends \
       build-essential ca-certificates clang-18 libclang-rt-18-dev \
       libcrypt-dev libpcre2-dev perl \
    && rm -rf /var/lib/apt/lists/*

COPY source/chrony-4.9/ /opt/chrony-benchmark/upstream/
COPY fuzz/ /opt/chrony-benchmark/fuzz/
COPY seeds/corpus/ /opt/chrony-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/chrony-benchmark/run-campaign.sh

RUN cd /opt/chrony-benchmark/upstream \
    && ./configure --disable-readline --without-editline \
       --without-nettle --without-gnutls --without-nss --without-tomcrypt \
       --disable-nts --disable-cmdmon --disable-refclock \
       --disable-timestamping --without-libcap --without-seccomp \
    && cd /opt/chrony-benchmark \
       && clang-18 -O1 -g -fno-omit-frame-pointer \
       -fsanitize=fuzzer,address,undefined -fno-sanitize-recover=all \
       -ffunction-sections -fdata-sections -Iupstream \
       fuzz/chrony_ntp_packet_harness.c fuzz/chrony_ntp_packet_fuzzer.c upstream/ntp_ext.c \
       -Wl,--gc-sections -o /opt/chrony-benchmark/chrony_ntp_packet_fuzz \
    && clang-18 -O1 -g -fno-omit-frame-pointer \
       -fsanitize=address,undefined -fno-sanitize-recover=all \
       -ffunction-sections -fdata-sections -Iupstream \
       fuzz/chrony_ntp_packet_harness.c fuzz/chrony_ntp_packet_replay.c upstream/ntp_ext.c \
       -Wl,--gc-sections -o /opt/chrony-benchmark/chrony_ntp_packet_replay \
    && clang-18 --version > /opt/chrony-benchmark/clang-version.txt \
    && dpkg-query -W > /opt/chrony-benchmark/toolchain-lock.txt

ENTRYPOINT ["sh", "/opt/chrony-benchmark/run-campaign.sh"]
