# Source audit — v6 candidate

## Pinned public source examined

- Repository: `apple-oss-distributions/IOHIDFamily`
- Tag: `IOHIDFamily-1090.220.12`
- Relevant files: `IOHIDFamily/AppleEmbeddedHIDEventService.h/.cpp`, `IOHIDFamily/IOHIDEventService.h/.cpp`, `IOHIDFamily/IOHIDEvent.h/.cpp`, `IOHIDFamily/IOHIDEventTypes.h`, and `IOHIDFamily/IOHIDEventDriver.cpp`.
- Tag browser: https://github.com/apple-oss-distributions/IOHIDFamily/tree/IOHIDFamily-1090.220.12

## Confirmed API facts from that tag

1. `AppleEmbeddedHIDEventService` derives from `IOHIDEventService` and exposes `handleStart(IOService *)`; it does not add a touch-specific dispatch helper.
2. `IOHIDEventService` declares `handleStop(IOService *)`, `getPrimaryUsagePage()`, `getPrimaryUsage()`, and protected `dispatchEvent(IOHIDEvent *, IOOptionBits)`.
3. `IOHIDEventService::getDeviceUsagePairs()` builds the default usage-pair from the primary usage page and usage when the provider has no usage-pairs property. Digitizer page `0x0D`, touch-screen usage `0x04` is therefore the intended service identity in this candidate.
4. `IOHIDEvent::digitizerEvent()` stores the transducer ID in `transducerIndex`; the source comment identifies this as the multitouch path ID. `IOHIDEvent::appendChild()` supports parent/child collections.
5. `IOHIDEventDriver.cpp` creates a parent digitizer collection, appends per-transducer children, aggregates touch/range/event masks and centroid, then dispatches the parent. The v6 adapter mirrors this general event shape.

## Pairing caveat

The XNU tag previously identified for this project is `xnu-4903.270.47` (commit `494ffe1c29d37ca720c37328feb83069c9641b67`). iOS 12.5.6 is reported as XNU `4903.272.5`. The IOHIDFamily tag above is a period-appropriate public source revision, but this audit has **not** established an Apple release manifest proving it is the exact IOHIDFamily build paired with iOS 12.5.6 / XNU 4903.272.5. Do not call it an exact pair.

## What this audit does not prove

- No compile or link against the actual iOS 12 kernel headers/exports has been performed.
- No proof that the candidate class is loadable as a kernel extension in the target iOS environment.
- No proof of A2 Core Synaptics F12 report layout, contact capacity, slot-ID range, or firmware availability.
- No I2C, GPIO, interrupt, clock, reset, power, display, boot-chain, or hardware test is implemented here.
- This source package is not an iOS kernel, boot image, ROM, or flashable artifact.
