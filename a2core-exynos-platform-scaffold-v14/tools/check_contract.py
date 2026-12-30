from pathlib import Path
root = Path(__file__).resolve().parents[1]
header = (root / "include/a2core_platform_contract.h").read_text()
readme = (root / "README.md").read_text()
contract = (root / "PLATFORM_CONTRACT.md").read_text()
required = ["A2CORE_RAM_BASE", "A2CORE_RAM_DT_SIZE", "A2CORE_FB_BASE",
            "A2CORE_I2C6_BASE", "A2CORE_TOUCH_I2C_ADDR",
            "A2CORE_TOUCH_MAX_X", "A2CORE_TOUCH_MAX_Y",
            "A2CORE_EVIDENCE_TARGET_VERIFIED"]
missing = [x for x in required if x not in header]
assert not missing, f"Missing symbols: {missing}"
assert "not a bootable XNU port" in readme
assert "A2 Core handoff unknown" in contract
assert "boot-chain evidence (blocking)" in (root / "platform/IMPLEMENTATION_TODO.md").read_text()
print("PASS: v14 scaffold structure and evidence guardrails")
print("NOTE: this does not compile XNU or validate target hardware.")
