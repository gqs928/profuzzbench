FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates maven openjdk-17-jdk-headless unzip \
    && rm -rf /var/lib/apt/lists/*

ENV JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64
ENV PATH="${JAVA_HOME}/bin:${PATH}"
RUN java -version && javac -version && mvn -version

COPY source/kerby-all-2.1.2-source-release.zip /tmp/kerby-source.zip
COPY source/jazzer-linux-x86-64-v0.30.0.tar.gz /tmp/jazzer.tar.gz
RUN mkdir -p /opt/src /opt/benchmark/jazzer /opt/benchmark/classes \
    && unzip -q /tmp/kerby-source.zip -d /opt/src \
    && tar -xzf /tmp/jazzer.tar.gz -C /opt/benchmark/jazzer \
    && rm /tmp/kerby-source.zip /tmp/jazzer.tar.gz \
    && chmod +x /opt/benchmark/jazzer/jazzer

WORKDIR /opt/src/kerby-all-2.1.2
RUN mvn -B -Dmaven.wagon.http.retryHandler.count=5 -DskipTests \
       -pl kerby-kerb/kerb-server -am \
       org.apache.maven.plugins:maven-compiler-plugin:3.15.0:compile

COPY build-tools/vendor/byte-buddy-1.18.3/ /tmp/byte-buddy-1.18.3/
RUN printf '%s  %s\n' \
       'd78396e3c5bce3f2865c9186647481e5589d34cacc632484715b686108d17c66' \
       '/tmp/byte-buddy-1.18.3/byte-buddy-1.18.3.jar' | sha256sum -c - \
    && printf '%s  %s\n' \
       '7157b622a0d6885cb5526a10f1220ddf090dbb52ca2fe38c32cc69c4f1530788' \
       '/tmp/byte-buddy-1.18.3/byte-buddy-1.18.3.pom' | sha256sum -c - \
    && install -d /root/.m2/repository/net/bytebuddy/byte-buddy/1.18.3 \
    && cp -a /tmp/byte-buddy-1.18.3/. /root/.m2/repository/net/bytebuddy/byte-buddy/1.18.3/ \
    && rm -rf /tmp/byte-buddy-1.18.3

RUN mvn -B -Dmaven.wagon.http.retryHandler.count=5 -f kerby-kerb/kerb-server/pom.xml \
       org.apache.maven.plugins:maven-dependency-plugin:3.8.1:build-classpath \
       -DincludeScope=runtime -DexcludeArtifactIds=byte-buddy \
       -Dmdep.outputFile=/opt/benchmark/kerby-deps.cp

COPY seeds/ /opt/benchmark/seeds/
COPY harness/ /opt/benchmark/harness/
RUN find . -type d -path '*/target/classes' -print | paste -sd: > /opt/benchmark/kerby-classes.cp \
    && javac --release 8 \
       -cp "$(cat /opt/benchmark/kerby-classes.cp):$(cat /opt/benchmark/kerby-deps.cp)" \
       -d /opt/benchmark/classes \
       /opt/benchmark/harness/KerbyMessageFuzzer.java \
       /opt/benchmark/harness/KerbyKdcUdpFuzzer.java \
       /opt/benchmark/harness/KerbyEmptyInputReproducer.java \
    && mkdir -p /opt/benchmark/smoke-corpus \
    && cp /opt/benchmark/seeds/upstream/asreq.der /opt/benchmark/smoke-corpus/ \
    && /opt/benchmark/jazzer/jazzer \
       --cp="/opt/benchmark/classes:$(cat /opt/benchmark/kerby-classes.cp):$(cat /opt/benchmark/kerby-deps.cp)" \
       --target_class=baseline.KerbyKdcUdpFuzzer -runs=1 /opt/benchmark/smoke-corpus

COPY runner/ /opt/benchmark/runner/
WORKDIR /opt/benchmark
CMD ["sh", "/opt/benchmark/runner/run-jazzer.sh", "preflight"]
