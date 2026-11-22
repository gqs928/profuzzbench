# telnetlib3 initial corpus

The fixed corpus contains hand-authored Telnet negotiation and data-stream cases: RFC 854 ECHO/SGA, RFC 1184 LINEMODE, RFC 1073 NAWS, RFC 1091 TTYPE, RFC 1572 NEW-ENVIRON, RFC 2066 CHARSET, MCCP2 startup, escaped IAC, ordinary text, and incomplete command/subnegotiation endings. `../tests/make_seeds.py` regenerates the exact byte files; `SHA256SUMS` is the campaign allowlist.
