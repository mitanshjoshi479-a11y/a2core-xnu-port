#!/usr/bin/env python3
"""Static source-shape audit only; this is not a compiler or runtime test."""
from pathlib import Path
import sys

if len(sys.argv) != 3:
    raise SystemExit("usage: python3 tools/validate_adapter.py <xnu-root> <iohidfamily-root>")

xnu = Path(sys.argv[1])
hid = Path(sys.argv[2])
required_xnu = [xnu / "osfmk", xnu / "bsd"]
required_hid = [
    hid / "IOHIDFamily/AppleEmbeddedHIDEventService.h",
    hid / "IOHIDFamily/IOHIDEventService.h",
    hid / "IOHIDFamily/IOHIDEventService.cpp",
    hid / "IOHIDFamily/IOHIDEvent.h",
    hid / "IOHIDFamily/IOHIDEvent.cpp",
    hid / "IOHIDFamily/IOHIDEventDriver.cpp",
]
missing = [str(p) for p in required_xnu + required_hid if not p.exists()]
if missing:
    print("MISSING SOURCE PATHS:")
    print("\n".join(missing))
    raise SystemExit(2)

checks = {
    "IOHIDEventService.h": ["handleStop", "dispatchEvent(IOHIDEvent", "getPrimaryUsagePage", "getPrimaryUsage"],
    "IOHIDEventService.cpp": ["IOHIDEventService::getDeviceUsagePairs", "getPrimaryUsagePage()", "getPrimaryUsage ()"],
    "IOHIDEvent.h": ["digitizerEvent(", "appendChild(IOHIDEvent *childEvent)"],
    "IOHIDEventDriver.cpp": ["kIOHIDEventFieldDigitizerCollection", "collectionEvent->appendChild(event)", "dispatchEvent(collectionEvent)"],
}
errors=[]
for name, needles in checks.items():
    path = hid / "IOHIDFamily" / name
    content = path.read_text(errors="replace")
    for needle in needles:
        if needle not in content:
            errors.append(f"{path}: missing expected API/pattern: {needle}")

adapter = Path(__file__).resolve().parents[1]
header = (adapter / "A2CoreTouchHIDAdapter.h").read_text()
source = (adapter / "A2CoreTouchHIDAdapter.cpp").read_text()
for needle in ["handleStop(IOService *provider)", "getPrimaryUsagePage()", "getPrimaryUsage()"]:
    if needle not in header:
        errors.append(f"adapter header: missing {needle}")
for needle in ["collection->appendChild(child)", "dispatchEvent(collection)", "kIOHIDEventFieldDigitizerButtonMask"]:
    if needle not in source:
        errors.append(f"adapter source: missing {needle}")

if errors:
    print("STATIC AUDIT FAILED:")
    print("\n".join(errors))
    raise SystemExit(1)
print("STATIC AUDIT PASSED: expected source files and API patterns were found.")
print("This is not a compile, link, ABI, boot, or hardware test.")
