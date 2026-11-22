# Dragonfly RESP seeds

Generated deterministically by `../make-seeds.py`; each file is one testcase fed to the upstream AFL++ adapter. The corpus covers valid RESP2/RESP3 and command sequences plus malformed/truncated framing. These are generated inputs, not packet captures. Verify with `sha256sum -c SHA256SUMS`.
