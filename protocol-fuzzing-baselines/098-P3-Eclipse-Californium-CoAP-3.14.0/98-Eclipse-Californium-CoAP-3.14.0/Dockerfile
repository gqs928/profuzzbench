FROM ubuntu:24.04@sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
ARG DEBIAN_FRONTEND=noninteractive
ARG CALIFORNIUM_VERSION=3.14.0
ARG JAZZER_RELEASE=0.30.0
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates curl default-jdk-headless maven && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/californium-benchmark/classes /opt/californium-benchmark/dependency /opt/californium-benchmark/source /opt/californium-benchmark/seeds /opt/jazzer /results && chown -R 1000:1000 /opt/californium-benchmark /opt/jazzer /results
COPY Dockerfile README.md pom.xml make-seeds.py replay.sh run.sh /opt/californium-benchmark/
COPY src/ /opt/californium-benchmark/src/
COPY seeds/ /opt/californium-benchmark/seeds/
RUN chmod 0755 /opt/californium-benchmark/make-seeds.py /opt/californium-benchmark/replay.sh /opt/californium-benchmark/run.sh && test -s /opt/californium-benchmark/seeds/SHA256SUMS
WORKDIR /opt/californium-benchmark
RUN curl -fsSLo source/californium-${CALIFORNIUM_VERSION}.tar.gz https://github.com/eclipse-californium/californium/archive/refs/tags/${CALIFORNIUM_VERSION}.tar.gz && \
    printf '%s  %s\n' "$(sha256sum source/californium-${CALIFORNIUM_VERSION}.tar.gz | cut -d' ' -f1)" "californium-${CALIFORNIUM_VERSION}.tar.gz" > source/SHA256SUMS && \
    curl -fsSLo /tmp/jazzer.tar.gz https://github.com/CodeIntelligenceTesting/jazzer/releases/download/v${JAZZER_RELEASE}/jazzer-linux-x86-64.tar.gz && \
    printf '%s  %s\n' "$(sha256sum /tmp/jazzer.tar.gz | cut -d' ' -f1)" "jazzer-linux-x86-64.tar.gz" > /opt/californium-benchmark/source/JAZZER-SHA256SUMS && \
    tar -xzf /tmp/jazzer.tar.gz -C /opt/jazzer && \
    chmod +x /opt/jazzer/jazzer && \
    mv /tmp/jazzer.tar.gz /opt/californium-benchmark/source/jazzer-linux-x86-64.tar.gz
RUN cd source && sha256sum -c SHA256SUMS && cd /opt/californium-benchmark && mvn -B -DskipTests dependency:copy-dependencies -DincludeScope=runtime -DoutputDirectory=/opt/californium-benchmark/dependency && \
    javac -encoding UTF-8 -cp '/opt/californium-benchmark/dependency/*' -d /opt/californium-benchmark/classes src/main/java/benchmark/CoapUdpFuzzTarget.java src/main/java/benchmark/ReplayMain.java && \
    printf 'implementation=Eclipse Californium\nversion=%s\nsource=official GitHub tag archive\nfuzz_target=UdpDataParser.parseMessage(byte[])\nfuzz_engine=Jazzer %s (libFuzzer backend)\nfuzz_flags=JVM bytecode coverage; no network\nsource_scope=CoAP UDP/datagram message parser; TCP/TLS parsing is out of scope\n' "${CALIFORNIUM_VERSION}" "${JAZZER_RELEASE}" > BUILD-LOCK.txt && \
    (cd dependency && sha256sum *.jar > SHA256SUMS) && \
    sha256sum dependency/californium-core-${CALIFORNIUM_VERSION}.jar classes/benchmark/CoapUdpFuzzTarget.class seeds/SHA256SUMS > BUILD-SHA256SUMS && \
    find dependency -maxdepth 1 -type f -name '*.jar' -printf '%f\n' | sort > DEPENDENCY-JARS.txt && \
    dpkg-query -W -f='${Package}=${Version}\n' | sort > BUILD-PACKAGES.txt && \
    javac -version > BUILD-JDK.txt && mvn -version > BUILD-MAVEN.txt
RUN env -u JAZZER_RELEASE -u JAZZER_VERSION /opt/jazzer/jazzer --version > BUILD-JAZZER.txt 2>&1
USER 1000:1000
WORKDIR /opt/californium-benchmark
ENTRYPOINT ["/opt/californium-benchmark/run.sh"]
