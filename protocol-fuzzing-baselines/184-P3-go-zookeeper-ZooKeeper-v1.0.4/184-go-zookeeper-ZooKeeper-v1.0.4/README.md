# go-zookeeper v1.0.4 ZooKeeper protocol client baseline

This package pins the upstream `go-zookeeper/zk` v1.0.4 source archive and fuzzes its production Jute decoder using Go's native coverage-guided fuzz engine. The harness targets the reply-header and watcher-event decoding branches used by the client.

The profile is a decoder baseline. It does not claim a live ZooKeeper server, client session-state, quorum, TLS, or end-to-end operation coverage. See `ACCEPTANCE.md` for campaign and replay gates once they are complete.
