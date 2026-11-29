from pathlib import Path


SEEDS = {
    "mcs-connect-response-empty.ber": bytes.fromhex(
        "7f660a0a010002010030000400"
    ),
    "mcs-connect-response-domain-params.ber": bytes.fromhex(
        "7f660c0a0100020100300200000400"
    ),
    "mcs-connect-response-reject.ber": bytes.fromhex(
        "7f660a0a010102010030000400"
    ),
}


def main():
    root = Path(__file__).resolve().parents[1] / "seeds"
    root.mkdir(parents=True, exist_ok=True)
    for name, content in SEEDS.items():
        (root / name).write_bytes(content)


if __name__ == "__main__":
    main()
