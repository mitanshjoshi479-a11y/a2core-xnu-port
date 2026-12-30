#!/usr/bin/env python3
from pathlib import Path
import json

root = Path(__file__).resolve().parents[1]
required = [
    root / "README.md",
    root / "EARLY_PLATFORM_SERVICES.md",
    root / "include/a2core_platform_contract.h",
    root / "evidence/known-and-unknown.json",
]
missing = [str(p.relative_to(root)) for p in required if not p.is_file()]
if missing:
    raise SystemExit("Missing package files: " + ", ".join(missing))

data = json.loads((root / "evidence/known-and-unknown.json").read_text())
assert data["platform"].startswith("Samsung Galaxy A2 Core")
assert "UART base address, pinmux, clock, or board routing" in data["must_not_assume"]
header = (root / "include/a2core_platform_contract.h").read_text()
for token in ("A2CORE_UNKNOWN", "uart_register_base", "timer_frequency_hz", "gic_version"):
    assert token in header, f"Missing contract field: {token}"

print("PASS: v15 package structure, evidence boundaries, and early-service contract")
print("NOTE: this is not an XNU build or hardware boot test")
