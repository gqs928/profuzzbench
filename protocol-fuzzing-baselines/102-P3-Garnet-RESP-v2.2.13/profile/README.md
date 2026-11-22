# #102 Microsoft Garnet Redis/RESP baseline

Target: Microsoft Garnet **v2.2.13**, official release commit `257276057e9e8ae6c7b9cf24fad458bcbbe3f8df`, built from source with .NET 10. The release page marked v2.2.13 as the latest release when this baseline was prepared on 2026-11-18: [Garnet v2.2.13](https://github.com/microsoft/garnet/releases/tag/v2.2.13).

The target is Garnet's RESP2/RESP3 server on plaintext loopback TCP/6379. AFLNet uses the REDIS request/response parser and black-box response-state feedback (`-n -E`); Garnet is not coverage-instrumented, so this baseline makes no source-coverage claim. The campaign ran with Docker networking disabled, restarted Garnet for each testcase, and disabled persistent storage. Cluster, replication, TLS, modules, and non-RESP traffic are outside scope.

The deterministic seed generator builds 17 RESP inputs for PING, HELLO RESP2/3, strings, integers, hashes, lists, sets, sorted sets, transactions, inline input, and malformed/truncated framing. The formal run accepted only checksum-verified `.raw` files; manifests and documentation stayed out of the AFLNet input directory.

The packaged formal profile and evidence include the exact image runtime scripts used for the 1,800-second run. The current profile additionally provides a configurable queue-replay timeout and a dedicated hang-candidate triage script; these post-run helpers do not alter or replace the completed formal run.

See [ACCEPTANCE.md](ACCEPTANCE.md) for measured timing, final AFLNet statistics, replay results, and limitations. General automation-framework lessons are kept only in the aggregate `基准化经验库.md`, outside this protocol package.
