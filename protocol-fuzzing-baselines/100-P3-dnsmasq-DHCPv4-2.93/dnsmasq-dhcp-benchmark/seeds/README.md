# dnsmasq DHCPv4 seeds

Ten deterministic BOOTREQUEST datagrams follow RFC 2131 fixed-field and option framing: DISCOVER, REQUEST, INFORM, RELEASE, DECLINE, client/vendor fields, option overload, truncated TLV, missing magic cookie, and short BOOTP header. They are generated parser inputs, not packet captures.

Regenerate with `python3 make-seeds.py`; verify with `sha256sum -c SHA256SUMS`. Each file is one UDP datagram.
