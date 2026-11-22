# TACACS+ / FreeRADIUS v4 development snapshot baseline

> **Development build, not an official stable release.** FreeRADIUS 3.2.10 is the latest official stable release, and its source does not include TACACS+. This benchmark follows the user's explicit approval to use the v4 development branch so the TACACS+ target can be exercised. Do not list this result as a stable-release baseline.

The target is pinned to upstream `master` commit `2a193ce9307aa548456efcbb4a873e0027531fe6` (2026-11-20). Its source archive hash and the exact repository state are recorded in [UPSTREAM.txt](UPSTREAM.txt). The package carries the full upstream source archive; no upstream source edits are applied.

## What this measures

The build uses FreeRADIUS' own `fuzzer_tacacs` target. That target calls the TACACS+ protocol decode test point, which invokes `fr_tacacs_decode()` in `src/protocols/tacacs/decode.c` and initializes the project's TACACS+ dictionary and test context. The fuzz input is one complete TACACS+ packet as received by the decoder.

This measures packet header/body validation, field and argument decoding, and the optional TACACS+ MD5 body decryption path. It does **not** run the TCP listener, multi-packet connection/session state machine, configuration parsing, authentication policy, or backend modules. The result must not be described as end-to-end server interoperability or a full daemon fuzz test.

The fuzzer build enables libFuzzer, ASan, UBSan, and LLVM source-coverage instrumentation. The formal run defaults to 1,800 seconds and records raw fuzzer logs and stats, sanitizer artifacts, the mutated corpus, a fresh-process replay, and `llvm-cov` output. The report distinguishes libFuzzer `cov`/`ft` feedback from LLVM source line coverage.

## Seeds

`seeds/corpus/` contains 26 deterministic fixtures: 12 valid synthetic packet examples and 14 malformed header/body length boundaries. The valid corpus covers authentication start/continue/reply, authorization request, accounting request/reply, encrypted and explicitly clear packets, argument lists, and typical optional fields. Malformed examples exercise truncation, version/type gates, declared-size mismatch, and inner length/count errors. One fixture is the zero-byte packet; libFuzzer does not load empty files into its seed corpus, so the run log records the effective loaded count separately from the package's 26-file seed set.

`prepare_seeds.py` regenerates the corpus and [SEED-MANIFEST.json](seeds/SEED-MANIFEST.json) using only the Python standard library. Encrypted packets use the TACACS+ MD5 mask from RFC 8907 and the fixed test secret `testing123`, matching the upstream decode test point. The key, identities, addresses, and packet contents are synthetic; no packet captures, production secrets, or real user data are used. The manifest records each fixture's basis and SHA-256. Generated libFuzzer inputs are separately listed in `results/final-corpus-SHA256SUMS.txt`.

## Build and run

Docker is required. The pinned Ubuntu 24.04 image installs a locked package set at image-build time, compiles the upstream fuzzer target with sanitizers/coverage, then runs with one CPU, a 4 GB memory limit, and no network access. Docker needs access to the Ubuntu package mirror for the initial image build.

```sh
./run-host-campaign.sh 1800
```

The script writes to a new timestamped subfolder under `results/` by default. To choose another empty results folder:

```sh
./run-host-campaign.sh 1800 /path/to/empty-results
```

The final corpus replay runs after the fuzz phase even if the fuzzer exits with a finding, so the result folder retains independent replay evidence. A non-zero fuzz or replay status is a finding/failure to investigate, not an automatic pass.

## Central experience notes

The benchmark-specific lessons for the future automatic baseline framework belong in the central [基准化经验库](../基准化经验库.md), not in this protocol package.
