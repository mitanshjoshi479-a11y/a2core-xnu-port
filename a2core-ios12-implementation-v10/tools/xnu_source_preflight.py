#!/usr/bin/env python3
"""Conservative XNU tree presence check; does not compile or boot."""
import argparse
from pathlib import Path
import sys
REQUIRED=("osfmk","bsd","pexpert","libkern","libsa","config","makedefs")
p=argparse.ArgumentParser(description=__doc__)
p.add_argument("xnu_root",type=Path)
a=p.parse_args()
root=a.xnu_root.expanduser().resolve()
missing=[x for x in REQUIRED if not (root/x).exists()]
print("XNU root:",root)
if missing:
 print("INCOMPLETE SOURCE TREE; missing:",", ".join(missing))
 sys.exit(2)
print("Basic source directories present.")
print("Version, ARM64 target, SDK, Exynos support, boot ABI and drivers remain unverified.")
