# A2 Core iOS 12 / XNU port — source gate v11

This package adds a reproducible source-configuration audit. It does **not** build XNU, produce an iOS image, or prove that iOS can boot on the Galaxy A2 Core.

## Key finding

The public Apple XNU tag `xnu-4903.270.47` declares these values in `makedefs/MakeInc.def`:

- `SUPPORTED_ARCH_CONFIGS := X86_64 X86_64H ARM ARM64`
- `SUPPORTED_ARM64_MACHINE_CONFIGS = S5L8960X T7000 T7001 S8000 S8001 T8010 T8011 BCM2837`

This means the source has ARM64 architecture support, but it does **not** list Exynos 7870 as a supported ARM64 machine. The iOS 12.5.6 kernel string is reported as `xnu-4903.272.5~1/RELEASE_ARM64_T7000`; that is an Apple T7000 platform, not Exynos 7870. A2 Core support would require a new machine/platform layer and compatible build inputs. Merely changing `MACHINE_CONFIGS` to a new name will not implement the missing platform code.

The tag's README is stale/incomplete about architecture support: the build definitions are the stronger evidence for the actual declared architecture and machine lists.

## What this package checks

`tools/audit_xnu_source.py` reads the checked-out XNU source and verifies:
1. ARM64 is listed in supported architectures.
2. The ARM64 machine list is present.
3. `T7000` is listed.
4. `EXYNOS7870` is not already listed (expected for this baseline).
5. The source tree has core directories used by the existing preflight.

It emits a concise report and exits successfully only when the expected baseline facts are found. It is an audit, not a compile test.

## Run locally

From the repository root after adding this package:

```sh
python3 a2core-ios12-xnu-audit-v11/tools/audit_xnu_source.py /path/to/xnu
```

## Important blockers still open

- Exact public source matching `4903.272.5~1` has not been verified. `xnu-4903.270.47` is a nearby public tag, not an exact match.
- Apple iOS SDK / private build inputs are not included.
- A2 Core needs an Exynos 7870 platform expert, boot handoff contract, interrupt controller integration, timer/clock setup, UART/debug path, memory map and device drivers.
- The A2 Core bootloader's ability to hand off a suitable 64-bit environment to a custom kernel has not been established.
- No iOS userland, launchd, frameworks, drivers or signed boot chain is provided by XNU source alone.

## Safety / validation boundary

This project is at source-audit stage. Do not flash experimental kernels or modify boot/recovery partitions based on these files. Hardware validation can begin later with read-only observations and a controlled recovery plan.
