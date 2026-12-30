#!/usr/bin/env python3
from pathlib import Path
import json

root = Path(__file__).resolve().parents[1]
e = json.loads((root / "boot_evidence.json").read_text())
required = [
    "execution_state", "exception_level", "kernel_entry", "fdt_address",
    "fdt_size", "ram_base", "ram_size", "mmu_state_known",
    "cache_state_known", "authoritative_source"
]
missing = [k for k in required if k not in e]
if missing:
    raise SystemExit("FAIL: missing evidence keys: " + ", ".join(missing))

print("PASS: boot evidence record is structurally complete")
ready = (
    e["execution_state"] == "AARCH64"
    and e["exception_level"] in ("EL1", "EL2")
    and isinstance(e["kernel_entry"], int) and e["kernel_entry"] > 0
    and isinstance(e["ram_size"], int) and e["ram_size"] > 0
    and e["mmu_state_known"] and e["cache_state_known"]
    and e["authoritative_source"]
)
if ready:
    print("ELIGIBILITY: evidence meets the preliminary ARM64 handoff gate")
else:
    print("ELIGIBILITY: BLOCKED_DEVICE_REQUIRED — required live boot facts remain unknown")
