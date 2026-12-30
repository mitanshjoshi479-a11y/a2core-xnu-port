#!/usr/bin/env python3
"""Audit the declared architecture/machine support in a public XNU checkout."""
from pathlib import Path
import re
import sys

def assignment(text: str, name: str):
    match = re.search(rf"^\s*{re.escape(name)}\s*:?=\s*(.*?)\s*$", text, re.M)
    if not match:
        return None
    return match.group(1).split()

def main():
    if len(sys.argv) != 2:
        print(f"usage: {sys.argv[0]} /path/to/xnu", file=sys.stderr)
        return 2
    root = Path(sys.argv[1]).resolve()
    defs = root / "makedefs" / "MakeInc.def"
    if not defs.is_file():
        print(f"FAIL: missing {defs}")
        return 2
    text = defs.read_text(errors="replace")
    archs = assignment(text, "SUPPORTED_ARCH_CONFIGS")
    machines = assignment(text, "SUPPORTED_ARM64_MACHINE_CONFIGS")
    if not archs or not machines:
        print("FAIL: architecture or ARM64 machine declarations not found")
        return 2

    required_dirs = ["osfmk", "bsd", "pexpert", "libkern", "libsa", "config", "makedefs"]
    missing = [d for d in required_dirs if not (root / d).is_dir()]
    checks = {
        "ARM64 architecture declared": "ARM64" in archs,
        "ARM64 machine list declared": bool(machines),
        "Apple T7000 machine declared": "T7000" in machines,
        "Exynos 7870 absent from baseline machine list": "EXYNOS7870" not in machines,
        "core XNU source directories present": not missing,
    }
    print("XNU source configuration audit")
    print(f"Source: {root}")
    print(f"Supported architectures: {' '.join(archs)}")
    print(f"Supported ARM64 machines: {' '.join(machines)}")
    for label, ok in checks.items():
        print(f"{'PASS' if ok else 'FAIL'}: {label}")
    if missing:
        print("Missing source directories: " + ", ".join(missing))
    # The expected result deliberately confirms that Exynos support is absent.
    return 0 if all(checks.values()) else 1

if __name__ == "__main__":
    raise SystemExit(main())
