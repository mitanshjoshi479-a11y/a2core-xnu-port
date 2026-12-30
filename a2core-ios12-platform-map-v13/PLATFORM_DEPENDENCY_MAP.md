# Platform dependency map — v13

## XNU startup sequence evidence

The public ARM startup implementation exposes the following ordering:
1. Accept and copy `boot_args`.
2. Call early `PE_init_platform(FALSE, args)`.
3. Consume boot-time memory/platform information.
4. Initialize console/printing and related low-level services.
5. Call later `PE_init_platform(TRUE, ...)`.
6. Enter `machine_startup(args)`.

The ARM64 generated-offset source references these boot argument fields:
- `virtBase`
- `physBase`
- `memSize`
- `topOfKernelData`
- `deviceTreeP`
- `deviceTreeLength`
- `bootFlags`

## A2 Core platform work still required

| Area | Known from Linux device tree/source | Still unverified for XNU |
|---|---|---|
| RAM | Board RAM region documented | Actual boot-time map, reservations, page tables |
| CPU | Exynos 7870 / Cortex-A53 | Boot CPU state, secondary CPU startup, coherency |
| Interrupts | GPIO touch IRQ pin and level known | GIC version/state, EINT demux and XNU interrupt controller |
| Timer | SoC has architectural timer support | Counter frequency, event programming, XNU clock integration |
| Console | Board UART exists in Linux source | Bootloader state, UART clock/pins, early XNU console |
| Device tree | Linux DTS describes board | Handoff pointer, format, mapping, lifetime |
| Touch | Synaptics RMI4 I2C address and IRQ known | I2C controller driver, regulator/reset, RMI4 HID integration |

## Gate

Do not implement fake boot argument values or hardcode memory addresses based only on a Linux DTS. A handoff adapter must be based on verified entry-state evidence. No flashing or boot partition modification is part of this stage.
