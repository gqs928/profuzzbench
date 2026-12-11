# chrony 4.9 NTP parser target

Source: the official `chrony-4.9.tar.gz` release from `chrony-project.org`.
The downloaded archive SHA-256 is
`4924c6f530105bcd5b9e9e33c48a2ae1bfd889222c8480bc41601110efc864d0`.

The target calls chrony's original static `parse_packet()` in
`ntp_core.c`. That routine validates the NTP fixed header, supported version,
packet length, legacy authenticator/MAC layout, NTPv4 extension fields, NTS
field classification, and trailing MAC boundary. It calls the original
`NEF_ParseField()` from `ntp_ext.c` for extension-field decoding.

Because `parse_packet()` is static inside a large protocol-engine file, the
source patch only places compile-time guards around unrelated engine state and
functions. It does not edit `parse_packet()`, `is_zero_data()`, or `is_exp_ef()`.
The harness compiles with `CHRONY_FUZZ_PARSE_PACKET_ONLY` and invokes that exact
upstream code. The direct-drive harness sends each input through a persistent loopback UDP client/server pair and calls the original parser on the received datagram. It does not start `chronyd`, contact an external NTP server, adjust the system clock, or exercise authentication cryptography or peer/session state machines.

The corpus is derived from RFC 5905 packet/header and MAC layouts, RFC 7822's
NTPv4 MAC ambiguity boundary, RFC 8915 NTS extension type assignments, and the
field-length constraints in chrony's `ntp.h` and `ntp_ext.c`. It includes valid
NTPv1–v4 headers, aligned and unaligned packet lengths, minimum and maximum
extension lengths, multiple fields, known/unknown types, MAC-only tails, and
truncation/overrun boundaries. The custom mutator keeps four-byte alignment and
the supported NTP version for generated mutations; the initial seeds retain
the explicit version and malformed-length boundary cases.
