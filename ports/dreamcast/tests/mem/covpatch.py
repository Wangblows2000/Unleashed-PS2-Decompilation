#!/usr/bin/env python3
"""Patch a linked ELF for first-execution function coverage (tests/mem/cov.c).

usage: covpatch.py IN.elf FUNCS.tsv|gametext OUT.elf [--origins game:,vu-generated,multi:] [--exclude NAMES.txt ...]
FUNCS.tsv: census.py --funcs output for IN.elf (address, size, origin, name); 'gametext' instead: every text symbol in
[_dc_gametext_begin, _dc_gametext_end) of IN.elf (the resident game objects; no per-object nm). Every function whose origin starts with
one of the prefixes gets its first 16-bit instruction replaced by `trapa #0xC8`; (address, original instruction) pairs
go into the dc_cov_tab array (.data) of the ELF, sorted by address. Writes OUT.elf and OUT.elf.cov.tsv (index, address,
size, origin, name) for decoding the serial COV lines. --exclude: never arm these names (the link's pinned set,
build/pinned.txt: code that may run with interrupts masked or in an IRQ must not trap). Only .text is armed: .cold
pages are re-read from disc/L2, so a trap there would re-arm on every page-in.
Phase coverage (memory plan item 6, how src/mem/hot.txt was made 2026-12-13): the tree's game link plus
  kos-cc $KOS_CFLAGS -Isrc -DDC_RELEASE -DCOV_NO_HEAP -DCOV_WIN_MS=2000 -DCOV_MAX=6144 -c tests/mem/cov.c -o cov.o
  linked in with -Wl,--wrap=main; covpatch.py ELF gametext ELF.p --exclude build/pinned.txt; coldpack.py, overlays.py
  image and make_gdi.py on the patched ELF; then tests/mem/covphase.py over the pad runs (DR, 0x12 with a run, b19_save)."""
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
    excl = set()
    while '--exclude' in a:
        i = a.index('--exclude'); excl |= {l.strip().lstrip('_') for l in open(a[i + 1]) if l.strip()}; del a[i:i + 2]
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
    if funcs == 'gametext':
        syms = [l.split() for l in subprocess.run([NM, '-S', '--defined-only', inp], capture_output=True, text=True).stdout.splitlines()]
        mk = {p[-1]: int(p[0], 16) for p in syms if len(p) >= 3 and p[-1] in ('_dc_gametext_begin', '_dc_gametext_end')}
        lines = ['%s\t%d\tgame:range\t%s' % (p[0], int(p[1], 16), p[3]) for p in syms if len(p) == 4 and p[2] in 'TtWw'
                 and mk['_dc_gametext_begin'] <= int(p[0], 16) < mk['_dc_gametext_end']]
    else:
        lines = open(funcs).read().splitlines()
    for l in lines:
        addr, size, cat, name = l.rstrip('\n').split('\t')
        addr = int(addr, 16); size = int(size)
        if size < 2 or addr & 1 or not any(cat.startswith(o) for o in origins): continue
        if name.lstrip('_') in excl or cat in ('game:stubs', 'game:fnptr', 'game:wide_ind'): continue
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
