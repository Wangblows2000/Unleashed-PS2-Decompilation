#!/usr/bin/env python3
"""Function starts for FLYCAST_BLOCKLOG_FN (flycast_blocklog.patch): u32, ascending. usage: blockfn.py OUT.fn ELF [OVERLAY.elf ..]
The .cold functions of ELF (0x40000000..) and the functions of the overlay images (build/overlays/img/*.elf, windows of their own at 0x60000000..)."""
import sys, struct, subprocess
a = set()
for e in sys.argv[2:]:
    for l in subprocess.run(['sh-elf-nm', e], capture_output=True, text=True, check=True).stdout.splitlines():
        f = l.split()
        if len(f) == 3 and f[1] in 'tTwW' and 0x40000000 <= int(f[0], 16) < 0x80000000: a.add(int(f[0], 16))
open(sys.argv[1], 'wb').write(struct.pack('<%dI' % len(a), *sorted(a))); print(len(a), 'functions')
