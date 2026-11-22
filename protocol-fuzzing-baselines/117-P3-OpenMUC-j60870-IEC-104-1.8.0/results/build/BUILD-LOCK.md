# Build lock — j60870 1.8.0

- Docker build command: `docker build --pull=false -t codex-j60870-jazzer:1.8.0 -f Dockerfile .`
- Docker Engine: 28.5.2+dfsg4 (client/server)
- Base: `eclipse-temurin:21-jdk@sha256:8ad118b146aa92da815b576441acd6b42b38236797ad0b6edc8c200b85bb0734`
- JDK: OpenJDK 21.0.13.1, Temurin build `21.0.13.1+2-LTS`, dated 2026-11-17
- Formal image ID: `sha256:a86ff880f4733a20adc573912e6f8fe8121d9c5ed16b69ff855d4ccbb5af49ef`
- Compiler: `javac --release 11`; all 71 upstream `src/main/java` files plus `J60870Fuzzer.java` and `ReplayCorpus.java` compiled in the image.
- Upstream source archive SHA-256: `01db9669e35ba4e5ab2b2dd76ee23c5c42ef7d0f2f95b161ad77fb3cc04486e3`
- Jazzer Linux x86-64 0.30.0 archive SHA-256: `6eeaf0026d75599b07527d93b576593ce847cfca8b337a579971a5a9cdf792d0`

The source archive, Jazzer release archive, seed generator, corpus, harness, and runner are included in this independent protocol package; the central framework experience library is not.
