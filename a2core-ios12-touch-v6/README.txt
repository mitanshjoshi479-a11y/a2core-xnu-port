A2 Core iOS 12 touch HID adapter — v6 research candidate

This ZIP contains a source-level adapter proposal, not a kernel, ROM, boot image, or APK.

Source audit target: apple-oss-distributions/IOHIDFamily tag IOHIDFamily-1090.220.12.
Exact pairing with iOS 12.5.6's XNU 4903.272.5 remains unproven.

Before any integration, the adapter still needs compilation against the intended
iOS 12 kernel headers/exports and integration with a validated A2 RMI4/F12
transport. Hardware-specific contact IDs, maximum contacts and firmware are
not confirmed.

Static validator usage:
  python3 tools/validate_adapter.py <xnu-source-root> <iohidfamily-source-root>

The validator checks source presence and API text only. It does not compile or
prove runtime correctness.
