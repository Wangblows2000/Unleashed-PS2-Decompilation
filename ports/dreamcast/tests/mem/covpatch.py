#!/usr/bin/env python3
"""Patch a linked ELF for first-execution function coverage (tests/mem/cov.c).

usage: covpatch.py IN.elf FUNCS.tsv OUT.elf [--origins game:,vu-generated,multi:]
FUNCS.tsv: census.py --funcs output for IN.elf (address, size, origin, name). Every function whose origin starts with
one of the prefixes gets its first 16-bit instruction replaced by `trapa #0xC8`; (address, original instruction) pairs
go into the dc_cov_tab array (.data) of the ELF, sorted by address. Writes OUT.elf and OUT.elf.cov.tsv (index, address,
size, origin, name) for decoding the serial COV lines."""
import sys, struct, subprocess, os, re

READELF = os.environ.get('READELF', 'sh-elf-readelf')
NM = os.environ.get('NM', 'sh-elf-nm')
TRAPA = 0xC300 | 0xC8
MAGIC = 0xC0DEC0DE

def sections(elf):
    out = {}
    for l in subprocess.run([READELF, '-SW', elf], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', l)
        if m: out[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16))
    return out

def main():
    a = sys.argv[1:]
    inp, funcs, outp = a[0], a[1], a[2]
    origins = ['game:', 'vu-generated', 'multi:']
    if '--origins' in a: origins = a[a.index('--origins') + 1].split(',')
    sec = sections(inp)
    tva, toff, tsz = sec['.text']
    dva, doff, dsz = sec['.data']
    tab = None
    for l in subprocess.run([NM, inp], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] in ('_dc_cov_tab', 'dc_cov_tab'): tab = int(p[0], 16)
    if tab is None: sys.exit('dc_cov_tab not found')
    img = bytearray(open(inp, 'rb').read())
    tab_off = doff + tab - dva
    if struct.unpack_from('<I', img, tab_off)[0] != MAGIC: sys.exit('dc_cov_tab magic missing')
    # capacity from the symbol size
    cap = None
    for l in subprocess.run([NM, '-S', inp], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 4 and p[3] in ('_dc_cov_tab', 'dc_cov_tab'): cap = (int(p[1], 16) // 4 - 2) // 2
    sel = {}
    for l in open(funcs):
        addr, size, cat, name = l.rstrip('\n').split('\t')
        addr = int(addr, 16); size = int(size)
        if size < 2 or addr & 1 or not any(cat.startswith(o) for o in origins): continue
        if not (tva <= addr < tva + tsz): continue
        sel.setdefault(addr, (size, cat, name))
    ents = sorted(sel.items())
    if len(ents) > cap: sys.exit('too many functions %d > %d' % (len(ents), cap))
    struct.pack_into('<I', img, tab_off + 4, len(ents))
    with open(outp + '.cov.tsv', 'w') as f:
        for i, (addr, (size, cat, name)) in enumerate(ents):
            o = toff + addr - tva
            orig = struct.unpack_from('<H', img, o)[0]
            if orig == TRAPA: sys.exit('already patched at %08x' % addr)
            struct.pack_into('<H', img, o, TRAPA)
            struct.pack_into('<II', img, tab_off + 8 + i * 8, addr, orig)
            f.write('%d\t%08x\t%d\t%s\t%s\n' % (i, addr, size, cat, name))
    open(outp, 'wb').write(img)
    os.chmod(outp, 0o755)
    print('patched %d functions (%d bytes of code), table capacity %d' % (len(ents), sum(s for _, (s, _, _) in ents), cap))

if __name__ == '__main__':
    main()
