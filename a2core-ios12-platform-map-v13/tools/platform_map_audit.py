#!/usr/bin/env python3
"""Audit XNU ARM startup hooks and boot_args fields without modifying source."""
from pathlib import Path
import re
import sys

def load(root, rel):
    p = root / rel
    return p.read_text(errors="replace") if p.is_file() else ""

def main():
    if len(sys.argv) != 2:
        print(f"usage: {sys.argv[0]} /path/to/xnu", file=sys.stderr)
        return 2
    root = Path(sys.argv[1]).resolve()
    arm = load(root, "osfmk/arm/arm_init.c")
    gen = load(root, "osfmk/arm64/genassym.c")
    defs = load(root, "makedefs/MakeInc.def")
    if not arm or not gen or not defs:
        print("FAIL: required XNU source files are missing")
        return 2

    fields = ["virtBase", "physBase", "memSize", "topOfKernelData",
              "deviceTreeP", "deviceTreeLength", "bootFlags"]
    results = {
        "arm_init accepts boot_args": bool(re.search(r"arm_init\s*\(\s*boot_args\s*\*", arm)),
        "boot arguments copied into stable storage": "const_boot_args = *args" in arm,
        "platform expert early initialization": "PE_init_platform(FALSE, args)" in arm,
        "platform expert later initialization": "PE_init_platform(TRUE" in arm,
        "machine_startup handoff": "machine_startup(args)" in arm,
        "ARM64 machine list declared": "SUPPORTED_ARM64_MACHINE_CONFIGS" in defs,
    }
    for f in fields:
        results[f"genassym exports boot_args field {f}"] = bool(
            re.search(r"offsetof\s*\(\s*struct\s+boot_args\s*,\s*" + re.escape(f) + r"\s*\)", gen)
        )

    print("XNU ARM64 platform dependency audit")
    print(f"Source: {root}")
    for label, ok in results.items():
        print(f"{'PASS' if ok else 'FAIL'}: {label}")
    print("\nA2 Core values are not inferred by this audit. Bootloader handoff, memory map, device tree, and platform services must be verified independently.")
    return 0 if all(results.values()) else 1

if __name__ == "__main__":
    raise SystemExit(main())
