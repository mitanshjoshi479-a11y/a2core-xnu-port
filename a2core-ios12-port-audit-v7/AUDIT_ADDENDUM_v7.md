# A2 Core iOS 12/XNU Port — Audit Addendum v7

Date: 2026-12-29
Status: research/audit only. This is not a kernel, driver binary, ROM, boot image, or flashing package.

## 1. Corrected target identification

iOS 12.5.6 (build 16H71) reports Darwin 18.7.0 and kernel version `xnu-4903.272.5~1/RELEASE_ARM64_T7000`. The `~1` build suffix and `ARM64_T7000` platform identifier are part of the reported kernel identity. `ARM64_T7000` is an Apple target identifier, not an Exynos 7870 target.

The public XNU source tag previously found (`xnu-4903.270.47`) is not an exact match for `4903.272.5~1`. No exact public XNU source tag for `4903.272.5~1` has been verified in this audit. Do not relabel the nearest public tag as the exact iOS 12.5.6 source.

## 2. A2 Core touch hardware facts from upstream DTS

Reference: Linux upstream `arch/arm64/boot/dts/exynos/exynos7870-a2corelte.dts`.

- Device: Samsung Galaxy A2 Core / `a2corelte`, Exynos 7870.
- Touch transport: Synaptics RMI4 over I2C (`compatible = "syna,rmi4-i2c"`).
- Controller bus: `&i2c6`.
- 7-bit I2C address: `0x4b`.
- Requested bus maximum: 400 kHz (`samsung,i2c-max-bus-freq = <400000>`).
- Interrupt: GPA0-6, level-low (`interrupts = <6 IRQ_TYPE_LEVEL_LOW>`), configured as EINT in pinctrl.
- Touch supply: `vdd_ldo35`, fixed at 2.8 V.
- Reset delay: 200 ms; startup delay: 200 ms.
- RMI function nodes: F01 at function number 0x01 and F12 at 0x12.
- F12 coordinate clipping: X high 539, Y high 959; panel active dimensions 540 x 960.
- Reported physical panel dimensions: 62 x 110 mm.

These are upstream device-tree declarations, not live electrical measurements or proof that a specific handset revision has identical hardware. The interrupt's GPIO line number is not itself a GIC interrupt ID. The complete Exynos external-interrupt routing, pending/clear semantics, and runtime controller clock configuration still need a separate source-level audit.

## 3. IOHIDFamily adapter status

The v6 adapter was audited against public `IOHIDFamily-1090.220.12` source. The previous source inspection found relevant protected lifecycle/event methods and digitizer-event construction patterns. A host syntax-only check using mock IOKit declarations was reported as passing.

This does not establish:

- that `IOHIDFamily-1090.220.12` is the exact IOHIDFamily release paired with iOS 12.5.6 / XNU 4903.272.5~1;
- that the adapter compiles or links against the target kernel headers, exports, ABI, and build flags;
- that the adapter is registered/matched as an IOKit service;
- that the RMI4/F12 transport, query/command handling, interrupt path, contact parsing, and firmware handling work;
- that event semantics match the target iOS userspace expectations.

Keep v6 marked as a source-level candidate only. Do not call it a working touch driver.

## 4. Major architecture/platform gap

The iOS 12.5.6 kernel identity is `ARM64_T7000`; A2 Core is Exynos 7870. Even though Exynos 7870 CPUs support AArch64, that does not make Apple's T7000 kernel platform code compatible with Exynos. A genuine port would need substantial platform adaptation: boot entry and memory map, exception vectors, interrupt controller, timer, SMP, MMU/cache setup, clocks/resets, power management, serial/debug, storage/root device, display, I2C/GPIO, and the userspace/launch environment.

XNU source alone is not iOS. A kernel build or a successful adapter compile would not prove a bootable iOS system.

## 5. Local repository status known from user-provided terminal output

- Repository remote: `https://github.com/mitanshjoshi479-a11y/a2core-xnu-port.git`.
- v6 folder extracted under `~/a2core-xnu-port/a2core-ios12-touch-v6/`.
- `git status --short` showed `?? a2core-ios12-touch-v6/` (untracked).
- `~/a2core-xnu-port/xnu` did not contain `osfmk/` or `bsd/`.
- `~/j7velte-ios-reference/xnu` also did not contain `osfmk/` or `bsd/`.
- No local directory named `IOHIDFamily` was found in the searched home-directory depth.
- No commit or push of v6 has been confirmed.

## 6. Next engineering gates (safe, non-device steps)

1. Establish a complete public XNU source checkout and record its exact tag/commit; keep the iOS target version and source version distinct.
2. Establish the IOHIDFamily source tag/commit and prove or explicitly mark release pairing unknown.
3. Build an API compatibility matrix using actual target headers where available; do not rely on mock declarations as compile proof.
4. Implement and separately test an RMI4/F12 parser against captured or synthetic protocol data before connecting it to IOKit event dispatch.
5. Audit Exynos7870 startup/platform prerequisites and produce a feasibility report before attempting any kernel build.
6. Only after a credible platform foundation exists should any boot-chain research be considered. No partition writes or device flashing are authorized by this audit.

## 7. References

- iOS 12.5.6 kernel version listing: https://theapplewiki.com/wiki/XNU
- Apple XNU repository: https://github.com/apple-oss-distributions/xnu
- Apple IOHIDFamily repository: https://github.com/apple-oss-distributions/IOHIDFamily
- A2 Core upstream DTS: https://github.com/torvalds/linux/blob/master/arch/arm64/boot/dts/exynos/exynos7870-a2corelte.dts
- A2 Core upstream DTS patch discussion: https://lkml.iu.edu/2505.0/00257.html

## Final status

**Not buildable/bootable evidence.** This addendum corrects target identification and consolidates the verified A2 touch hardware facts and outstanding engineering gates. No kernel, ROM, boot image, or APK is produced.
