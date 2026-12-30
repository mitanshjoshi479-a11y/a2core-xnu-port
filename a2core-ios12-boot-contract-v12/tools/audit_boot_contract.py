#!/usr/bin/env python3
"""Read-only audit of ARM64 boot-contract evidence in an XNU source tree."""
from pathlib import Path
import re
import sys

def main():
    if len(sys.argv) != 2:
        print(f"usage: {sys.argv[0]} /path/to/xnu", file=sys.stderr)
        return 2
    root = Path(sys.argv[1]).resolve()
    if not root.is_dir():
        print(f"FAIL: missing source directory: {root}")
        return 2

    def files(name):
        return list(root.rglob(name))

    arm_files = files("arm_init.c")
    gen_files = files("genassym.c")
    headers = [p for p in files("boot.h") if "arm64" in str(p).lower()]
    arm = "\n".join(p.read_text(errors="replace") for p in arm_files)
    gen = "\n".join(p.read_text(errors="replace") for p in gen_files)
    hdr = "\n".join(p.read_text(errors="replace") for p in headers)
    makeinc = root.joinpath("makedefs/MakeInc.def").read_text(errors="replace") if root.joinpath("makedefs/MakeInc.def").is_file() else ""

    checks = {
        "ARM initialization source found": bool(arm_files),
        "ARM64 boot header found": bool(headers),
        "boot_args referenced by ARM init": "boot_args" in arm,
        "arm_init accepts boot_args pointer": bool(re.search(r"arm_init\s*\(\s*boot_args\s*\*", arm)),
        "machine_startup handoff referenced": "machine_startup(args)" in arm,
        "generated offsets reference struct boot_args": bool(re.search(r"offsetof\s*\(\s*struct\s+boot_args", gen)),
        "ARM64 machine configuration list present": "SUPPORTED_ARM64_MACHINE_CONFIGS" in makeinc,
        "ARM64 header references boot_args": "boot_args" in hdr,
    }
    print("A2 Core XNU boot-contract source audit")
    print(f"Source: {root}")
    for label, ok in checks.items():
        print(f"{'PASS' if ok else 'FAIL'}: {label}")
    for p in headers[:8]:
        print(f"ARM64 boot header candidate: {p.relative_to(root)}")
    if not all(checks.values()):
        print("Audit incomplete: inspect source layout; no platform conclusion can be drawn.")
        return 1
    print("Interpretation: XNU has a structured ARM64 boot_args handoff. This does not prove the A2 Core bootloader supplies it.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
