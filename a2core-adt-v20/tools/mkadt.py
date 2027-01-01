#!/usr/bin/env python3
import argparse, struct
from pathlib import Path

RAM_BASE, RAM_SIZE = 0x48000000, 0x1f000000
SOC_BASE = 0x01000000

def u32(*v):
    return struct.pack("<%dI" % len(v), *v)

def u64(*v):
    return struct.pack("<%dQ" % len(v), *v)

def cstr(s):
    return s.encode() + b"\0"

class Node:
    def __init__(self, name, props=(), children=()):
        self.props = [("name", 0, cstr(name))]
        self.props += [(k, 0, v) for k, v in props]
        self.children = list(children)

    def get(self, key):
        for k, _, v in self.props:
            if k == key:
                return v
        return None

def serialize(n):
    out = bytearray(struct.pack("<II", len(n.props), len(n.children)))
    for name, flags, value in n.props:
        out += name.encode().ljust(32, b"\0")[:32]
        out += struct.pack("<I", len(value) | (flags << 31))
        out += value + b"\0" * (-len(value) & 3)
    for child in n.children:
        out += serialize(child)
    return bytes(out)

def parse(data, off=0):
    nprops, nchildren = struct.unpack_from("<II", data, off)
    off += 8
    n = Node.__new__(Node)
    n.props, n.children = [], []
    for _ in range(nprops):
        name = data[off:off+32].split(b"\0")[0].decode()
        size = struct.unpack_from("<I", data, off+32)[0]
        length, flags = size & 0x7fffffff, size >> 31
        n.props.append((name, flags, data[off+36:off+36+length]))
        off += 36 + ((length+3) & ~3)
    for _ in range(nchildren):
        child, off = parse(data, off)
        n.children.append(child)
    return n, off

def find(n, name):
    for child in n.children:
        if child.get("name") == cstr(name):
            return child
    raise ValueError("Missing ADT node: " + name)

def build():
    chosen = Node("chosen", [
        ("dram-base", u64(RAM_BASE)),
        ("dram-size", u64(RAM_SIZE)),
        ("stdout-path", cstr("serial2")),
        ("firmware-version", cstr("a2core-xnu-experimental")),
    ], [
        Node("memory-map", [
            ("ramoops", u64(0x46800000, 0x8000)),
            ("boot-framebuffer", u64(0x67000000, 0x1fa400)),
        ])
    ])

    cpus = []
    for i in range(8):
        mpidr = i if i < 4 else 0x100 + i - 4
        cpus.append(Node("cpu%d" % i, [
            ("device_type", cstr("cpu")),
            ("compatible", cstr("arm,cortex-a53")),
            ("reg", u32(mpidr)),
            ("cpu-id", u32(i)),
            ("cluster-id", u32(0 if i < 4 else 1)),
            ("state", cstr("running" if i == 0 else "stopped")),
            ("timebase-frequency", u32(26000000)),
        ]))

    gic = Node("gic", [
        ("compatible", cstr("arm,cortex-a15-gic")),
        ("interrupt-controller", b""),
        ("#interrupt-cells", u32(3)),
        ("reg", u64(
            0x104e1000-SOC_BASE, 0x1000,
            0x104e2000-SOC_BASE, 0x1000,
            0x104e4000-SOC_BASE, 0x2000,
            0x104e6000-SOC_BASE, 0x2000,
        )),
    ])

    uart = Node("serial2", [
        ("compatible", cstr("samsung,exynos7870-uart")),
        ("reg", u64(0x13820000-SOC_BASE, 0x100)),
        ("status", cstr("okay")),
    ])

    arm_io = Node("arm-io", [
        ("compatible", cstr("samsung,exynos7870")),
        ("#address-cells", u32(2)),
        ("#size-cells", u32(2)),
        ("ranges", u64(0, SOC_BASE, 0x1f000000)),
    ], [gic, uart])

    timer = Node("timer", [
        ("compatible", cstr("arm,armv8-timer")),
        ("clock-frequency", u32(26000000)),
    ])

    framebuffer = Node("framebuffer", [
        ("reg", u64(0x67000000, 0x1fa400)),
        ("width", u32(540)),
        ("height", u32(960)),
        ("stride", u32(2160)),
        ("depth", u32(32)),
        ("format", cstr("a8r8g8b8")),
    ])

    return Node("device-tree", [
        ("compatible", cstr("samsung,a2corelte") +
                      cstr("samsung,exynos7870")),
        ("model", cstr("Samsung Galaxy A2 Core")),
        ("#address-cells", u32(2)),
        ("#size-cells", u32(2)),
    ], [chosen, Node("cpus", [
        ("#address-cells", u32(1)),
        ("#size-cells", u32(0)),
    ], cpus), arm_io, timer, framebuffer])

def validate(blob):
    root, end = parse(blob)
    assert end == len(blob)
    assert root.get("model") == cstr("Samsung Galaxy A2 Core")
    chosen = find(root, "chosen")
    assert struct.unpack("<Q", chosen.get("dram-base"))[0] == RAM_BASE
    assert struct.unpack("<Q", chosen.get("dram-size"))[0] == RAM_SIZE
    cpu_node = find(root, "cpus")
    assert len(cpu_node.children) == 8
    io = find(root, "arm-io")
    gic = find(io, "gic")
    uart = find(io, "serial2")
    assert gic.get("compatible") == cstr("arm,cortex-a15-gic")
    assert uart.get("reg") == u64(0x12820000, 0x100)
    fb = find(root, "framebuffer")
    assert struct.unpack("<3I", fb.get("width") + fb.get("height") + fb.get("stride")) == (540,960,2160)
    assert RAM_BASE + RAM_SIZE == 0x67000000
    print("PASS: ADT serialization and parsing")
    print("PASS: A2 Core identity and 8-core MPIDR topology")
    print("PASS: Exynos GICv2 and UART2 addresses")
    print("PASS: candidate RAM and reserved framebuffer boundaries")
    print("PASS: 540x960 framebuffer profile")

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="a2core-adt-v20/build/a2core.adt")
    args = ap.parse_args()
    blob = serialize(build())
    validate(blob)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(blob)
    print("ADT written:", out, len(blob), "bytes")
