# Locked inputs for node-opcua 2.187.3 OPC UA/TCP baseline

Upstream: https://github.com/node-opcua/node-opcua/releases/tag/v2.187.3
Annotated tag object: 49e2e87f0d631dde365e879276eef019dc950805
Peeled source commit: 126ee937fe6d49403b6a5a8b84e01d5869be91ab
The benchmark's raw HEL/OPN smoke against the pinned node-opcua 2.187.3 server receives an OPN response with ChannelId=2 and TokenId=1 on a fresh process. The locked open62541 source-corpus MSG/CLO fixtures carry ChannelId=1; the seed generator retargets only their channel/token fields to the values accepted by this server. It separately resets the first OPN->MSG/CLO sequence numbers to 1->2.

The benchmark runs the npm release package `node-opcua@2.187.3`; `package-lock.json` captures its exact dependency tree. The profile also carries this Git source archive for release identity and review. AFLNet adapter sources are the pinned ProFuzzBench snapshot `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732` plus checksum-verified OPC UA UACP boundary/state patches.
