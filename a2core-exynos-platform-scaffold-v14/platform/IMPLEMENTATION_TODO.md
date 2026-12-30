# Implementation TODO

## Phase A — boot-chain evidence (blocking)
- [ ] Establish whether the boot chain supports AArch64 kernel entry.
- [ ] Record bootloader version and documented handoff format.
- [ ] When the A2 Core is available, collect boot arguments and device tree read-only.
- [ ] Identify reserved-memory nodes and validate the physical memory map.

## Phase B — early platform bring-up
- [ ] Verify UART node, clock, pinmux, and baud configuration.
- [ ] Identify GIC/EINT mapping and IRQ routing.
- [ ] Identify architected timer availability and frequency.
- [ ] Confirm MMIO ranges and mapping attributes.

## Phase C — peripherals
- [ ] Verify I2C6 clock/reset/pinctrl and interrupt details.
- [ ] Audit exact Synaptics RMI4 function descriptors and F12 report layout.
- [ ] Verify firmware provenance and redistribution constraints.
- [ ] Establish framebuffer format, ownership, and panel initialization path.

Do not mark a task complete based on guessed register values or synthetic test layouts.
