#!/usr/bin/env python3
"""Dump the game's logical-path -> ONEPS2.AFS file-id table from SLUS_218.46.

Source of truth: GetFileIdByPath (0x004DEE60, src/gameplay/s12_func_004DEE60.cpp) linearly scans
struct {char *name; int id;} D_00811DA0[] until name[0] == 0, comparing with strcmp.
Also dumps the per-language file-id remap used by func_000FE1E0 (src/gameplay/t115_func_000FE1E0.cpp):
language code c (from func_0047DAA0) selects table {s32 from; s32 to;}[count]; id==from -> to.
Usage: afs_pathmap.py SLUS_218.46 OUT.csv [REMAP_OUT.csv]
"""
import csv, struct, sys

TABLE_VA = 0x00811DA0

# lang code -> (table VA, stride, count VA), from func_000FE1E0
REMAP = {1: (0x754BB0, 8, 0x870A04), 2: (0x755BD0, 0x100, 0x870A08), 3: (0x755DD0, 8, 0x870A0C),
         5: (0x756DF0, 8, 0x870A10), 4: (0x757E00, 8, 0x870A14), 6: (0x758E20, 8, 0x870A18)}

def main(elf, out, remap_out=None):
    d = open(elf, 'rb').read()
    phoff = struct.unpack_from('<I', d, 0x1c)[0]; n = struct.unpack_from('<H', d, 0x2c)[0]
    segs = []
    for i in range(n):
        t, off, va, pa, fs, ms = struct.unpack_from('<6I', d, phoff + i * 32)
        if t == 1 and fs: segs.append((va, off, fs))
    def fo(va):
        for v, o, f in segs:
            if v <= va < v + f: return o + va - v
        raise ValueError(hex(va))
    def cstr(va):
        o = fo(va); return d[o:d.index(b'\0', o)].decode('ascii')
    rows = []; p = fo(TABLE_VA)
    while True:
        nva, fid = struct.unpack_from('<Ii', d, p)
        name = cstr(nva)
        if not name: break
        rows.append((name, fid)); p += 8
    with open(out, 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['logical_path', 'afs_index']); w.writerows(rows)
    if remap_out:
        rr = []
        for lang, (tab, stride, cva) in sorted(REMAP.items()):
            n = struct.unpack_from('<i', d, fo(cva))[0]
            for i in range(n):
                a, b = struct.unpack_from('<ii', d, fo(tab + i * stride))
                if a >= 0: rr.append((lang, a, b))
        with open(remap_out, 'w', newline='') as g:
            w = csv.writer(g); w.writerow(['lang_code', 'from_index', 'to_index']); w.writerows(rr)
        print(f'{len(rr)} language remap pairs')
    ids = [r[1] for r in rows]
    print(f'{len(rows)} paths, ids {min(ids)}..{max(ids)}, unique ids {len(set(ids))}')

if __name__ == '__main__':
    main(*sys.argv[1:4])
