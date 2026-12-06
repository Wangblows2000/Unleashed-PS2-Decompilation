#!/usr/bin/env python3
"""Extract the PS2 data window [0x600000, 0x9A6980) from SLUS_218.46 for the SH-4 MMU mapping.
Bytes past the file image (bss/overlay areas) are zero. Output is raw; mapped at the same virtual addresses."""
import struct, sys
WIN_LO, WIN_HI = 0x00600000, 0x009A6980
elf, out = sys.argv[1], sys.argv[2]
d = open(elf, 'rb').read()
phoff, = struct.unpack_from('<I', d, 0x1C); phnum, = struct.unpack_from('<H', d, 0x2C)
img = bytearray(WIN_HI - WIN_LO)
for i in range(phnum):
    t, off, va, pa, fsz, msz = struct.unpack_from('<6I', d, phoff + 32 * i)
    if t != 1 or not fsz: continue
    lo, hi = max(va, WIN_LO), min(va + fsz, WIN_HI)
    if lo < hi: img[lo - WIN_LO:hi - WIN_LO] = d[off + lo - va:off + hi - va]
open(out, 'wb').write(img)
print(f'psdata {len(img)} bytes window {WIN_LO:#x}-{WIN_HI:#x}')
