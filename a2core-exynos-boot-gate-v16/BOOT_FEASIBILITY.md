# Boot feasibility gate

## Gate A — CPU execution state
The Exynos 7870 contains ARMv8-capable Cortex-A53 cores, but this alone does not prove the phone's boot chain can enter an AArch64 kernel. Required evidence:
- kernel entry CPU state and exception level;
- execution width (AArch32 or AArch64);
- MMU and cache state;
- documented transition responsibility (bootloader or kernel entry stub).

If the boot chain only transfers control in AArch32 and cannot be configured to enter AArch64, the proposed ARM64 XNU baseline cannot run through that handoff. Do not infer the answer from Android's 32-bit userspace or Linux kernel build alone.

## Gate B — handoff structure
Obtain the actual handoff contract from authoritative bootloader source/documentation or read-only observation on the device. Required:
- entry register values;
- device-tree pointer and length (or other firmware table);
- physical memory map including reserved regions;
- boot arguments;
- cache/MMU state.

Do not assume Linux `bootargs` are the XNU `boot_args` structure.

## Gate C — minimum platform services
Only after A and B are established:
1. early console with verified UART/pinmux/clock;
2. stable timer source and frequency;
3. exact GIC version, register layout, and interrupt routing;
4. memory allocator-safe physical map;
5. platform device-tree parsing.

## Current status
`BLOCKED_DEVICE_REQUIRED`: no physical A2 Core is currently available, and the live boot handoff is not established. Host-side source work can continue, but claiming an actual boot path would be premature.
