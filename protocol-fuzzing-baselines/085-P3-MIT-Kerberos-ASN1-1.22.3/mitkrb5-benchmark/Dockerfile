FROM ubuntu:26.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential clang clang-tools libclang-rt-21-dev cmake ca-certificates gnupg \
    bison flex pkg-config libssl-dev libdb-dev libkeyutils-dev \
    libldap2-dev libverto-dev libidn2-dev libcap-dev zlib1g-dev \
    libdeflate-dev libuv1-dev libevent-dev libpcre2-dev graphviz-dev \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work/mitkrb5-benchmark
COPY . .
CMD ["bash", "build.sh"]
