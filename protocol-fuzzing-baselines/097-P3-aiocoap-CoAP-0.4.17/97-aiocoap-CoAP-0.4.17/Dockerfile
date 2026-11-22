FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ARG AIOCOAP_VERSION=0.4.17
ARG AIOCOAP_SDIST_SHA256=464c8d2b85ec1ef435dabeaa3fb6c8256b40fadfe6ce4ca83b93acb8d555f436
ARG AIOCOAP_WHEEL_SHA256=9f8f5f09e8f2666b635d7f9c45db5d1d0e38d41479b2d83878678a9cdb5a8f3c
ARG ATHERIS_VERSION=3.1.0
ARG ATHERIS_CP312_WHEEL_SHA256=ec5e11f21a4c197fe91f7aea2b2de88e623c73a21fc07b105ac6329a1588457b
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates python3 python3-pip python3.12-venv && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/aiocoap-benchmark/source /opt/aiocoap-benchmark/wheels /results && \
    chown -R 1000:1000 /opt/aiocoap-benchmark /results && python3 -m venv /opt/aiocoap-venv

# Keep downloaded, hash-locked dependencies in layers independent of profile edits.
RUN python3 -m pip download --no-deps --only-binary=:all: --dest /opt/aiocoap-benchmark/wheels \
      "aiocoap==${AIOCOAP_VERSION}" "atheris==${ATHERIS_VERSION}" && \
    cd /opt/aiocoap-benchmark/wheels && \
    echo "${AIOCOAP_WHEEL_SHA256}  aiocoap-${AIOCOAP_VERSION}-py3-none-any.whl" | sha256sum -c - && \
    echo "${ATHERIS_CP312_WHEEL_SHA256}  atheris-${ATHERIS_VERSION}-cp312-cp312-manylinux2014_x86_64.manylinux_2_17_x86_64.whl" | sha256sum -c - && \
    /opt/aiocoap-venv/bin/pip install --no-index --no-deps /opt/aiocoap-benchmark/wheels/*.whl
RUN python3 -m pip download --no-deps --no-binary=:all: --dest /opt/aiocoap-benchmark/source \
      "aiocoap==${AIOCOAP_VERSION}" && \
    cd /opt/aiocoap-benchmark/source && \
    echo "${AIOCOAP_SDIST_SHA256}  aiocoap-${AIOCOAP_VERSION}.tar.gz" | sha256sum -c - && \
    printf '%s  %s\n' "${AIOCOAP_SDIST_SHA256}" "aiocoap-${AIOCOAP_VERSION}.tar.gz" > SHA256SUMS

COPY Dockerfile README.md make-seeds.py replay.py fuzz_target.py run.sh /opt/aiocoap-benchmark/
COPY seeds/ /opt/aiocoap-benchmark/seeds/
RUN chmod 0755 /opt/aiocoap-benchmark/make-seeds.py /opt/aiocoap-benchmark/replay.py /opt/aiocoap-benchmark/run.sh && \
    test -s /opt/aiocoap-benchmark/seeds/SHA256SUMS && \
    /opt/aiocoap-venv/bin/pip freeze | sort > /opt/aiocoap-benchmark/PYTHON-PACKAGES.txt && \
    printf 'implementation=aiocoap Python CoAP library\nversion=%s\nsource=PyPI aiocoap-%s.tar.gz\nsource_sha256=%s\nfuzz_target=aiocoap.message.Message.decode(bytes)\nfuzz_engine=Atheris %s (libFuzzer backend)\nfuzz_flags=Python bytecode coverage; no network\nsource_scope=CoAP datagram message parsing through the upstream Message.decode API\nreplay=single interpreter with per-input exception and timeout records\n' \
      "${AIOCOAP_VERSION}" "${AIOCOAP_VERSION}" "${AIOCOAP_SDIST_SHA256}" "${ATHERIS_VERSION}" > /opt/aiocoap-benchmark/BUILD-LOCK.txt && \
    sha256sum /opt/aiocoap-venv/bin/python /opt/aiocoap-benchmark/fuzz_target.py \
      /opt/aiocoap-benchmark/replay.py /opt/aiocoap-benchmark/run.sh \
      /opt/aiocoap-benchmark/Dockerfile /opt/aiocoap-benchmark/seeds/SHA256SUMS \
      > /opt/aiocoap-benchmark/BUILD-SHA256SUMS && \
    (cd /opt/aiocoap-benchmark/source && sha256sum -c SHA256SUMS)
USER 1000:1000
WORKDIR /opt/aiocoap-benchmark
ENTRYPOINT ["/opt/aiocoap-benchmark/run.sh"]
