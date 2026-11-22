FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ENV DEBIAN_FRONTEND=noninteractive AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_NO_UI=1
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends afl++ binutils ca-certificates libboost-context1.83.0 libboost-system1.83.0 libssl3t64 libunwind8 liburing2 python3 && rm -rf /var/lib/apt/lists/* && useradd --uid 1001 --create-home --shell /bin/bash benchmark && mkdir -p /opt/dragonfly/profile /results && chown -R benchmark:benchmark /opt/dragonfly /results
COPY target/dragonfly /opt/dragonfly/dragonfly
COPY target/SHA256SUMS /opt/dragonfly/target-SHA256SUMS
COPY source/ /opt/dragonfly/source/
COPY reference/ /opt/dragonfly/reference/
COPY BUILD-LOCK.txt BUILD-SHA256SUMS SHARED-LIBRARIES.txt SUBMODULES.txt /opt/dragonfly/
COPY Dockerfile /opt/dragonfly/Dockerfile
COPY make-seeds.py run.sh replay.py protocol_smoke.py build-smoke-target.py README.md ACCEPTANCE.md /opt/dragonfly/profile/
COPY seeds/ /opt/dragonfly/profile/seeds/
RUN set -eux; cd /opt/dragonfly; sha256sum -c target-SHA256SUMS; (cd source && sha256sum -c SHA256SUMS); grep -Fq 'commit=1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85' BUILD-LOCK.txt; strings dragonfly > /tmp/dragonfly.strings; grep -qx 'df-v2.1' /tmp/dragonfly.strings; ln -s dragonfly dragonfly-smoke; ldd dragonfly | tee /opt/dragonfly/RUNTIME-LDD.txt; cp /opt/dragonfly/RUNTIME-LDD.txt /opt/dragonfly/SMOKE-SHARED-LIBRARIES.txt; ! grep -q 'not found' /opt/dragonfly/RUNTIME-LDD.txt; dpkg-query -W -f='${binary:Package}=${Version}\n' | sort > /opt/dragonfly/RUNTIME-PACKAGES.txt; chmod 0755 /opt/dragonfly/profile/*.py /opt/dragonfly/profile/run.sh; (cd /opt/dragonfly/profile/seeds && sha256sum -c SHA256SUMS); chown -R benchmark:benchmark /opt/dragonfly /results
USER 1001:1001
WORKDIR /opt/dragonfly/profile
ENTRYPOINT ["/opt/dragonfly/profile/run.sh"]
