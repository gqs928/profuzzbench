FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ARG QPID_VERSION=0.41.1
ARG QPID_SHA512=54183e2ccd341d5c3983756a52b9a2e2e1f4d7606de113312bdf6ead93ec27acfaeb866b30c3070c789de9078e6deeb2b126caab38780e0829b0e74c6bdf773f
ARG BUILD_JOBS=2
RUN apt-get update && apt-get install -y --no-install-recommends build-essential ca-certificates clang cmake curl libssl-dev libsasl2-dev pkg-config python3 python3-dev uuid-dev && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/qpid-proton /opt/qpid-benchmark /results && chown -R 1000:1000 /opt/qpid-benchmark /results
COPY make-seeds.py README.md replay.py run.sh /opt/qpid-benchmark/
COPY seeds/ /opt/qpid-benchmark/seeds/
RUN chmod 0755 /opt/qpid-benchmark/run.sh /opt/qpid-benchmark/replay.py /opt/qpid-benchmark/make-seeds.py
WORKDIR /tmp/qpid-src
RUN curl -fsSLo qpid-proton-${QPID_VERSION}.tar.gz https://archive.apache.org/dist/qpid/proton/${QPID_VERSION}/qpid-proton-${QPID_VERSION}.tar.gz && echo "${QPID_SHA512}  qpid-proton-${QPID_VERSION}.tar.gz" | sha512sum -c - && tar -xzf qpid-proton-${QPID_VERSION}.tar.gz -C /opt/qpid-proton --strip-components=1 && mkdir -p /opt/qpid-benchmark/source && cp qpid-proton-${QPID_VERSION}.tar.gz /opt/qpid-benchmark/source/ && printf '%s  %s\n' "${QPID_SHA512}" "qpid-proton-${QPID_VERSION}.tar.gz" > /opt/qpid-benchmark/source/SHA512SUMS
RUN apt-get update && apt-get install -y --no-install-recommends libclang-rt-18-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /opt/qpid-proton
RUN CC=clang CXX=clang++ cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_C_FLAGS='-O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' -DCMAKE_CXX_FLAGS='-O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' -DCMAKE_EXE_LINKER_FLAGS='-fsanitize=address' -DCMAKE_C_COMPILER_AR=/usr/bin/ar -DCMAKE_C_COMPILER_RANLIB=/usr/bin/ranlib -DCMAKE_CXX_COMPILER_AR=/usr/bin/ar -DCMAKE_CXX_COMPILER_RANLIB=/usr/bin/ranlib -DBUILD_TESTING=ON -DBUILD_STATIC_LIBS=ON -DBUILD_TOOLS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_BINDINGS= -DENABLE_FUZZ_TESTING=ON -DFUZZ_REGRESSION_TESTS=OFF -DFUZZER=AFL -DENABLE_WARNING_ERROR=OFF
RUN cmake --build build --target fuzz-connection-driver -j${BUILD_JOBS} && install -D -m 0755 build/c/tests/fuzz/fuzz-connection-driver /opt/qpid-benchmark/fuzz-connection-driver && test -s /opt/qpid-benchmark/seeds/SHA256SUMS && printf 'implementation=Apache Qpid Proton C\nversion=0.41.1\nsource_commit=7e7955fce49282e050c786a8e33c2c394c92c67c\nsource_sha512=54183e2ccd341d5c3983756a52b9a2e2e1f4d7606de113312bdf6ead93ec27acfaeb866b30c3070c789de9078e6deeb2b126caab38780e0829b0e74c6bdf773f\nfuzz_target=c/tests/fuzz/fuzz-connection-driver.c (upstream)\nfuzz_engine=LLVM libFuzzer, clang %s\nfuzz_flags=-fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer\nbuild_flags=-DBUILD_TESTING=ON -DBUILD_STATIC_LIBS=ON -DENABLE_FUZZ_TESTING=ON -DFUZZER=AFL -DFUZZ_REGRESSION_TESTS=OFF\ntarget_binary_sha256=%s\nseed_manifest_sha256=%s\n' "$(clang --version | head -1)" "$(sha256sum /opt/qpid-benchmark/fuzz-connection-driver | cut -d' ' -f1)" "$(sha256sum /opt/qpid-benchmark/seeds/SHA256SUMS | cut -d' ' -f1)" > /opt/qpid-benchmark/BUILD-LOCK.txt
RUN dpkg-query -W -f='%{Package}=%{Version}\n' | sort > /opt/qpid-benchmark/BUILD-PACKAGES.txt && grep -E '^(BUILD_TESTING|BUILD_STATIC_LIBS|ENABLE_FUZZ_TESTING|FUZZER|FUZZ_REGRESSION_TESTS|CMAKE_BUILD_TYPE|CMAKE_C_COMPILER:|CMAKE_CXX_COMPILER:)' build/CMakeCache.txt > /opt/qpid-benchmark/CMAKE-CONFIG.txt
USER 1000:1000
WORKDIR /opt/qpid-benchmark
ENTRYPOINT ["/opt/qpid-benchmark/run.sh"]
