FROM mcr.microsoft.com/dotnet/sdk:8.0@sha256:1b955f179b02df4f0eb5fadedaa898cbe44d620a64aab52eec72c8e91d1355b5

ENV DEBIAN_FRONTEND=noninteractive \
    DOTNET_CLI_TELEMETRY_OPTOUT=1 \
    DOTNET_SKIP_FIRST_TIME_EXPERIENCE=1

RUN apt-get update \
    && apt-get install -y --no-install-recommends afl++ python3 ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /opt/profile
COPY source/lib60870.NET-v2.3.0.tar.gz source/SHA256SUMS ./source/
COPY source/UPSTREAM.txt ./source/
COPY FuzzTarget/ ./FuzzTarget/
COPY seeds/generate_seeds.py seeds/SEED-MANIFEST.tsv ./seeds/
COPY seeds/corpus/ ./seeds/corpus/
COPY run-in-container.sh ./run-in-container.sh

# The release stores sources and its canonical netstandard2.0 project metadata separately from the .net8 project file.
RUN cd source && sha256sum -c SHA256SUMS \
    && cd /opt/profile \
    && mkdir -p /opt/profile/source/lib60870.NET-2.3.0 \
    && tar -xzf source/lib60870.NET-v2.3.0.tar.gz -C /opt/profile/source/lib60870.NET-2.3.0 --strip-components=1 \
    && test -f /opt/profile/source/lib60870.NET-2.3.0/.net8/lib60870.csproj \
    && cp -a /opt/profile/source/lib60870.NET-2.3.0/lib60870/. /opt/profile/source/lib60870.NET-2.3.0/.net8/ \
    && cp -a seeds/corpus /tmp/seed-corpus.expected \
    && cp seeds/SEED-MANIFEST.tsv /tmp/SEED-MANIFEST.expected \
    && python3 seeds/generate_seeds.py \
    && diff -r /tmp/seed-corpus.expected seeds/corpus \
    && diff -u /tmp/SEED-MANIFEST.expected seeds/SEED-MANIFEST.tsv

# Use the extracted official release source as a project reference.
RUN dotnet tool install --tool-path /usr/local/bin SharpFuzz.CommandLine --version 2.3.0 \
    && dotnet publish FuzzTarget/FuzzTarget.csproj --configuration Release --output /opt/fuzz \
    && cp -a /opt/fuzz /opt/fuzz-replay \
    && sharpfuzz /opt/fuzz/lib60870.dll

RUN { dotnet --info; afl-fuzz -h 2>&1 | head -n 8; dpkg-query -W afl++; } \
      > /opt/profile/build-tool-versions.txt

ENTRYPOINT ["/opt/profile/run-in-container.sh"]
