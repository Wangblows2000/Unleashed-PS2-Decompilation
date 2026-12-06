#!/usr/bin/env python3
"""Textual call-closure survey from root functions (no compile). Counts C vs asm-fallback vs missing
(not decompiled: CRI/Havok/SDK). Function pointers stored in data are not followed (underestimate)."""
import os, re, sys
sys.path.insert(0, os.path.dirname(__file__))
from gamelink import index, addr_of, SRC
by_addr, names, sdk = index()
ident = re.compile(r'\b(func_[0-9A-F]{8}|[A-Za-z_]\w*_[0-9A-F]{8}|[A-Z]\w+)\b')
want = list(sys.argv[1:]); seen = set(); c = asm = 0; miss = {}; sizes = {'c': 0, 'asm': 0}
while want:
    s = want.pop()
    if s in seen: continue
    seen.add(s); a = addr_of(s, names)
    if a is None: continue
    if a in sdk: continue
    fs = by_addr.get(a)
    if not fs: miss[s] = a; continue
    t = open(fs[0], errors='replace').read()
    isasm = '/asm/' in fs[0] or 'asm void' in t or 'asm int' in t
    if isasm: asm += 1
    else: c += 1
    for m in set(ident.findall(t)):
        if m != s and addr_of(m, names) is not None: want.append(m)
print(f'reached C {c}, asm {asm}, missing {len(miss)}')
lo = sorted(miss.values())
bands = {}
for a in lo: bands[a >> 20] = bands.get(a >> 20, 0) + 1
print('missing by MB:', {hex(k << 20): v for k, v in sorted(bands.items())})
open(os.path.join(os.path.dirname(__file__), '..', 'build', 'closure_missing.txt'), 'w').write(''.join(f'{v:08X} {k}\n' for k, v in sorted(miss.items(), key=lambda x: x[1])))
