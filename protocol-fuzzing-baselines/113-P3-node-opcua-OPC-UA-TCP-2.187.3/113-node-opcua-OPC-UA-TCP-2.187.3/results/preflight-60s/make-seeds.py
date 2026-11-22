#!/usr/bin/env python3
"""Derive deterministic OPC UA/TCP streams from the locked open62541 corpus."""
from __future__ import annotations
import hashlib, os
from pathlib import Path
ROOT=Path(__file__).resolve().parent
SOURCE=Path(os.environ.get("OPCUA_SOURCE_CORPUS", ROOT/"seeds/source-corpus"))
OUT=Path(os.environ.get("OPCUA_SEEDS_DIR", ROOT/"seeds/generated"))
TARGET_CHANNEL_ID=2
TARGET_TOKEN_ID=1

def validate(stream: bytes) -> None:
    offset=0
    while offset < len(stream):
        if len(stream)-offset < 8: raise ValueError(f"short UACP header at {offset}")
        size=int.from_bytes(stream[offset+4:offset+8],"little")
        if size < 8 or offset+size > len(stream): raise ValueError(f"bad UACP frame length {size} at {offset}")
        offset += size
    if offset != len(stream): raise ValueError("trailing bytes after UACP frame")

def wire(path: Path) -> bytes:
    data=path.read_bytes()
    if len(data)<8: raise ValueError(f"short fixture {path.name}")
    if int.from_bytes(data[4:8],"little")==len(data)-4: data=data[:-4]
    validate(data)
    return data

def opn_sequence_offset(frame: bytes) -> int:
    """Locate the UASC SequenceHeader after OPN's asymmetric security header."""
    if not frame.startswith(b"OPNF") or len(frame) < 24:
        raise ValueError("expected a complete OPNF frame")
    pos=12  # UACP header plus the four-byte secure-channel id
    for _ in range(3):  # SecurityPolicyUri, SenderCertificate, ReceiverThumbprint
        if len(frame)-pos < 4: raise ValueError("short OPN asymmetric security header")
        size=int.from_bytes(frame[pos:pos+4],"little",signed=True)
        if size < -1: raise ValueError("invalid OPN security-header string size")
        pos += 4 + max(size,0)
    if len(frame)-pos < 8: raise ValueError("short OPN SequenceHeader")
    return pos

def retarget_sequence(frame: bytes, sequence_number: int) -> bytes:
    """Set sequence state for a fresh OPN->MSG/CLO session."""
    result=bytearray(frame)
    if frame.startswith(b"OPNF"):
        offset=opn_sequence_offset(frame)
    elif frame.startswith((b"MSGF",b"CLOF")):
        if len(frame)<24: raise ValueError("short symmetric UASC frame")
        offset=16
    else:
        raise ValueError(f"unsupported secure-channel message type {frame[:4]!r}")
    result[offset:offset+4]=sequence_number.to_bytes(4,"little")
    return bytes(result)

def retarget_symmetric_ids(frame: bytes, channel_id: int=1, token_id: int=1) -> bytes:
    if not frame.startswith((b"MSGF",b"CLOF")) or len(frame)<16:
        raise ValueError("expected a symmetric UASC frame")
    result=bytearray(frame)
    result[8:12]=channel_id.to_bytes(4,"little")
    result[12:16]=token_id.to_bytes(4,"little")
    return bytes(result)

def main() -> int:
    OUT.mkdir(parents=True,exist_ok=True)
    hello,opn,close=(wire(SOURCE/n) for n in ("hel.bin","opn.bin","clo.bin"))
    opn=retarget_sequence(opn,1)
    close=retarget_sequence(retarget_symmetric_ids(close,TARGET_CHANNEL_ID,TARGET_TOKEN_ID),2)
    if not hello.startswith(b"HELF") or not opn.startswith(b"OPNF") or not close.startswith(b"CLOF"):
        raise ValueError("expected HEL, OPN and CLO UACP fixtures")
    seeds={
      "01-hello.raw":(hello,"valid_live_seed","HEL from upstream open62541 corpus"),
      "02-hello-opn.raw":(hello+opn,"valid_live_seed","HEL+OPN; SecurityPolicy None"),
      "03-close-channel.raw":(hello+opn+close,"stateful_fixture",f"HEL+OPN+CLO; benchmark target returns ChannelId={TARGET_CHANNEL_ID}, TokenId={TARGET_TOKEN_ID}; sequence numbers 1->2"),
    }
    for src in sorted(SOURCE.glob("msg_*Request.bin")):
        body=wire(src)
        if not body.startswith(b"MSGF"): raise ValueError(f"{src.name} is not MSGF")
        body=retarget_symmetric_ids(body,TARGET_CHANNEL_ID,TARGET_TOKEN_ID)
        body=retarget_sequence(body,2)
        name="04-"+src.stem.removeprefix("msg_").lower()+".raw"
        seeds[name]=(hello+opn+body,"stateful_fixture",f"HEL+OPN+{src.name}; benchmark target ChannelId={TARGET_CHANNEL_ID}, TokenId={TARGET_TOKEN_ID}, sequence 1->2")
    malformed={
      "99-hello-length-too-small.raw":(hello[:4]+(7).to_bytes(4,"little")+hello[8:],"parser_fixture","HEL declares a frame shorter than its UACP header"),
      "99-truncated-opn.raw":(hello+opn[:-3],"parser_fixture","OPN truncated by 3 bytes after valid HEL"),
      "99-unknown-message-type.raw":(hello+b"XYZF"+(8).to_bytes(4,"little"),"parser_fixture","unknown UACP message after valid HEL"),
    }
    seeds.update(malformed)
    lines=["name\tclass\tbasis\tbytes\tsha256"]
    for name,(data,kind,basis) in sorted(seeds.items()):
        if kind != "parser_fixture": validate(data)
        (OUT/name).write_bytes(data)
        lines.append(f"{name}\t{kind}\t{basis}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")
    (OUT/"SEED-INDEX.tsv").write_text("\n".join(lines)+"\n",encoding="utf-8")
    names=sorted(name for name in seeds)
    (OUT/"SHA256SUMS").write_text("".join(f"{hashlib.sha256((OUT/n).read_bytes()).hexdigest()}  {n}\n" for n in names),encoding="ascii")
    print(f"generated {len(seeds)} OPC UA/TCP streams: 2 HEL/OPN seeds, {len(list(SOURCE.glob('msg_*Request.bin')))} service requests, 1 CloseSecureChannel, {len(malformed)} parser fixtures")
    return 0
if __name__=="__main__": raise SystemExit(main())
