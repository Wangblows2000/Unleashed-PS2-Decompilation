#!/usr/bin/env python3
"""Extract the PS2 data window [0x600000, 0x9A6980) from SLUS_218.46 for the SH-4 MMU mapping.
Bytes past the file image (bss/overlay areas) are zero; mapped at the same virtual addresses.
usage: make_psdata.py ELF OUT       raw image (build/psdata.bin: gamelink reads it for vtables / code pointers / data shadows)
       make_psdata.py --z RAW OUT --fnptr GAME_ELF
                                    DCZ1 disc file (PSDATA.BIN, read by dc_disc_read_file_z) with the code pointers patched
Code pointers (vtables, callback tables: the words tools/gamelink.py lists in build/game/fnptr.c's game_fnptr) are
rewritten here to the SH-4 addresses of the linked game, not at boot: fnptr.c's game_fnptr is compiled into the
non-loaded section .fnptr_build (Makefile), so the linker itself resolves every entry (--wrap included) and the table
costs no resident RAM. The entries are applied exactly as the former boot loop in dc_psmem.c did: {at, fn} pairs up to
{0, 0}, at >= 0x6FF000 (the mapped text-page data; below is the never-mapped MIPS text). PSDATA.BIN therefore belongs
to ONE link: the Makefile makes it depend on the ELF; any relink (tools/prof/mkgdi.sh) must rerun this step."""
import os, struct, sys, zlib
WIN_LO, WIN_HI = 0x00600000, 0x009A6980
TEXT_PAGE_DATA = 0x006FF000    # dc_psmem.c: [0x6FF000, 0x700000) is the first mapped window page

def fnptr_table(elf):
    """(at, fn) pairs of the linked ELF's .fnptr_build section, up to the {0, 0} terminator"""
    d = open(elf, 'rb').read()
    if d[:4] != b'\x7fELF' or d[5] != 1: raise SystemExit(f'make_psdata: {elf}: not a little-endian ELF')
    shoff, = struct.unpack_from('<I', d, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    strs = sh[shstrndx]
    name = lambda x: d[strs[4] + x[0]:d.index(b'\0', strs[4] + x[0])].decode()
    sec = [x for x in sh if name(x) == '.fnptr_build']
    if not sec: raise SystemExit(f'make_psdata: {elf} has no .fnptr_build section (fnptr.o not built by the Makefile rule, or the link\n'
                                 '  lacks -Wl,-u,_game_fnptr and --gc-sections dropped it)')
    off, size, flags = sec[0][4], sec[0][5], sec[0][2]
    if flags & 2: raise SystemExit('make_psdata: .fnptr_build is SHF_ALLOC: the table would be resident')
    out = []
    for k in range(0, size - 7, 8):
        at, fn = struct.unpack_from('<II', d, off + k)
        if not at: return out
        out.append((at, fn))
    raise SystemExit('make_psdata: .fnptr_build has no {0, 0} terminator')

def patch(img, table):
    n = 0
    for at, fn in table:
        if at < TEXT_PAGE_DATA: continue           # the boot loop skipped these too
        if at & 3 or not WIN_LO <= at < WIN_LO + len(img) - 3: raise SystemExit(f'make_psdata: fnptr entry {at:#x} outside the window')
        if not struct.unpack_from('<I', img, at - WIN_LO)[0]: raise SystemExit(f'make_psdata: fnptr word {at:#x} is zero in the image')
        if not (0x8C010000 <= fn < 0x8D000000 or 0x40000000 <= fn < 0x80000000):   # resident P1 RAM or .cold VMA
            raise SystemExit(f'make_psdata: fnptr entry {at:#x} -> {fn:#x} is no SH-4 function address')
        struct.pack_into('<I', img, at - WIN_LO, fn); n += 1
    return n

def write(out, data):   # new file, then rename: never rewrites a hard-linked copy (cp -al disc trees) in place
    open(out + '.tmp', 'wb').write(data); os.replace(out + '.tmp', out)

if sys.argv[1] == '--z':
    # DCZ1 (dc_disc_read_file_z): 'DCZ1', u32 raw size, u32 deflate size, u32 0, raw deflate. 3.83 MB -> 0.74 MB; the
    # loader inflates while the rest is read (docs/GDROM.md: boot read time on hardware ~3.2 s -> ~1.0 s).
    if len(sys.argv) != 6 or sys.argv[4] != '--fnptr': raise SystemExit(__doc__)
    img = bytearray(open(sys.argv[2], 'rb').read())
    if img[:4] == b'DCZ1': raise SystemExit('make_psdata --z: input is already DCZ1 (expected the raw image)')
    tab = fnptr_table(sys.argv[5]); n = patch(img, tab)
    co = zlib.compressobj(9, zlib.DEFLATED, -15)
    z = co.compress(img) + co.flush()
    assert zlib.decompress(z, -15) == img
    write(sys.argv[3], b'DCZ1' + struct.pack('<III', len(img), len(z), 0) + z)
    print(f'psdata DCZ1 {16 + len(z)} bytes (raw {len(img)}); {n} of {len(tab)} code pointers patched from {sys.argv[5]}')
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
write(out, img)
print(f'psdata {len(img)} bytes window {WIN_LO:#x}-{WIN_HI:#x}')
