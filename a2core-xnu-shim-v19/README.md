# A2 Core XNU shim v19

Compile-only adaptation of the J7 XNU payload loader for A2 Core.

A2 candidate XNU RAM window: 0x48000000..0x67000000.
Status storage: 0x46800000, inside the upstream DTS ramoops reservation.
The low RAM area is deliberately kept out of the XNU destination window.

The ADT used by mkpayload.py must declare dram-base=0x48000000 and
dram-size=0x1f000000 for this candidate window.

This is not a bootable image yet. Live bootloader memory placement,
A2 Core ADT correctness, EL1/MMU handoff, GIC, timer, UART and storage
remain unverified. Do not flash this compile artifact.
