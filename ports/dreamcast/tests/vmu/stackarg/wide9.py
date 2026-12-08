#!/usr/bin/env python3
# usage: python3 tests/vmu/stackarg/wide9.py SNAPDIR (or build/game) > list.tsv   (SNAPDIR/objs.list)
# Callers: python3 tools/... or the MIPS jal scan; a row matters only when a translated unit calls it (universal ABI).
# decomp (GCC-compiled) definitions linked in a snapshot whose SH-4 signature puts int args beyond slot 8 or float args
# beyond fr11 on the stack; translated callers pass only 8 int + 8 float args (universal ABI) -> the callee reads garbage.
import re, os, sys
SNAP = sys.argv[1]; REPO = '/home/wobbles/Desktop/unleashedps2/repo'
DEF = re.compile(r'extern\s+"C"\s+([\w\s\*&:<>]+?)\b(\w+)\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*\{')
FLT = re.compile(r'^\s*(const\s+)?(f32|float)\b(?!\s*\*)')
W64 = re.compile(r'^\s*(const\s+)?(u64|s64|f64|double|unsigned\s+long\s+long|long\s+long)\b(?!\s*\*)')
out = []
for p in open(os.path.join(SNAP, 'objs.list')).read().split():
    rel = p.split('/build/game/obj/', 1)[1]
    if rel.startswith(('asm/', 'bin2asm/', 'hw/', 'ti/')) or '/mips2c/' in rel: continue
    src = os.path.join(REPO, 'src', rel[:-2])
    if not os.path.exists(src): continue
    t = open(src, errors='replace').read()
    for m in DEF.finditer(t):
        ps = [x.strip() for x in m.group(3).split(',') if x.strip() and x.strip() != 'void']
        ni = nf = 0
        for x in ps:
            if FLT.match(x): nf += 1
            elif W64.match(x): ni += 2
            elif x == '...': ni += 99
            else: ni += 1
        ret_aggr = not re.search(r'\b(void|s8|u8|s16|u16|s32|u32|int|char|short|long|bool|f32|float|f64|double|u64|s64)\b|\*', m.group(1))
        if ret_aggr: ni += 1   # MW hidden result pointer
        if ni > 8 or nf > 8: out.append((m.group(2), ni, nf, rel))
for n, ni, nf, rel in sorted(set(out)): print(f'{n}\t{ni}\t{nf}\t{rel}')
