# A2 Core iOS 12 touch-port status — v6

**State: source-level candidate only; not buildable/bootable evidence.**

Completed in this package:
- Pinned the API audit to public IOHIDFamily tag `IOHIDFamily-1090.220.12`.
- Confirmed `handleStop`, usage-pair fallback, protected `dispatchEvent`, digitizer event construction, and collection-child APIs in that source.
- Updated the adapter to emit a parent collection with one child per active contact and one-shot release children.
- Corrected contact pressure semantics to use tip pressure for an active finger and set aggregate parent fields.
- Added a static source-shape validator.
- Passed a host C++ syntax-only check using minimal mock IOKit declarations; this checks C++ syntax only, not Apple's real headers, ABI, symbols or build settings.

Not completed:
- Exact IOHIDFamily-to-iOS-12.5.6/XNU-4903.272.5 release pairing.
- Compile/link against the target iOS kernel headers, symbols and build settings.
- IOKit matching dictionary, driver registration, transport integration, and RMI4/F12 parser.
- Confirmed F12 contact IDs/capacity and runtime coordinate orientation.
- Hardware testing. The A2 Core device is not currently available for testing.
- XNU build, boot, or iOS userspace.

**No flashing, partition changes, or device-side boot attempts are part of this package.**
