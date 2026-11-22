FROM ubuntu:26.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential clang clang-tools libclang-rt-21-dev cmake ca-certificates \
    pkg-config libssl-dev libcap-dev libuv1-dev libevent-dev libpcre2-dev \
    patch python3 \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work/libwebsockets-benchmark
COPY . .
CMD ["bash", "build.sh"]
