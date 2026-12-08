#!/usr/bin/env python3
"""Extract the PS2 data window [0x600000, 0x9A6980) from SLUS_218.46 for the SH-4 MMU mapping.
Bytes past the file image (bss/overlay areas) are zero; mapped at the same virtual addresses.
usage: make_psdata.py ELF OUT       raw image (build/psdata.bin: gamelink reads it for vtables / code pointers / data shadows)
       make_psdata.py --z RAW OUT   DCZ1 disc file (PSDATA.BIN, read by dc_disc_read_file_z)"""
import struct, sys, zlib
WIN_LO, WIN_HI = 0x00600000, 0x009A6980
if sys.argv[1] == '--z':
    # DCZ1 (dc_disc_read_file_z): 'DCZ1', u32 raw size, u32 deflate size, u32 0, raw deflate. 3.83 MB -> 0.74 MB; the
    # loader inflates while the rest is read (docs/GDROM.md: boot read time on hardware ~3.2 s -> ~1.0 s).
    img = open(sys.argv[2], 'rb').read()
    if img[:4] == b'DCZ1': raise SystemExit('make_psdata --z: input is already DCZ1 (expected the raw image)')
    co = zlib.compressobj(9, zlib.DEFLATED, -15)
    z = co.compress(img) + co.flush()
    assert zlib.decompress(z, -15) == img
    open(sys.argv[3], 'wb').write(b'DCZ1' + struct.pack('<III', len(img), len(z), 0) + z)
    print(f'psdata DCZ1 {16 + len(z)} bytes (raw {len(img)})')
    raise SystemExit(0)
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
