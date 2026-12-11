FROM dockerproxy.net/library/ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
ENV LD_LIBRARY_PATH=/usr/lib/llvm-18/lib/clang/18/lib/linux
WORKDIR /opt/open5gs-benchmark

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       bison build-essential ca-certificates clang-18 cmake flex git libbson-dev \
       libcurl4-gnutls-dev libgcrypt-dev libgnutls28-dev libidn11-dev \
       libmicrohttpd-dev libmongoc-dev libnghttp2-dev libssl-dev libsctp-dev \
       libclang-rt-18-dev libtalloc-dev libtins-dev libyaml-dev meson ninja-build pkg-config \
       python3 python3-pip python3-setuptools python3-wheel \
    && rm -rf /var/lib/apt/lists/*

COPY source/ /opt/open5gs-benchmark/source/
COPY seeds/corpus/ /opt/open5gs-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/open5gs-benchmark/run-campaign.sh

RUN cd /opt/open5gs-benchmark/source \
    && printf 'int main(void) { return 0; }\n' \
       | clang-18 -x c -fsanitize=address,undefined -o /tmp/sanitizer-probe - \
    && /tmp/sanitizer-probe \
    && rm -f /tmp/sanitizer-probe \
    && CC=clang-18 CXX=clang++-18 \
       CFLAGS='-Wno-error=compound-token-split-by-macro' \
       meson setup build --prefix=/opt/open5gs-benchmark/install \
          -Db_sanitize=address,undefined \
          -Db_lundef=false \
          -Dc_link_args=-shared-libasan \
          -Dfuzzing=true -Dlib_fuzzing_engine='-fsanitize=fuzzer,address,undefined' \
    && ninja -C build lib/diameter/s6a/open5gs_s6a_diameter_fuzz \
                       lib/diameter/s6a/open5gs_s6a_diameter_tcp_fuzz \
                       lib/diameter/s6a/open5gs_s6a_diameter_replay \
                       subprojects/freeDiameter/extensions/dict_rfc5777.fdx \
                       subprojects/freeDiameter/extensions/dict_mip6i.fdx \
                       subprojects/freeDiameter/extensions/dict_nasreq.fdx \
                       subprojects/freeDiameter/extensions/dict_dcca.fdx \
                       subprojects/freeDiameter/extensions/dict_dcca_3gpp/dict_dcca_3gpp.fdx \
    && printf '%s\n' \
       'Identity = "benchmark.open5gs.test";' \
       'Realm = "example.test";' \
       'No_SCTP;' \
       'Port = 0;' \
       'SecPort = 0;' \
       'LoadExtension = "/opt/open5gs-benchmark/source/build/subprojects/freeDiameter/extensions/dict_rfc5777.fdx";' \
       'LoadExtension = "/opt/open5gs-benchmark/source/build/subprojects/freeDiameter/extensions/dict_mip6i.fdx";' \
       'LoadExtension = "/opt/open5gs-benchmark/source/build/subprojects/freeDiameter/extensions/dict_nasreq.fdx";' \
       'LoadExtension = "/opt/open5gs-benchmark/source/build/subprojects/freeDiameter/extensions/dict_dcca.fdx";' \
       'LoadExtension = "/opt/open5gs-benchmark/source/build/subprojects/freeDiameter/extensions/dict_dcca_3gpp/dict_dcca_3gpp.fdx";' \
       > /opt/open5gs-benchmark/diameter-fuzz.conf \
    && clang-18 --version > /opt/open5gs-benchmark/clang-version.txt \
    && meson --version > /opt/open5gs-benchmark/meson-version.txt \
    && dpkg-query -W > /opt/open5gs-benchmark/toolchain-lock.txt

ENTRYPOINT ["/opt/open5gs-benchmark/run-campaign.sh"]
