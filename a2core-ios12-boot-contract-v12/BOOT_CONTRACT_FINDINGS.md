# Boot-contract findings — v12

The audited XNU ARM startup path accepts `boot_args *`, includes an ARM64 boot header, and passes the arguments to `machine_startup(args)`. ARM64 generated assembly offsets reference `struct boot_args` fields such as `topOfKernelData` and `bootFlags`.

Unknown A2 Core handoff facts:
1. Actual bootloader and CPU execution state (AArch64 or AArch32).
2. Kernel entry address and register arguments.
3. MMU/cache state and translation regime.
4. Physical RAM map and reserved regions at handoff.
5. Device-tree pointer, format and lifetime.
6. UART/debug output availability.
7. Interrupt controller and timer state.
8. CPU topology and secondary CPU release.

Linux device-tree data documents hardware but does not prove bootloader handoff compatibility. These unknowns require read-only device observation or authoritative bootloader source before implementing an adapter.
