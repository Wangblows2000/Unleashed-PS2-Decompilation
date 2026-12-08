#!/usr/bin/env python3
"""Identical-function census of a linked ELF (input: census.py --funcs TSV + the ELF's .text as binary).

usage: dedup.py FUNCS.tsv TEXT.bin TEXT_VMA [--self-lit]
Two functions are mergeable only if their bytes are identical after linking (code + PC-relative literal pools, so
every absolute address they load is the same). --self-lit additionally masks 32-bit words equal to the function's
own PS2 address (the `dc_trace[] = 0x00XXXXXX` debug write of translated functions), i.e. the saving available if
that debug write were dropped. Reports bytes removable per origin (keep one copy per group)."""
import sys, hashlib, collections, re, struct

def main():
    funcs, text, vma = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
    selflit = '--self-lit' in sys.argv
    t = open(text, 'rb').read()
    groups = collections.defaultdict(list); seen = set()
    for l in open(funcs):
        a, sz, cat, name = l.rstrip('\n').split('\t')
        a = int(a, 16); sz = int(sz)
        if a in seen: continue          # alias of an already counted function (same address)
        seen.add(a)
        off = a - vma
        if sz < 4 or off < 0 or off + sz > len(t): continue
        b = bytearray(t[off:off + sz])
        if selflit:
            m = re.match(r'_?func_([0-9A-F]{8})$', name)
            if m:
                own = struct.pack('<I', int(m.group(1), 16))
                i = b.find(own)
                while i >= 0:
                    b[i:i + 4] = b'\0\0\0\0'
                    i = b.find(own, i + 4)
        groups[hashlib.sha1(bytes(b)).digest() + struct.pack('<I', sz)].append((a, sz, cat, name))
    save = collections.defaultdict(int); nf = collections.defaultdict(int); total = 0; ngroups = 0
    big = []
    for k, g in groups.items():
        if len(g) < 2: continue
        ngroups += 1
        for a, sz, cat, name in g[1:]:
            save[cat] += sz; nf[cat] += 1; total += sz
        big.append((g[0][1] * (len(g) - 1), len(g), g[0][1], g[0][3]))
    print('mergeable bytes %d in %d groups%s' % (total, ngroups, ' (self-literal masked)' if selflit else ''))
    for c in sorted(save, key=lambda c: -save[c]): print('  %-30s %10d bytes %6d functions' % (c, save[c], nf[c]))
    print('largest groups (saved, copies, size, example):')
    for s, n, sz, name in sorted(big, reverse=True)[:10]: print('  %8d %4d %6d %s' % (s, n, sz, name))

if __name__ == '__main__':
    main()
