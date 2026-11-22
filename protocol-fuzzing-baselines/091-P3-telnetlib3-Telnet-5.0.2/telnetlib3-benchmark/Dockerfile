FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /work

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates python3 python3-dev python3-pip python3-venv \
    && rm -rf /var/lib/apt/lists/*

COPY source/ /work/source/
COPY seeds/ /work/seeds/
COPY tests/ /work/tests/
COPY run.sh /work/run.sh

RUN set -eux; \
    cd /work/source; sha256sum -c SOURCE-SHA256SUMS; \
    python3 -m venv /opt/venv; \
    /opt/venv/bin/pip install --no-index --no-deps \
      atheris-3.1.0-cp312-cp312-manylinux2014_x86_64.manylinux_2_17_x86_64.whl \
      wcwidth-0.6.0-py3-none-any.whl; \
    mkdir -p /opt/telnetlib3; \
    tar -xzf telnetlib3-5.0.2.tar.gz --strip-components=1 -C /opt/telnetlib3; \
    cd /work; \
    PYTHONPATH=/opt/telnetlib3 /opt/venv/bin/python -c \
      'import atheris,telnetlib3,wcwidth; print("atheris", atheris.__version__ if hasattr(atheris,"__version__") else "3.1.0"); print("telnetlib3",telnetlib3.__version__,telnetlib3.__file__); print("wcwidth",wcwidth.__version__)' \
      > /work/build-lock.txt; \
    printf 'python=%s\n' "$(/opt/venv/bin/python --version 2>&1)" >> /work/build-lock.txt; \
    printf 'source_sha256=%s\n' "$(sha256sum /work/source/telnetlib3-5.0.2.tar.gz | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'atheris_wheel_sha256=%s\n' "$(sha256sum /work/source/atheris-3.1.0-cp312-cp312-manylinux2014_x86_64.manylinux_2_17_x86_64.whl | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'wcwidth_wheel_sha256=%s\n' "$(sha256sum /work/source/wcwidth-0.6.0-py3-none-any.whl | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'run_script_sha256=%s\n' "$(sha256sum /work/run.sh | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'fuzz_target_sha256=%s\n' "$(sha256sum /work/tests/fuzz_target.py | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'smoke_script_sha256=%s\n' "$(sha256sum /work/tests/smoke.py | cut -d' ' -f1)" >> /work/build-lock.txt; \
    printf 'base_image=ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852\n' >> /work/build-lock.txt; \
    (cd /work/seeds && sha256sum -c SHA256SUMS); \
    chmod +x /work/run.sh /work/tests/fuzz_target.py /work/tests/make_seeds.py

ENTRYPOINT ["/bin/bash"]
