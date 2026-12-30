# A2 Core Exynos 7870 boot feasibility gate — v16

v15 defined the early services. v16 turns the unknown boot prerequisites into a strict, machine-checkable gate and provides a small platform bring-up interface skeleton.

## What changed
- `boot_evidence.schema.json` defines the minimum boot facts needed before attempting XNU integration.
- `validate_boot_evidence.py` rejects missing or guessed values. Unknown values are valid as a record, but the gate correctly remains BLOCKED.
- `a2core_early_platform.h` describes the future platform-service boundary without inventing hardware addresses.
- `BOOT_FEASIBILITY.md` explains the AArch64 decision gate and safe evidence collection.

## Honest status
The default evidence file intentionally records unknown device-specific facts. Therefore the workflow should pass its package checks while reporting that hardware bring-up is blocked. This is expected, not a failure.

This package is not an XNU kernel, does not patch Apple source, and does not claim the A2 Core boot chain can launch AArch64 code. No flashing or destructive action is included.
