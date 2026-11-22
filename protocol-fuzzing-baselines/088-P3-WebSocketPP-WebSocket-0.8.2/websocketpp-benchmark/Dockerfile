FROM ubuntu:26.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential clang clang-tools libclang-rt-21-dev ca-certificates \
    libboost-dev python3 \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work/websocketpp-benchmark
COPY . .
CMD ["bash", "build.sh"]
