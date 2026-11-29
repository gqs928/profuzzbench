from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SEEDS = {
    "tpkt-x224-confirm.bin": "030000130ed000000000000200080002000000",
    "fastpath-update.bin": "0002",
    "mcs-ber-connect-response.bin": "7f66810c0a01000201003000",
}

for name, encoded in SEEDS.items():
    (ROOT / "seeds" / name).write_bytes(bytes.fromhex(encoded))
