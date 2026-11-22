FROM ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates clang cmake libclang-rt-18-dev make python3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /opt/profile
COPY . /opt/profile
RUN cd /opt/profile/source && sha256sum -c SHA256SUMS \
    && mkdir -p /opt/upstream \
    && tar -xzf /opt/profile/source/lib60870-2.4.1.tar.gz \
       -C /opt/upstream --strip-components=1 \
    && test -f /opt/upstream/lib60870-C/CMakeLists.txt

ENV CC=clang
RUN cmake -S /opt/profile -B /opt/build -DCMAKE_BUILD_TYPE=RelWithDebInfo \
      -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF \
    && cmake --build /opt/build --target fuzz_asdu --parallel 2 \
    && install -m 0755 /opt/build/fuzz_asdu /usr/local/bin/fuzz_asdu

ENTRYPOINT ["/opt/profile/run-in-container.sh"]
