#!/usr/bin/env python3
"""Validate Kerby evidence and write a self-contained protocol baseline ZIP."""
from __future__ import annotations

import hashlib
import json
import re
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DEST = ROOT.parent / "deliverables/12-protocol-baselines-2026-11-03-framework"
FINAL_ZIP = DEST / "83-Apache-Kerby-Kerberos-2.1.2.zip"
ROOT_NAME = "Apache-Kerby-Kerberos-2.1.2"
SOURCE_SHA256 = "ad70ec09fa6e680c88786ef594ad25e4db839826703ccbd0a8687f92fd6c133e"
JAZZER_SHA256 = "6eeaf0026d75599b07527d93b576593ce847cfca8b337a579971a5a9cdf792d0"
BYTE_BUDDY_SHA256 = "d78396e3c5bce3f2865c9186647481e5589d34cacc632484715b686108d17c66"
IMAGE_TAG = "codex-kerby-2.1.2:baseline"
IMAGE_ID = "sha256:def0335f7221931782027a2c47c847907f333f5713ef9c7b4474b201777bdc16"


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def require_hash(path: Path, expected: str) -> None:
    if not path.is_file() or sha256(path) != expected:
        raise RuntimeError(f"missing or mismatched SHA-256: {path.relative_to(ROOT)}")


def require_status(path: Path, key: str, value: str) -> None:
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    if f"{key}={value}" not in lines:
        raise RuntimeError(f"expected {key}={value} in {path.relative_to(ROOT)}")


def validate() -> dict:
    require_hash(ROOT / "source/kerby-all-2.1.2-source-release.zip", SOURCE_SHA256)
    require_hash(ROOT / "source/jazzer-linux-x86-64-v0.30.0.tar.gz", JAZZER_SHA256)
    require_hash(ROOT / "build-tools/vendor/byte-buddy-1.18.3/byte-buddy-1.18.3.jar", BYTE_BUDDY_SHA256)

    seeds_dir = ROOT / "seeds/upstream"
    for line in (seeds_dir / "SHA256SUMS.txt").read_text().splitlines():
        expected, name = line.split(maxsplit=1)
        require_hash(seeds_dir / name.strip(), expected)
    known_dir = ROOT / "seeds/known-findings"
    known_expected, known_name = (known_dir / "SHA256SUMS.txt").read_text().split()
    require_hash(known_dir / known_name, known_expected)

    preflight = ROOT / "results/preflight-60s"
    formal = ROOT / "results/formal-30m"
    require_status(preflight / "runner-status.txt", "fuzzer_exit_status", "0")
    require_status(formal / "runner-status.txt", "fuzzer_exit_status", "0")

    direct_preflight = ROOT / "results/direct-udp-preflight-jvm512-20261209"
    direct_formal = ROOT / "results/direct-udp-formal-30m-jvm512-20261209"
    direct_replay = ROOT / "results/direct-udp-corpus-replay-20261209"
    require_status(direct_preflight / "runner-status.txt", "fuzzer_exit_status", "0")
    require_status(direct_formal / "runner-status.txt", "fuzzer_exit_status", "0")
    require_status(direct_replay / "runner-status.txt", "fuzzer_exit_status", "0")
    direct_log = (direct_formal / "host-console.log").read_text(errors="replace")
    preflight_log = (direct_preflight / "host-console.log").read_text(errors="replace")
    replay_log = (direct_replay / "host-console.log").read_text(errors="replace")
    if "Done 6181044 runs in 1801 second(s)" not in direct_log:
        raise RuntimeError("accepted direct UDP campaign did not reach 1,800 engine seconds")
    if "kerby_udp_drive: datagrams=6181043 replies=6154623" not in direct_log:
        raise RuntimeError("accepted direct UDP campaign request/reply counters do not match")
    if "kerby_udp_drive: datagrams=196975 replies=195990" not in preflight_log:
        raise RuntimeError("direct UDP preflight did not verify KDC replies")
    if "Done 601 runs in 2 second(s)" not in replay_log or "kerby_udp_drive: datagrams=600 replies=502" not in replay_log:
        raise RuntimeError("fresh direct UDP corpus replay did not complete as recorded")
    if list((direct_formal / "artifacts").glob("*")):
        raise RuntimeError("accepted direct UDP formal run contains crash/timeout artifacts")

    preflight_log = (ROOT / "results/preflight-60s.host-console.log").read_text(errors="replace")
    formal_log = (ROOT / "results/formal-30m.host-console.log").read_text(errors="replace")
    merge_log = (formal / "merge-replay.log").read_text(errors="replace")
    regression_log = (ROOT / "results/regression-known-findings/replay.log").read_text(errors="replace")
    if "INFO:        9 files found" not in preflight_log or "INFO:        9 files found" not in formal_log:
        raise RuntimeError("preflight/formal run did not load the expected nine DER seeds")
    elapsed = re.search(r"Done (\d+) runs in (\d+) second\(s\)", formal_log)
    if not elapsed or int(elapsed.group(2)) < 1800:
        raise RuntimeError("formal Jazzer engine duration is under 1,800 seconds")
    require_status(ROOT / "results/formal-30m.host-time.txt", "exit_status", "0")
    host_elapsed = re.search(r"(?m)^elapsed_seconds=(\d+)$", (ROOT / "results/formal-30m.host-time.txt").read_text())
    if not host_elapsed or int(host_elapsed.group(1)) < 1800:
        raise RuntimeError("outer formal wall time is under 1,800 seconds")
    if "benchmark_filtered_inputs: empty=1, generalized_time_format=146623, asn1_flags_index=314960" not in formal_log:
        raise RuntimeError("formal known-finding exclusion counters do not match the saved log")
    if "MERGE-OUTER: successful" not in merge_log or "merge_exit_status=0" not in merge_log:
        raise RuntimeError("final corpus merge/replay did not succeed")
    if "benchmark_filtered_inputs: empty=1, generalized_time_format=3, asn1_flags_index=1" not in regression_log:
        raise RuntimeError("known-finding regression replay did not match the five saved cases")
    if list((formal / "artifacts").glob("*")):
        raise RuntimeError("accepted formal run contains unexpected crash/timeout artifacts")

    cleanup_path = ROOT / "results/build-evidence/cleanup-evidence.json"
    cleanup = json.loads(cleanup_path.read_text(encoding="utf-8"))
    if cleanup.get("image_tag") != IMAGE_TAG or cleanup.get("image_id") != IMAGE_ID:
        raise RuntimeError("cleanup evidence refers to a different Kerby image")
    if cleanup.get("status") != "removed" or cleanup.get("image_absent_after") is not True:
        raise RuntimeError("final Kerby image has not been removed and verified")
    if cleanup.get("containers_referencing_before") != 0:
        raise RuntimeError("Kerby image still had container references at cleanup")
    return {"formal_execs": int(elapsed.group(1)), "formal_engine_seconds": int(elapsed.group(2))}


def collect_files() -> list[Path]:
    names = ["ACCEPTANCE.md", "DIRECT-DRIVE.md", "Dockerfile", "README.md", "build.sh", "replay.sh", "run.sh", "package.py", "build-tools", "harness", "runner", "seeds", "source", "results"]
    files: list[Path] = []
    for name in names:
        path = ROOT / name
        if not path.exists():
            raise RuntimeError(f"required package path missing: {name}")
        files.extend([path] if path.is_file() else [p for p in path.rglob("*") if p.is_file()])
    return sorted({p for p in files if "__pycache__" not in p.parts and p.suffix != ".pyc"})


def main() -> int:
    metrics = validate()
    files = collect_files()
    manifest = "\n".join(
        f"{sha256(path)}  {path.relative_to(ROOT).as_posix()}" for path in files
    ) + "\n"
    DEST.mkdir(parents=True, exist_ok=True)
    if FINAL_ZIP.exists():
        FINAL_ZIP.unlink()
    with zipfile.ZipFile(FINAL_ZIP, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as archive:
        for path in files:
            archive.write(path, Path(ROOT_NAME) / path.relative_to(ROOT))
        archive.writestr(f"{ROOT_NAME}/MANIFEST.SHA256", manifest)
    with zipfile.ZipFile(FINAL_ZIP) as archive:
        bad = archive.testzip()
        if bad:
            raise RuntimeError(f"ZIP CRC failure: {bad}")
        if any("基准化经验库" in name for name in archive.namelist()):
            raise RuntimeError("central experience library must remain outside the single-protocol ZIP")
    digest = sha256(FINAL_ZIP)
    FINAL_ZIP.with_suffix(FINAL_ZIP.suffix + ".sha256").write_text(
        f"{digest}  {FINAL_ZIP.name}\n", encoding="ascii"
    )
    print(f"PASS: {FINAL_ZIP} ({FINAL_ZIP.stat().st_size} bytes), SHA-256 {digest}")
    print(f"formal: {metrics['formal_execs']} executions in {metrics['formal_engine_seconds']} seconds")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, RuntimeError, ValueError, KeyError, json.JSONDecodeError, zipfile.BadZipFile) as exc:
        print(f"package validation failed: {exc}", file=sys.stderr)
        raise SystemExit(1)
