# go-diameter v4.6.0 direct network drive acceptance (120)

Date: 2026-12-06

## Target and driver

A small server process uses the locked upstream `github.com/fiorix/go-diameter/v4` v4.6.0 `diam.Server`, `diam.ReadMessage` service path, Diameter command dictionary, and answer serialization. The loopback TCP driver opens sessions, sends a valid CER and confirms a CEA response, then sends DWR corpus-derived byte mutations and checks responses to periodic unmodified baseline DWRs. It exercises actual TCP framing and the implementation's service dispatch.

The source requires Go 1.26.0; the local environment did not have Go installed, and the official Go archive host reset the connection. Go 1.26.11 was unpacked under `/tmp` from the Kali package mirror and used to build. The `github.com/ishidawataru/sctp` dependency was fetched through `goproxy.cn`. No system package was installed. This was a deterministic mutation client, not Go's coverage-guided fuzz engine; the old Go-native parser campaign remains the separate coverage-guided evidence. This network campaign has no sanitizer or coverage claim.

## Short check

`run-direct-network.sh results/direct-network-smoke-30s 30 120`: 543 TCP sessions and 543 CEA responses, 543 mutated-request attempts, 186 DWR responses including 55 valid baseline DWA, 357 dropped/no-response mutations, zero socket errors. Target remained alive through wrapper cleanup.

## New-path formal campaign

`run-direct-network.sh results/direct-network-formal-30m-2026-12-06 1800 120`: requested 1,800 seconds. Driver recorded 31,853 TCP sessions, 31,853 CEA responses, 31,853 DWR requests, 10,081 responses including 3,186 valid baseline DWA, 21,772 dropped/no-response mutations, and zero socket errors. The target log's final checkpoint shows 41,000 handled requests and 41,000 answers across accepted sessions; the process remained alive until wrapper cleanup. No panic, fatal error, sanitizer diagnostic, or target process crash was observed.

## Existing parser acceptance retained

The earlier in-process Go `diam.ReadMessage` formal result remains separate: 1,800.106 seconds, 33,205,127 executions, exit 0, final corpus replay passed. Go fuzz has no exposed PRNG seed option. The new TCP campaign does not replace or alter that result.

## Evidence files

- `run-direct-network.sh`, `fuzzer/diameter_tcp_mutator.py`, `source/cmd/directserver/main.go`
- Short evidence: `results/direct-network-smoke-30s/`
- Formal evidence: `results/direct-network-formal-30m-2026-12-06/`
