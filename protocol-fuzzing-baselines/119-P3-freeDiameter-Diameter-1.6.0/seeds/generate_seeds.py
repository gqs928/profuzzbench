#!/usr/bin/env python3
"""Generate a deterministic Diameter base-protocol corpus from RFC 6733 shapes."""
from __future__ import annotations

import hashlib
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CORPUS = ROOT / "seeds/corpus"
MANIFEST = ROOT / "seeds/SEED-MANIFEST.tsv"


def u32(value: int) -> bytes:
    return value.to_bytes(4, "big")


def avp(code: int, value: bytes, *, mandatory: bool = True, vendor: int | None = None) -> bytes:
    flags = (0x40 if mandatory else 0) | (0x80 if vendor is not None else 0)
    header_len = 12 if vendor is not None else 8
    length = header_len + len(value)
    header = code.to_bytes(4, "big") + bytes([flags]) + length.to_bytes(3, "big")
    if vendor is not None:
        header += u32(vendor)
    raw = header + value
    return raw + b"\x00" * ((-len(raw)) % 4)


def diameter(command: int, avps: list[bytes] = (), *, request: bool = True,
             app_id: int = 0, hop: int = 0x10203040, end: int = 0x50607080,
             flags: int | None = None) -> bytes:
    payload = b"".join(avps)
    length = 20 + len(payload)
    if flags is None:
        flags = (0x80 if request else 0) | (0x40 if command in (265, 271, 272, 275) else 0)
    header = bytes([1]) + length.to_bytes(3, "big") + bytes([flags])
    header += command.to_bytes(3, "big") + u32(app_id) + u32(hop) + u32(end)
    return header + payload


def text_avp(code: int, value: str, *, mandatory: bool = True) -> bytes:
    return avp(code, value.encode("utf-8"), mandatory=mandatory)


def int_avp(code: int, value: int, *, mandatory: bool = True) -> bytes:
    return avp(code, u32(value), mandatory=mandatory)


origin = [text_avp(264, "client.example.net"), text_avp(296, "example.net")]
realm_route = [text_avp(283, "example.net"), text_avp(293, "server.example.net")]
host_ip = avp(257, b"\x00\x01\x7f\x00\x00\x01")
base_caps = [host_ip, int_avp(266, 0), text_avp(269, "baseline-agent"),
             int_avp(278, 1), int_avp(265, 0), int_avp(258, 0),
             int_avp(259, 3), int_avp(299, 0)]
session = text_avp(263, ";123456789;client.example.net;1;session")


def records() -> list[tuple[str, bytes, str]]:
    cer = diameter(257, origin + base_caps)
    cea = diameter(257, [int_avp(268, 2001), *origin, *base_caps], request=False)
    dwr = diameter(280, origin + [int_avp(278, 2)])
    dwa = diameter(280, [int_avp(268, 2001), *origin], request=False)
    dpr = diameter(282, origin + [int_avp(273, 0)])
    dpa = diameter(282, [int_avp(268, 2001), *origin, int_avp(273, 0)], request=False)
    aa_req = diameter(265, [session, *origin, *realm_route,
                            text_avp(1, "alice@example.net"), int_avp(258, 0),
                            int_avp(274, 1), int_avp(277, 1)], app_id=0)
    aa_ans = diameter(265, [session, int_avp(268, 2001), *origin], request=False)
    str_req = diameter(275, [session, *origin, *realm_route, int_avp(258, 0)])
    sta_ans = diameter(275, [session, int_avp(268, 2001), *origin], request=False)
    acr_req = diameter(271, [session, *origin, *realm_route,
                             int_avp(259, 3), int_avp(480, 1), int_avp(485, 0)], app_id=3)
    aca_ans = diameter(271, [session, int_avp(268, 2001), *origin,
                             int_avp(480, 1), int_avp(485, 0)], request=False, app_id=3)
    ccr_req = diameter(272, [session, *origin, *realm_route,
                             int_avp(416, 1), int_avp(415, 0), int_avp(258, 4),
                             int_avp(436, 0)], app_id=4)
    cca_ans = diameter(272, [session, int_avp(268, 2001), *origin,
                             int_avp(416, 1), int_avp(415, 0)], request=False, app_id=4)
    vsai = avp(260, int_avp(266, 10415) + int_avp(258, 4))
    proxy_info = avp(284, text_avp(280, "proxy.example.net") + text_avp(33, "opaque-state"))
    vendor_unknown = avp(999999, b"3gpp-extension", mandatory=False, vendor=10415)
    unknown_optional = avp(0x00FFFFFE, b"unknown-optional", mandatory=False)
    multi = diameter(257, origin + [*base_caps, vsai, proxy_info, vendor_unknown, unknown_optional])

    records = [
        ("cer-base", cer, "Synthetic RFC 6733 Capabilities-Exchange-Request using base AVPs"),
        ("cea-base", cea, "Synthetic RFC 6733 Capabilities-Exchange-Answer with Result-Code"),
        ("dwr-base", dwr, "Synthetic RFC 6733 Device-Watchdog-Request"),
        ("dwa-base", dwa, "Synthetic RFC 6733 Device-Watchdog-Answer"),
        ("dpr-base", dpr, "Synthetic RFC 6733 Disconnect-Peer-Request"),
        ("dpa-base", dpa, "Synthetic RFC 6733 Disconnect-Peer-Answer"),
        ("aa-request", aa_req, "RFC 6733 AA-Request command and common identity/session AVPs"),
        ("aa-answer", aa_ans, "RFC 6733 AA-Answer with Result-Code"),
        ("session-termination-request", str_req, "RFC 6733 Session-Termination-Request"),
        ("session-termination-answer", sta_ans, "RFC 6733 Session-Termination-Answer"),
        ("accounting-request", acr_req, "RFC 6733 Accounting-Request, application 3"),
        ("accounting-answer", aca_ans, "RFC 6733 Accounting-Answer with record AVPs"),
        ("credit-control-request", ccr_req, "RFC 4006-style CCR shape and CC request AVPs"),
        ("credit-control-answer", cca_ans, "RFC 4006-style CCA shape with Result-Code"),
        ("grouped-vendor-proxy-optional", multi, "Nested grouped AVPs, vendor-specific AVP and unknown optional AVP"),
        ("avp-value-len-1", diameter(280, [avp(0x00FFFFFD, b"A", mandatory=False)]), "AVP value length 1 and 4-octet padding"),
        ("avp-value-len-2", diameter(280, [avp(0x00FFFFFD, b"AB", mandatory=False)]), "AVP value length 2 and 4-octet padding"),
        ("avp-value-len-3", diameter(280, [avp(0x00FFFFFD, b"ABC", mandatory=False)]), "AVP value length 3 and 4-octet padding"),
        ("empty-avp-value", diameter(280, [avp(0x00FFFFFD, b"", mandatory=False)]), "Unknown optional AVP with no value"),
        ("concat-two-messages", cer + dwr, "Two complete Diameter messages concatenated as a TCP stream"),
    ]

    header_only = bytearray(diameter(280))
    bad_version = bytearray(diameter(280)); bad_version[0] = 0
    short_msg_length = bytearray(diameter(280)); short_msg_length[1:4] = (19).to_bytes(3, "big")
    overlong_msg_length = bytearray(diameter(280)); overlong_msg_length[1:4] = (64).to_bytes(3, "big")
    avp_len_7 = bytearray(diameter(280, [avp(0x00FFFFFD, b"", mandatory=False)])); avp_len_7[25:28] = (7).to_bytes(3, "big")
    avp_len_0 = bytearray(diameter(280, [avp(0x00FFFFFD, b"", mandatory=False)])); avp_len_0[25:28] = (0).to_bytes(3, "big")
    vendor_flag_short = bytearray(diameter(280, [avp(999999, b"", mandatory=False, vendor=10415)])); vendor_flag_short[24] |= 0x80; vendor_flag_short[25:28] = (8).to_bytes(3, "big")
    overrun_avp = bytearray(diameter(280, [avp(0x00FFFFFD, b"X", mandatory=False)])); overrun_avp[25:28] = (100).to_bytes(3, "big")
    truncated_avp_header = bytearray(diameter(280))
    truncated_avp_header[1:4] = (26).to_bytes(3, "big")
    truncated_avp_header += b"\x00\x00\x00\x01\x40\x00"
    truncated_diam_header = cer[:19]
    records.extend([
        ("header-only", bytes(header_only), "Minimum 20-byte Diameter header"),
        ("bad-version", bytes(bad_version), "Negative case: version is not 1"),
        ("message-length-under-header", bytes(short_msg_length), "Negative case: declared message length below 20-byte header"),
        ("message-length-overrun", bytes(overlong_msg_length), "Negative case: declared message longer than available input"),
        ("avp-length-7", bytes(avp_len_7), "Negative case: AVP length below 8-byte base header"),
        ("avp-length-zero", bytes(avp_len_0), "Negative case: zero AVP length"),
        ("vendor-avp-short-header", bytes(vendor_flag_short), "Negative case: V flag with length shorter than 12-byte vendor header"),
        ("avp-length-overrun", bytes(overrun_avp), "Negative case: AVP length exceeds its enclosing message"),
        ("truncated-avp-header", bytes(truncated_avp_header), "Negative case: incomplete AVP header at end of input"),
        ("truncated-diameter-header", truncated_diam_header, "Negative case: 19-byte partial Diameter header"),
    ])
    return records


def main() -> None:
    CORPUS.parent.mkdir(parents=True, exist_ok=True)
    if CORPUS.exists():
        shutil.rmtree(CORPUS)
    CORPUS.mkdir(parents=True)
    negative = {
        "bad-version", "message-length-under-header", "message-length-overrun",
        "avp-length-7", "avp-length-zero", "vendor-avp-short-header",
        "avp-length-overrun", "truncated-avp-header", "truncated-diameter-header",
    }
    seed_records = records()
    rows = ["file\tbytes\tsha256\tcategory\tbasis\n"]
    for name, payload, basis in seed_records:
        category = "parser-negative" if name in negative else "valid-framing"
        if category == "valid-framing":
            offset = 0
            while offset < len(payload):
                if len(payload) - offset < 20:
                    raise ValueError(f"valid seed has a truncated Diameter header: {name}")
                declared = int.from_bytes(payload[offset + 1:offset + 4], "big")
                if declared < 20 or declared % 4 or declared > len(payload) - offset:
                    raise ValueError(f"valid seed has invalid Diameter framing: {name}")
                offset += declared
            if offset != len(payload):
                raise ValueError(f"valid seed has trailing bytes: {name}")
        filename = name + ".diam"
        (CORPUS / filename).write_bytes(payload)
        rows.append(f"{filename}\t{len(payload)}\t{hashlib.sha256(payload).hexdigest()}\t{category}\t{basis}\n")
    MANIFEST.write_text("".join(rows), encoding="utf-8")
    print(f"corpus_count={len(rows) - 1}")
    print(f"total_corpus_bytes={sum(len(data) for _, data, _ in seed_records)}")
    print(f"max_seed_bytes={max(len(data) for _, data, _ in seed_records)}")


if __name__ == "__main__":
    main()
