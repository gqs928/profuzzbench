# ncclient NETCONF 0.7.1 profile

This profile drives ncclient's `DefaultXMLParser` with NETCONF base:1.0 and base:1.1 message framing, then parses delivered XML through ncclient's `parse_root` and `to_ele` helpers. It does not open SSH connections or claim full device-session coverage. Source and Atheris wheel hashes are recorded in `source-lock.json`.
