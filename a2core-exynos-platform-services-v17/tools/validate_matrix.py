import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
items = json.loads(
    (root / "docs/PLATFORM_SERVICE_MATRIX.json").read_text()
)

required = {"service", "status", "evidence", "next_proof"}
assert len(items) == 8

for item in items:
    assert required.issubset(item)
    assert item["evidence"].strip()
    assert item["next_proof"].strip()

header = (root / "include/a2core_platform_services.h").read_text()

for name in (
    "a2core_phys_range",
    "a2core_console_ops",
    "a2core_timer_ops",
    "a2core_irq_ops"
):
    assert name in header

print("PASS: 8 Exynos platform services validated")
print("NOTE: Hardware implementation is not yet verified")
