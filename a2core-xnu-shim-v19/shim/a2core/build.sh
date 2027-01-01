#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p outxnu
: "${CC:=aarch64-linux-gnu-gcc}"
: "${LD:=aarch64-linux-gnu-ld}"
: "${OBJCOPY:=aarch64-linux-gnu-objcopy}"
CFLAGS="-c -O2 -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -fno-pie -nostdlib -fno-asynchronous-unwind-tables -mgeneral-regs-only -march=armv8-a -Wall -Wextra -Werror"
"$CC" $CFLAGS xnu_boot.S -o outxnu/xnu_boot.o
"$CC" $CFLAGS xnu_boot.c -o outxnu/xnu_boot_c.o
"$CC" $CFLAGS ../fdt.c -o outxnu/fdt.o
"$LD" -static -T xnu_boot.ld --build-id=none outxnu/xnu_boot.o outxnu/xnu_boot_c.o outxnu/fdt.o -o outxnu/xnu_boot.elf
"$OBJCOPY" -O binary outxnu/xnu_boot.elf outxnu/Image
python3 - <<'PY2'
from pathlib import Path
import struct
p = Path("outxnu/Image").read_bytes()
assert p[56:60] == b"ARMd", "Samsung ARM64 Image magic missing"
assert struct.unpack_from("<Q", p, 8)[0] == 0x205000
assert len(p) <= 0x10000, "Image overlaps embedded payload offset"
print(f"PASS: A2 Core ARM64 shim Image: {len(p)} bytes")
PY2
