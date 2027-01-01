import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
p = json.loads((root / "docs/BOARD_PROFILE.json").read_text())

assert p["codename"] == "a2corelte"
m = p["memory"]
base, size, end = (int(m[k], 16) for k in ("base", "size", "end_exclusive"))
assert base == 0x40000000
assert size == 0x3f200000
assert base + size == end

for r in p["reserved"]:
    rb, rs = int(r["base"], 16), int(r["size"], 16)
    assert base <= rb and rb + rs <= end

fb = p["framebuffer"]
assert fb["base"] == "0x67000000"
assert fb["width"] * fb["height"] * fb["bytes_per_pixel"] == int("1fa400", 16)
assert fb["stride"] == fb["width"] * fb["bytes_per_pixel"]

t = p["touchscreen"]
assert (t["bus"], t["address"], t["max_x"], t["max_y"]) == ("I2C6", "0x4b", 539, 959)
assert t["interrupt_gpio"] == "GPA0-6"
assert p["console"]["device"] == "serial2"
assert p["unverified"]

h = (root / "include/a2core_board_profile.h").read_text()
for symbol in ("A2CORE_RAM_BASE", "A2CORE_FB_BASE", "A2CORE_TOUCH_I2C_ADDRESS"):
    assert symbol in h

print("PASS: A2 Core v18 board profile")
print("PASS: RAM and reserved ranges are internally consistent")
print("PASS: framebuffer and touchscreen data validated")
print("NOTE: GIC, timer, UART registers and live handoff remain unverified")
