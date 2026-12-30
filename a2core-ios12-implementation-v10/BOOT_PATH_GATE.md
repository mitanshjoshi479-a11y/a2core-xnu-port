# A2 Core boot-path gate

This is an implementation checklist, not a bootable image.

## Source-derived board facts
The upstream Linux A2 Core DTS describes:
- `samsung,a2corelte`, `samsung,exynos7870`;
- RAM base `0x40000000`, size `0x3f200000`;
- 540 x 960 display, reserved framebuffer at `0x67000000`;
- Synaptics TD4101 panel;
- touch on I2C6 at `0x4b`, requested bus rate 400 kHz;
- touch IRQ GPA0 line 6, level-low;
- 2.8 V touch supply and F12 clipping maxima X=539, Y=959.

These Linux settings do not establish the XNU boot handoff or prove that registers/interrupts are configured identically at XNU entry.

## Required boot contract
Before any bootable image is attempted, establish:
1. boot stage and kernel entry convention;
2. boot image format and device-tree handoff;
3. exception level, MMU/cache state and physical address;
4. RAM banks, secure carve-outs and reserved regions;
5. GIC version, interrupt controller mapping and EINT demultiplexing;
6. timer source/frequency and early UART;
7. DSI/panel initialization and framebuffer ownership;
8. whether the boot chain accepts a custom kernel and its signing policy.

Do not infer these from a Linux DTS. They require Samsung boot-source analysis and later a physical device.

## Milestones
A. Host tests (this package).
B. Obtain complete, version-matched XNU source and establish a reproducible ARM64 build.
C. Add minimal Exynos platform startup and early console.
D. Validate Samsung boot handoff in a recoverable, non-destructive test setup.
E. Add essential drivers and only then plan hardware boot testing.

No package in this repository is currently safe to flash or boot.
