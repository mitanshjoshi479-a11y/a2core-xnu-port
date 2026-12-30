# Early platform services

## 1. Boot handoff (BLOCKED / DEVICE_REQUIRED)
Before calling platform initialization, an Exynos port must establish:
- entry address and CPU mode / exception level;
- whether MMU and caches are enabled;
- physical-to-virtual mapping assumptions;
- usable RAM ranges and reserved regions;
- device-tree pointer, length, and format;
- boot arguments and command-line source.

Do not translate Linux `bootargs` or a guessed Samsung boot structure into XNU `boot_args` without evidence. The exact handoff must be observed from the real boot chain or authoritative bootloader source.

## 2. Console (DESIGN_ONLY / DEVICE_REQUIRED)
A console is required for useful early diagnostics. The UART controller, register mapping, clock, pin mux, baud configuration, and electrical routing must be established first. No UART address is asserted by this package.

Bring-up order:
1. identify a documented UART in the SoC and board sources;
2. trace its clock and pinmux;
3. confirm board routing from schematics or read-only device inspection;
4. implement a minimal polling transmitter only after register semantics are verified;
5. test on hardware with a suitable serial interface.

## 3. Timer (BLOCKED)
Determine which timer is available at the chosen exception level:
- ARM architected generic timer, or
- a Samsung/Exynos-specific timer.

Verify frequency, counter access permissions, interrupt number, and interrupt-controller routing. Do not assume Linux's selected clocksource maps directly to XNU's expected timer interface.

## 4. Interrupt controller (BLOCKED)
Identify the exact GIC generation and compatible string, distributor/redistributor or CPU-interface layout, interrupt IDs, trigger types, and secure/non-secure access policy. The phone's live firmware configuration must be checked before writing an XNU interrupt-controller driver.

## 5. Device-tree discovery (SOURCE_EVIDENCE, details incomplete)
The known Linux DTS material identifies the Synaptics TD4101 panel and RMI4 touch controller, but that does not establish XNU-compatible interrupt, GPIO, regulator, or clock services. Keep device-tree parsing separate from driver binding.

## Exit criteria for first real platform milestone
- authoritative boot handoff documented;
- safe RAM map validated;
- early console emits a known marker;
- timer reads a stable counter;
- interrupt controller can deliver a harmless test interrupt;
- all tests are read-only/non-destructive.
