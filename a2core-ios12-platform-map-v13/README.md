# A2 Core XNU platform map v13

This is a source-level platform dependency inventory for the public XNU baseline `xnu-4903.270.47`. It is not an Exynos driver, kernel build, boot image, or proof of iOS bootability.

## Confirmed source observations
- `osfmk/arm/arm_init.c` copies the incoming `boot_args`, calls `PE_init_platform(FALSE, args)`, initializes console/platform services, calls `PE_init_platform(TRUE, ...)`, and enters `machine_startup(args)`.
- `osfmk/arm64/genassym.c` emits offsets for `virtBase`, `physBase`, `memSize`, `topOfKernelData`, `deviceTreeP`, `deviceTreeLength`, and `bootFlags`.
- `makedefs/MakeInc.def` lists ARM64 machine configurations but no Exynos 7870.

These are concrete integration dependencies. The A2 bootloader handoff values and platform implementation remain unknown.

## Run
`python3 a2core-ios12-platform-map-v13/tools/platform_map_audit.py /path/to/xnu`

The script checks that the expected source hooks and boot argument fields are present. It does not infer their runtime values.
