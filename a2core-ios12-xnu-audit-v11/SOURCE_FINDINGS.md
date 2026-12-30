# Source findings — v11

## Verified against public XNU tag `xnu-4903.270.47`

`makedefs/MakeInc.def` declares:
- `SUPPORTED_ARCH_CONFIGS := X86_64 X86_64H ARM ARM64`
- `SUPPORTED_ARM64_MACHINE_CONFIGS = S5L8960X T7000 T7001 S8000 S8001 T8010 T8011 BCM2837`

The same file declares a finite list of ARM64 machine configurations. `EXYNOS7870` is not present.

The `osfmk/arm/arm_init.c` source contains an ARM64 conditional include for `pexpert/arm64/boot.h`, confirming that the ARM initialization path is not simply an x86-only tree. However, this does not supply an Exynos platform implementation.

## iOS 12.5.6 target distinction

The published kernel-version record for iOS 12.5.6 identifies:
`xnu-4903.272.5~1/RELEASE_ARM64_T7000`

The public tag audited here is `xnu-4903.270.47`, so it is only a nearby baseline. It is not the exact iOS 12.5.6 source revision. `T7000` is an Apple platform identifier; it cannot be reused as an Exynos 7870 board identifier.

## Consequence

Do not start by changing a build string to `EXYNOS7870` and assuming a working kernel. First map all platform-specific dependencies:
- boot arguments and entry contract
- physical memory and reserved regions
- page size and MMU/TCR assumptions
- exception vectors and CPU bring-up
- GIC version, distributor/redistributor layout and interrupt routing
- architectural timers and clock sources
- UART and panic/debug output
- cache coherency and SMP topology
- device tree or equivalent platform description
- storage and root filesystem path

The known A2 Linux device-tree data is useful as hardware documentation, but it is not an XNU platform driver or a bootloader contract.
