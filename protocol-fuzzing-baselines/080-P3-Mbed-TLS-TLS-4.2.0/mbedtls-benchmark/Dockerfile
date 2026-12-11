FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    afl++ ca-certificates cmake make pkg-config python3 libssl-dev zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*

RUN apt-get update && apt-get install -y --no-install-recommends libclang-rt-17-dev python3-jsonschema \
    && rm -rf /var/lib/apt/lists/*

COPY vendor/*.whl /tmp/wheels/
RUN python3 -c "import glob, site, zipfile; target=site.getsitepackages()[0]; [zipfile.ZipFile(path).extractall(target) for path in glob.glob('/tmp/wheels/*.whl')]" \
    && python3 -c "import jinja2, jsonschema, markupsafe; print('jinja2', jinja2.__version__, 'jsonschema', jsonschema.__version__, 'markupsafe', markupsafe.__version__)" \
    && rm -rf /tmp/wheels

COPY source/mbedtls-4.2.0.tar.bz2 /tmp/mbedtls-4.2.0.tar.bz2
COPY runner/run-container.sh /opt/benchmark/run-container.sh
RUN mkdir -p /opt/src && tar -xjf /tmp/mbedtls-4.2.0.tar.bz2 -C /opt/src \
    && rm /tmp/mbedtls-4.2.0.tar.bz2

ENV CC=clang-17 CXX=clang++-17
WORKDIR /opt/src/mbedtls-4.2.0
RUN python3 scripts/config.py set MBEDTLS_PLATFORM_TIME_ALT
RUN ln -s "$(clang-17 -print-file-name=libclang_rt.fuzzer-x86_64.a)" /usr/local/lib/libFuzzingEngine.a
RUN cmake -S . -B build -DENABLE_TESTING=ON -DMBEDTLS_FATAL_WARNINGS=OFF \
      -DCMAKE_BUILD_TYPE=RelWithDebInfo -DGEN_FILES=ON \
      -DCMAKE_LIBRARY_PATH=/usr/local/lib \
      -DCMAKE_C_FLAGS='-fsanitize=fuzzer-no-link,address' \
      -DCMAKE_CXX_FLAGS='-fsanitize=fuzzer-no-link,address' \
      -DCMAKE_EXE_LINKER_FLAGS='-fsanitize=address -L/usr/local/lib' \
    && cmake --build build --target fuzz_server -j2 \
    && install -D -m 0755 build/programs/fuzz/fuzz_server /opt/mbedtls/fuzz_server \
    && install -D -m 0644 programs/fuzz/corpuses/server /opt/mbedtls/seeds/server

WORKDIR /opt/mbedtls
RUN chmod 0755 /opt/benchmark/run-container.sh
CMD ["./fuzz_server", "-runs=1", "seeds"]
