# A2 Core XNU boot-contract audit v12

Read-only source audit for early ARM64 startup expectations. This is not an XNU build, bootloader adapter, kernel image, or proof of bootability.

The ARM initialization path uses `arm_init(boot_args *args)`, includes an ARM64 boot header, and calls `machine_startup(args)`. ARM64 generated offsets refer to fields in `struct boot_args`. Therefore a compatible boot handoff is required; generic ARM64 support is not sufficient.

Run:
`python3 a2core-ios12-boot-contract-v12/tools/audit_boot_contract.py /path/to/xnu`

The public tag `xnu-4903.270.47` is a nearby baseline, not verified as the exact iOS 12.5.6 source `4903.272.5~1`. No A2 Core bootloader handoff or Exynos platform support has been proven. Do not flash or modify boot/recovery partitions.
