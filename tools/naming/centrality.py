#!/usr/bin/env python3
"""Rank main-ELF functions by call-graph centrality for naming work (deterministic).
Call graph: every `jal` in each inventory function's byte range (orig/SLUS_218.46). Score = in-degree (distinct
callers) + 0.5 * out-degree. Writes analysis/naming/centrality.tsv: addr size callers callees score named strings.
"""
import csv, struct
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
elf = (R / 'orig/SLUS_218.46').read_bytes()
ph = struct.unpack_from('<I', elf, 0x1C)[0]
segs = [struct.unpack_from('<IIIII', elf, ph + 32 * i) for i in range(struct.unpack_from('<H', elf, 0x2C)[0])]
segs = [(va, off, fs) for t, off, va, _, fs in segs if t == 1]


def words(a, n):
    for va, off, fs in segs:
        if va <= a and a + n <= va + fs:
            return struct.unpack_from('<%dI' % (n // 4), elf, off + a - va)
    return ()


funcs = {}
for f in list(csv.reader(open(R / 'analysis/exports/functions_SLUS_218.46.tsv'), delimiter='\t'))[1:]:
    funcs[int(f[0], 16)] = int(f[1])
callers, callees = defaultdict(set), defaultdict(set)
for a, n in funcs.items():
    for w in words(a, n - n % 4):
        if w >> 26 == 3:
            t = (w & 0x3FFFFFF) << 2
            if t in funcs and t != a:
                callees[a].add(t); callers[t].add(a)
named = {r['addr'] for r in csv.DictReader(open(R / 'analysis/naming/names.csv'))
         if r['confidence'] in ('CONFIRMED', 'STRONG HYPOTHESIS')}
strs = defaultdict(list)
for r in csv.DictReader(open(R / 'analysis/exports/string_refs.tsv'), delimiter='\t'):
    if '::' not in r['function_entry']:
        strs[int(r['function_entry'], 16)].append(r['string'].strip()[:40].replace('\t', ' '))
rows = sorted(((len(callers[a]) + 0.5 * len(callees[a]), a) for a in funcs), reverse=True)
with open(R / 'analysis/naming/centrality.tsv', 'w') as fh:
    fh.write('addr\tsize\tcallers\tcallees\tscore\tnamed\tstrings\n')
    for s, a in rows:
        fh.write('0x%08X\t%d\t%d\t%d\t%.1f\t%d\t%s\n' % (a, funcs[a], len(callers[a]), len(callees[a]), s,
                 ('0x%08X' % a) in named, ' | '.join(strs[a][:4])))
