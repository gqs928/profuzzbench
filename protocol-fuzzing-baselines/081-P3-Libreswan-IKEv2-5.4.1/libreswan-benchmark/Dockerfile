FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
ARG UBUNTU_MIRROR=http://archive.ubuntu.com/ubuntu
RUN sed -i "s|http://archive.ubuntu.com/ubuntu|${UBUNTU_MIRROR}|g; s|http://security.ubuntu.com/ubuntu|${UBUNTU_MIRROR}|g" /etc/apt/sources.list.d/ubuntu.sources && \
    apt-get update && apt-get install -y --no-install-recommends \
    build-essential bison ca-certificates flex libcap-ng-dev libcurl4-openssl-dev \
    libevent-dev libldns-dev libnss3-dev libnss3-tools libpam0g-dev \
    libseccomp-dev libsystemd-dev libunbound-dev pkg-config python3 iproute2 xmlto \
    && rm -rf /var/lib/apt/lists/*

COPY source/libreswan-5.4.1.tar.gz /tmp/libreswan-5.4.1.tar.gz
RUN mkdir -p /opt/src && tar -xzf /tmp/libreswan-5.4.1.tar.gz -C /opt/src \
    && rm /tmp/libreswan-5.4.1.tar.gz \
    && make -C /opt/src/libreswan-5.4.1 -j2 INITSYSTEM= \
    && make -C /opt/src/libreswan-5.4.1 install INITSYSTEM= \
    && mkdir -p /etc/ipsec.d /run/pluto /opt/benchmark \
    && ipsec initnss

COPY source/libreswan-5.4.1/testing/pluto/fuzzer-ikev2-01/ipsec.conf /etc/ipsec.conf
COPY runner/ /opt/benchmark/runner/
COPY seeds/ /opt/benchmark/seeds/
RUN touch /etc/ipsec.secrets && chmod 0644 /opt/benchmark/runner/*.py /opt/benchmark/runner/*.sh

WORKDIR /opt/benchmark
CMD ["bash", "/opt/benchmark/runner/run-ikev2.sh", "preflight"]
