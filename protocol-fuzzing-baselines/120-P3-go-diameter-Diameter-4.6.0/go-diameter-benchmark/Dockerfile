FROM golang:1.26.0-bookworm@sha256:2a0ba12e116687098780d3ce700f9ce3cb340783779646aafbabed748fa6677c

ENV GOTOOLCHAIN=local GOFLAGS=-mod=readonly
WORKDIR /opt/go-diameter-benchmark

COPY source/ /opt/go-diameter-benchmark/source/
COPY seeds/corpus/ /opt/go-diameter-benchmark/seeds/corpus/
COPY run-campaign.sh /opt/go-diameter-benchmark/run-campaign.sh
COPY run-replay.sh /opt/go-diameter-benchmark/run-replay.sh

RUN cd /opt/go-diameter-benchmark/source \
    && go version > /opt/go-diameter-benchmark/go-version.txt \
    && go env GOOS GOARCH GOTOOLCHAIN > /opt/go-diameter-benchmark/go-env.txt \
    && go mod download \
    && go test ./benchmarkfuzz -run='^FuzzReadMessage$' -count=1

ENTRYPOINT ["/opt/go-diameter-benchmark/run-campaign.sh"]
