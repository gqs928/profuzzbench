# #107 Twemproxy Memcached ASCII baseline

Target: the official Twitter Twemproxy `0.5.0` release, configured as a single-pool Memcached ASCII proxy on loopback TCP/11211 and connected to one local Memcached backend on TCP/11212. The proxy is the target; the backend is supporting test infrastructure. The benchmark excludes Redis mode, sharding across multiple backends, TLS, and UDP.

The seed generator constructs deterministic command streams from Memcached ASCII request syntax. Storage commands declare exact body lengths and CRLF terminators. The corpus covers version, reads, storage, add/replace, append/prepend, counters, delete/gets, touch/GAT, stats, malformed commands, and a deliberately truncated value. Before each testcase, the runner restarts both proxy and backend, so cache state and process state do not leak between tests.

AFLNet uses a custom Memcached request-region and response-state parser with black-box feedback. Twemproxy is not coverage-instrumented. The campaign is loopback-only inside a network-isolated Docker container. The formal run defaults to 1,800 seconds and is followed by a fresh-process replay of every queue and crash item, protocol smoke checks, seed hash verification, and shutdown checks.

The package includes the locked Twemproxy source revision, AFLNet snapshot and adapter, deterministic seed corpus, build/run profile, and acceptance evidence. Cross-protocol automation lessons are kept only in the aggregate experience library.
