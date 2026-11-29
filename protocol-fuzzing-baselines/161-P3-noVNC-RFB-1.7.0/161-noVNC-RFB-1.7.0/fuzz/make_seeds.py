from pathlib import Path
import struct


root = Path(__file__).resolve().parents[1] / "seeds"
root.mkdir(parents=True, exist_ok=True)
seeds = {
    "bell.bin": bytes([2]),
    "cut-text.bin": bytes([3, 0, 0, 0]) + struct.pack(">I", 5) + b"hello",
    "server-fence.bin": bytes([248, 0, 0, 0]) + struct.pack(">IB", 0x80000003, 4) + b"test",
    "xvp-init.bin": bytes([250, 0, 1, 1]),
    "framebuffer-raw-1x1.bin": bytes([0, 0, 0, 1]) + bytes(4) + struct.pack(">HHI", 1, 1, 0) + bytes([0x20, 0x40, 0x60, 0]),
    "truncated-cut-text.bin": bytes([3, 0, 0, 0, 0xff, 0xff, 0xff, 0xff]),
}
for name, data in seeds.items():
    (root / name).write_bytes(data)
