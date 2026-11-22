FROM eclipse-temurin:21-jdk@sha256:8ad118b146aa92da815b576441acd6b42b38236797ad0b6edc8c200b85bb0734

WORKDIR /opt/j60870-benchmark
COPY upstream/j60870-1.8.0.tgz /tmp/j60870-1.8.0.tgz
COPY tools/jazzer-linux-x86-64-0.30.0.tar.gz /tmp/jazzer-0.30.0.tar.gz
COPY fuzzer/ /opt/j60870-benchmark/fuzzer/
COPY seeds/corpus/ /opt/j60870-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/j60870-benchmark/run-campaign.sh

RUN mkdir -p /opt/j60870-benchmark/upstream /opt/j60870-benchmark/classes /opt/j60870-benchmark/tools/jazzer \
    && tar -xzf /tmp/j60870-1.8.0.tgz -C /opt/j60870-benchmark/upstream \
    && tar -xzf /tmp/jazzer-0.30.0.tar.gz -C /opt/j60870-benchmark/tools/jazzer \
    && javac --release 11 -d /opt/j60870-benchmark/classes \
       $(find /opt/j60870-benchmark/upstream/j60870/src/main/java -name '*.java' -print) \
       /opt/j60870-benchmark/fuzzer/J60870Fuzzer.java \
       /opt/j60870-benchmark/fuzzer/ReplayCorpus.java \
    && java -version 2>&1 | tee /opt/j60870-benchmark/java-version.txt \
    && rm -f /tmp/j60870-1.8.0.tgz /tmp/jazzer-0.30.0.tar.gz

ENTRYPOINT ["/opt/j60870-benchmark/tools/jazzer/jazzer"]
