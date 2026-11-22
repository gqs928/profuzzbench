FROM ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential ca-certificates clang cmake libclang-rt-18-dev ninja-build \
    python3 unzip \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /opt/profile
COPY . /opt/profile
RUN cd /opt/profile/source/dependencies && sha1sum -c SHA1SUMS
RUN mkdir -p /opt/upstream /opt/deps/asio /opt/deps/ser4cpp /opt/deps/exe4cpp \
    && tar -xzf /opt/profile/source/opendnp3-3.1.2.tar.gz -C /opt/upstream --strip-components=1 \
    && unzip -q /opt/profile/source/dependencies/asio-1.16.0.zip -d /opt/deps/asio \
    && unzip -q /opt/profile/source/dependencies/ser4cpp-3c449734.zip -d /opt/deps/ser4cpp \
    && unzip -q /opt/profile/source/dependencies/exe4cpp-fb878a4d.zip -d /opt/deps/exe4cpp \
    && ln -s /opt/deps/asio/asio-asio-1-16-0 /opt/deps/asio/asio \
    && ln -s /opt/deps/ser4cpp/ser4cpp-3c449734dc530a8f465eb0982de29165cc4e23d5 /opt/deps/ser4cpp/src-parent \
    && ln -s /opt/deps/exe4cpp/exe4cpp-fb878a4de598ba9d6e4338afebf83f96e03af1b8 /opt/deps/exe4cpp/src-parent \
    && mv /opt/deps/ser4cpp/src-parent /opt/deps/ser4cpp/checkout \
    && mv /opt/deps/exe4cpp/src-parent /opt/deps/exe4cpp/checkout \
    && ln -s /opt/deps/ser4cpp/checkout/src /opt/deps/ser4cpp/src \
    && ln -s /opt/deps/exe4cpp/checkout/src /opt/deps/exe4cpp/src

ENV CC=clang CXX=clang++
RUN cmake -S /opt/profile -B /opt/build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    && cmake --build /opt/build --target fuzzoutstation --parallel 2 \
    && install -m 0755 /opt/build/fuzzoutstation /usr/local/bin/fuzzoutstation

ENTRYPOINT ["/opt/profile/run-in-container.sh"]
