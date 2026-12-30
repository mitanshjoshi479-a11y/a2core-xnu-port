# A2 Core / Exynos 7870 XNU platform scaffold — v14

This is a platform-integration scaffold, **not a bootable XNU port**. It does not
patch Apple's XNU source or claim Exynos 7870 support.

## Source-derived hardware facts
- Samsung Galaxy A2 Core SM-A260G (`a2corelte`), Exynos 7870.
- Linux DT RAM region: base `0x40000000`, size `0x3f200000`; reserved regions may reduce usable RAM.
- Display: 540×960; reported framebuffer region `0x67000000`, size `540*960*4`.
- Synaptics RMI4 touch at I2C address `0x4b`; I2C6 base `0x13890000`; requested bus rate 400 kHz.
- Linux driver register offsets: IICCON 0x00, IICSTAT 0x04, IICADD 0x08, IICDS 0x0c, IICLC 0x10.
- Touch coordinate bounds: X 0..539, Y 0..959.

These are source observations, not live measurements or proof of XNU compatibility.

## Blocking unknowns
1. Whether the boot chain can enter an AArch64 kernel.
2. Actual boot arguments and device-tree handoff.
3. Physical/virtual mappings and reserved memory.
4. UART console, pinmux, and clocks.
5. GIC/EINT routing and timer source.
6. Exynos clock/reset/power-domain initialization.
7. Exact RMI4 F12 report layout and firmware provenance.

## Order of work
Boot-chain evidence → early console → memory/timer/interrupts → I2C → touch → display.
Do not attempt to boot this scaffold. It contains no flashing or partition-writing scripts.
