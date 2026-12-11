FROM dockerproxy.net/library/ubuntu@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /opt/tac-plus-ng-benchmark

# Use the Canonical-registered US country archive mirror for the 24.04 package
# index; keep security.ubuntu.com as the security pocket source.
RUN sed -i 's|archive.ubuntu.com/ubuntu|us.archive.ubuntu.com/ubuntu|g' /etc/apt/sources.list.d/ubuntu.sources \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=1 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 update \
    && apt-get -o Acquire::ForceIPv4=true -o Acquire::Retries=1 \
       -o Acquire::http::Timeout=30 -o Acquire::https::Timeout=30 \
       install -y --no-install-recommends \
       build-essential ca-certificates clang-18 libclang-rt-18-dev libcrypt-dev libpcre2-dev perl \
    && rm -rf /var/lib/apt/lists/*

COPY upstream/ /opt/tac-plus-ng-benchmark/upstream/
COPY fuzz/ /opt/tac-plus-ng-benchmark/fuzz/
COPY seeds/corpus/ /opt/tac-plus-ng-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/tac-plus-ng-benchmark/run-campaign.sh

RUN cd /opt/tac-plus-ng-benchmark/upstream \
    && ./configure --minimum tac_plus-ng \
    && make -C mavis token.h \
    && clang-18 -D_DEFAULT_SOURCE -DTACPLUS_FUZZ_VALIDATORS_ONLY -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
       -fno-sanitize-recover=all -ffunction-sections -fdata-sections \
       -I. -Itac_plus-ng -Ifuzz \
       ../fuzz/tac_plus_ng_packet_harness.c ../fuzz/tac_plus_ng_libfuzzer.c \
       -Wl,--gc-sections -o /opt/tac-plus-ng-benchmark/tac_plus_ng_fuzz \
    && clang-18 -D_DEFAULT_SOURCE -DTACPLUS_FUZZ_VALIDATORS_ONLY -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
       -fno-sanitize-recover=all -ffunction-sections -fdata-sections \
       -I. -Itac_plus-ng -Ifuzz \
       ../fuzz/tac_plus_ng_packet_harness.c ../fuzz/tac_plus_ng_replay.c \
       -Wl,--gc-sections -o /opt/tac-plus-ng-benchmark/tac_plus_ng_replay \
    && clang-18 --version > /opt/tac-plus-ng-benchmark/clang-version.txt \
    && dpkg-query -W > /opt/tac-plus-ng-benchmark/toolchain-lock.txt

ENTRYPOINT ["sh", "/opt/tac-plus-ng-benchmark/run-campaign.sh"]
