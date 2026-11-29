from pathlib import Path

out = Path(__file__).resolve().parents[1] / "seeds"
out.mkdir(parents=True, exist_ok=True)
profile = out.parent.name
if "POP3" in profile:
    seeds = {
        "pop3-greeting.bin": b"+OK POP3 server ready\r\n",
        "pop3-capability.bin": b"+OK capabilities\r\nUSER\r\nUIDL\r\nTOP\r\n.\r\n",
        "pop3-message.bin": b"From: fuzz@example.invalid\r\nSubject: baseline\r\n\r\nbody\r\n.\r\n",
        "pop3-error.bin": b"-ERR mailbox unavailable\r\n",
    }
elif "IMAP" in profile:
    seeds = {
        "imap-greeting.bin": b"* OK IMAP4rev1 ready\r\n",
        "imap-capability.bin": b"* CAPABILITY IMAP4rev1 UIDPLUS\r\nA001 OK done\r\n",
        "imap-fetch.bin": b"* 1 FETCH (UID 1 RFC822.SIZE 0)\r\nA002 OK done\r\n",
        "imap-error.bin": b"* BYE server unavailable\r\n",
    }
else:
    seeds = {
        "ldap-bind-result.bin": bytes.fromhex("30 0c 02 01 01 61 07 0a 01 00 04 00 04 00"),
        "ldap-search-entry.bin": bytes.fromhex("30 09 02 01 02 64 04 04 00 30 00"),
        "ldap-search-done.bin": bytes.fromhex("30 0c 02 01 03 65 07 0a 01 00 04 00 04 00"),
        "ldap-error-result.bin": bytes.fromhex("30 0c 02 01 01 61 07 0a 01 31 04 00 04 00"),
    }
for name, data in seeds.items():
    (out / name).write_bytes(data)
