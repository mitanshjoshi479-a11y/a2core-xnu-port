import struct
import sys
from pathlib import Path

p = Path(sys.argv[1])
d = p.read_bytes()

def fail(s):
    raise SystemExit("FAIL: " + s)

if len(d) < 32:
    fail("file too small")

magic, cpu, sub, typ, ncmds, cmdsize, flags, reserved = struct.unpack_from("<IiiIIIII", d)
if magic != 0xfeedfacf:
    fail("not a little-endian 64-bit Mach-O")
if cpu != 0x0100000c:
    fail("not ARM64")
if typ != 2:
    fail("not MH_EXECUTE")
if 32 + cmdsize > len(d):
    fail("load commands exceed file")

off = 32
segments = []
entry = None

for _ in range(ncmds):
    cmd, size = struct.unpack_from("<II", d, off)
    if size < 8 or off + size > 32 + cmdsize:
        fail("invalid load command")

    if cmd == 0x19:
        if size < 72:
            fail("short segment command")
        name = d[off+8:off+24].split(b"\0")[0].decode(errors="replace")
        vm, vs, fo, fs, maxp, prot, ns, sf = struct.unpack_from("<QQQQIIII", d, off+24)
        if fo + fs > len(d):
            fail(name + " file range exceeds kernel")
        segments.append((name, vm, vs, fo, fs, prot))

    elif cmd == 0x80000028 and size >= 24:
        entry = struct.unpack_from("<Q", d, off+8)[0]

    elif cmd == 5:
        q = off + 8
        while q + 8 <= off + size:
            flavour, count = struct.unpack_from("<II", d, q)
            q += 8
            n = count * 4
            if q + n > off + size:
                break
            if flavour == 6 and n >= 272:
                entry = struct.unpack_from("<Q", d, q+256)[0]
                break
            q += n

    off += size

if not segments:
    fail("no 64-bit segments found")

if entry is not None and not any(
    vm <= entry < vm + vs and prot & 4
    for name, vm, vs, fo, fs, prot in segments
):
    fail("entry point is outside executable segments")

print("ARM64 MH_EXECUTE:", p, "bytes:", len(d))
print("Segments:", len(segments))
for name, vm, vs, fo, fs, prot in segments:
    aligned = [x for x in (4096, 16384)
               if vm % x == 0 and (vs == 0 or vs % x == 0)]
    print(f"{name:16} VM=0x{vm:x} size=0x{vs:x} file=0x{fo:x}+0x{fs:x} aligned={aligned}")

print("Entry:", hex(entry) if entry is not None else "not exposed")
print("Structural check passed; this does not prove bootability.")
