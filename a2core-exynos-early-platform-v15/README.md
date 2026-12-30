# A2 Core / Exynos 7870 early-platform bring-up plan — v15

This package advances the host-side design from a generic platform scaffold to a concrete, evidence-labelled early-boot work plan.

## Scope
This is **not** a bootable XNU port and does not modify Apple XNU source. It defines the first platform services that would have to exist before an Exynos 7870 XNU kernel could safely proceed:
1. boot handoff contract and memory map validation;
2. minimal serial/console output;
3. architected timer and interrupt-controller integration;
4. platform identity and device-tree discovery.

## Critical constraints
- The public XNU baseline audited so far does not contain Exynos 7870 machine support.
- The A2 Core's actual bootloader handoff format, CPU execution state, exception level, MMU state, and UART wiring are **unknown**.
- A Cortex-A53-capable SoC does not prove that this phone's boot chain can launch an AArch64 kernel.
- Existing Linux device-tree facts are clues, not proof of the bootloader's live state.
- No flashing, partition writes, bootloader changes, or destructive tests are included.

## Status labels
- `SOURCE_EVIDENCE`: found in source or device-tree material already collected.
- `DESIGN_ONLY`: proposed interface; not validated against the XNU checkout.
- `DEVICE_REQUIRED`: cannot be established without the physical A2 Core.
- `BLOCKED`: depends on a prior unknown.

## Next action
Run the included GitHub Actions workflow. A pass validates package structure and evidence labels only. It does not compile XNU or prove bootability.
