# A2 Core iOS 12 implementation v10

Adds a source-derived A2 Core board profile, host tests, a conservative XNU source-tree preflight, and GitHub Actions checks. Includes the v9 RMI4/F12 parser/tests if carried forward from the v9 package.

Run:
```sh
make check
python3 tools/xnu_source_preflight.py /path/to/xnu
```

The board constants are reference values from the upstream Linux DTS, not proof of XNU runtime compatibility. The parser's test layout is synthetic and must not be treated as confirmed A2 F12 firmware layout.

This is host-side scaffolding only—not XNU, an iOS userspace, or a boot image. Do not flash it.
