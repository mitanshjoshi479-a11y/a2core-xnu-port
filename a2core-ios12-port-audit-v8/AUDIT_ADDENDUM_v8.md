# A2 Core iOS 12 Port — Audit v8
## RMI4/F12 transport-to-HID integration findings

**Status: source-audit and interface-design notes only. This is not a driver, kernel, ROM, boot image, or validated build.**

Audit date: 2026-12-29

## 1. New A2-specific finding

The Samsung A2 Core kernel source contains a dedicated Synaptics RMI4 Function 12 report path in:

`drivers/input/touchscreen/synaptics_td4x00/synaptics_i2c_rmi.c`

Public source:
https://github.com/FAISAL-AHAMED-1/android_kernel_samsung_a2corelte/blob/main/drivers/input/touchscreen/synaptics_td4x00/synaptics_i2c_rmi.c

The visible F12 report path establishes these facts:

- The handler uses `fhandler->num_of_data_points` as its configured maximum contact count.
- It obtains the F12 data base from `fhandler->full_addr.data_base`.
- It uses `extra_data->data1_offset` to locate the Data 1 object records.
- If Data 15 is configured, it reads the attention bitmap and uses it to limit the highest contact index processed.
- It preserves the previous highest active contact index so that contacts can be released correctly.
- Each object record has an `object_type_and_status` field and separate X/Y low/high bytes.
- Coordinates are assembled as 16-bit values and checked against the configured sensor maxima.
- The Linux driver reports each contact through multitouch slots and explicitly releases all contacts when no objects remain.

These findings are grounded in the A2 Samsung source's `synaptics_rmi4_f12_abs_report()` implementation. They do **not** establish that the A2 panel firmware uses every optional F12 field or that the Linux driver's configuration can be copied unchanged into XNU.

## 2. Important unknowns — do not hardcode yet

The following still require direct inspection of the complete A2 source definitions and/or firmware-derived register descriptors:

1. Exact byte size and member offsets of `struct synaptics_rmi4_f12_finger_data`.
2. Exact enum values accepted as active finger states by this A2 driver.
3. Configured `num_of_data_points` for the A2 panel.
4. Whether Data 15 is enabled, its size, and its offset.
5. Whether width, pressure, or other optional fields are enabled and valid.
6. Coordinate orientation and any flip/transform settings for the shipping panel.
7. Exact F12 query/control/data register descriptors produced at probe time.

**Do not assume a universal 8-byte record, ten contacts, a fixed pressure byte, or fixed F12 register offsets.** RMI4 F12 layouts are descriptor/configuration dependent. The A2 driver's own structure definitions and probe-time descriptor setup must be treated as authoritative.

## 3. Proposed architecture boundary

Keep the transport/parser independent from IOHID event creation:

`A2 I2C controller + interrupt`
→ `RMI4 page/register transport`
→ `F01 attention/status handling`
→ `F12 descriptor-driven Data 1/Data 15 parser`
→ `normalized contact frame`
→ `XNU IOHID digitizer collection builder`
→ `IOHIDEventService dispatch`

The normalized contact frame should contain only validated values:
- stable slot/path identifier;
- contact state (present / absent);
- X and Y in the panel's native coordinate range;
- optional width/pressure only when the actual descriptor proves those fields exist.

The parser should return a complete frame or an error. On transport or parse failure, it must not fabricate coordinates or report stale contacts as newly active. A separate explicit release path is needed for device stop/reset so the HID side cannot leave contacts stuck.

## 4. HID event mapping notes

The previously audited IOHIDFamily source shows that digitizer events use the transducer ID as a multitouch path identifier and that the event driver builds a parent collection with child transducer events.

For the A2 port:
- Use the contact slot/path as the transducer identifier, after confirming the intended uniqueness and reuse semantics.
- Emit one child event per currently active contact.
- Emit the appropriate out-of-range/release transition for contacts that disappeared.
- Set parent aggregate fields consistently with the children.
- Do not map unverified RMI pressure/width fields to HID pressure.
- Keep `dispatchEvent` behind the IOHID adapter layer; the transport must not call HID APIs directly.

Reference source:
https://github.com/apple-oss-distributions/IOHIDFamily/tree/IOHIDFamily-1090.220.12

The exact pairing of this IOHIDFamily release with iOS 12.5.6's XNU `4903.272.5~1` remains unproven.

## 5. Next static engineering tasks

1. Obtain the full A2 source file and header set, then locate the F12 contact structure definition, status constants, probe-time F12 descriptor setup, and maximum-contact configuration.
2. Extract a field-offset table from `sizeof`/`offsetof` definitions and compile-time assertions, not guesses.
3. Implement a host-testable parser using an explicitly supplied descriptor/configuration object.
4. Add test vectors for no contacts, one contact, multiple contacts, disappearing contacts, out-of-range coordinates, truncated records, and malformed Data 15 bitmaps.
5. Only after parser tests pass, adapt normalized frames to the existing v6 HID event adapter.
6. Compile against the exact target XNU/IOHID headers and exports once a matching source set is established.

## 6. Validation status

| Item | Status |
|---|---|
| A2 F12 report-flow source located | Reviewed |
| Data 1 / optional Data 15 flow | Identified |
| Status + X/Y field use | Identified |
| Exact structure byte offsets | Not yet verified |
| Exact contact capacity | Not yet verified |
| F12 descriptor values | Not yet verified |
| Parser implementation | Not yet written |
| HID integration compile | Not done |
| Hardware test | Not available |
| XNU build / boot | Not done |

## 7. Safety and scope

This package is documentation only. It performs no device operations and contains no flashing instructions. Do not use it as a bootable artifact. The A2 Core device is not currently available for hardware validation, so all device-specific runtime assumptions remain untested.
