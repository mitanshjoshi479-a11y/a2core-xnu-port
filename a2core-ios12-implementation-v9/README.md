# A2 Core iOS 12 implementation v9 — RMI4/F12 parser foundation

This is the first implementation-oriented code component, not another audit-only document.

## What is implemented
- A descriptor-driven, host-testable RMI4 F12 Data 1 parser.
- Optional Data 15 attention bitmap support.
- Explicit coordinate bounds checking.
- Explicit malformed/truncated input errors.
- Inactive slots represented in each returned frame so a future HID layer can emit releases.
- Unit tests for multiple contacts, disappearance, truncated buffers, coordinate bounds, and invalid layouts.
- GitHub Actions workflow for host compilation and tests.

## Critical limitation
The test descriptor in `tests/test_f12_parser.c` is synthetic test data. It is **not** claimed to match the actual A2 panel's F12 record stride, field offsets, status encoding, Data 15 layout, or contact capacity.

Before connecting this parser to the A2 hardware driver, those values must be extracted from the exact A2 Synaptics driver structures and runtime descriptor setup. No kernel APIs are called here.

## What this does not do
- It does not compile XNU.
- It does not contain a Samsung I2C6 transport or interrupt driver.
- It does not register an IOKit service.
- It does not create a boot image or iOS userspace.
- It must not be flashed or treated as a bootable artifact.

## Local host test
```sh
cc -std=c11 -Wall -Wextra -Werror -pedantic \
  rmi4/a2_rmi4_f12_parser.c tests/test_f12_parser.c -o test_f12_parser
./test_f12_parser
```
