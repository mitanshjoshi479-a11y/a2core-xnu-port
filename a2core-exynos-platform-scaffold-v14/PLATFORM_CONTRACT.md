# Exynos 7870 platform contract (v14)

| Subsystem | Current evidence | State |
|---|---|---|
| CPU | Exynos 7870 Cortex-A53 / ARMv8-capable | Boot mode unknown |
| RAM | Linux DT region `0x40000000` + `0x3f200000` | Reservations unknown |
| Boot handoff | XNU ARM64 `boot_args` fields audited in v12/v13 | A2 Core handoff unknown |
| Console | No verified UART configuration | Blocked |
| Interrupts | No complete GIC/EINT route map | Blocked |
| Timer | No validated XNU timer source | Blocked |
| I2C6 | Base `0x13890000`; register offsets known from Linux driver | Clock/reset/IRQ incomplete |
| Touch | Synaptics RMI4 at `0x4b`; 540×960 bounds | Exact report format incomplete |
| Display | 540×960 and framebuffer region reported | Panel init/handoff incomplete |

Every MMIO region must eventually have a verified origin, size, access width, mapping
attributes, clock/reset state, and interrupt mapping. A source-level address alone
is not sufficient evidence.
