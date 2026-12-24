#!/usr/bin/env python3
"""Cache lines of code each function runs per mesh, from a trace of the cache simulator (docs/SH4_PERF.md "Code lines a mesh").

usage: meshlines.py ELF TRACE.trc [--per FUNC] [--only NAME,NAME...] [--lines] [--top N]
A mesh = the time from one entry of FUNC (default dc_nnmesh_run) to the next. The 8 KiB instruction cache is replayed over the whole trace.
Per function: in how many meshes it runs, 32-byte lines and bytes of code it runs in such a mesh (mean), misses a mesh, lines run in at least half of its meshes.
--lines: every line of the --only functions: share of its function's meshes that run it, bytes run (union), misses, the source line of its first instruction."""
import argparse, bisect, collections, subprocess
import numpy as np
ap = argparse.ArgumentParser(usage=__doc__)
ap.add_argument('elf'); ap.add_argument('trc'); ap.add_argument('--per', default='dc_nnmesh_run'); ap.add_argument('--only', default=''); ap.add_argument('--lines', action='store_true'); ap.add_argument('--top', type=int, default=60)
o = ap.parse_args()
S = []
for l in subprocess.run(['sh-elf-nm', '-S', o.elf], capture_output=True, text=True, check=True).stdout.splitlines():
    p = l.split()
    if len(p) == 4 and p[2] in 'tTwW': S.append((int(p[0], 16), int(p[1], 16), p[3][1:] if p[3][0] == '_' else p[3]))
S.sort(); A = [s[0] for s in S]
def fn(pc):
    i = bisect.bisect_right(A, pc) - 1
    return i if i >= 0 and pc < A[i] + S[i][1] else -1
only = set(o.only.split(',')) - {''}
start = next(a for a, z, n in S if n.split('.')[0] == o.per)
t = np.fromfile(o.trc, np.uint32); t = t[:len(t) & ~1].reshape(-1, 2).tolist()
tag = [-1] * 256
use = {}                                  # this mesh: line key (function, line) -> 16-bit mask of instructions run
F = collections.defaultdict(lambda: [0, 0, 0, 0]); L = collections.defaultdict(lambda: [0, 0, 0]); n = 0
def close():
    c = collections.Counter(); b = collections.Counter()
    for (f, l), m in use.items():
        c[f] += 1; b[f] += 2 * bin(m).count('1'); x = L[f, l]; x[0] += 1; x[1] |= m
    for f in c: x = F[f]; x[0] += 1; x[1] += c[f]; x[2] += b[f]
    use.clear()
on = False
for a, z in t:
    if not z: tag = [-1] * 256; continue
    if a == start:
        if on: close(); n += 1
        on = True; use.clear() if not on else None
    pc, e = a, a + z
    while pc < e:
        l = pc >> 5; q = min(e, (l + 1) << 5); f = fn(pc)
        if f >= 0: q = min(q, A[f] + S[f][1])
        miss = tag[l & 255] != l; tag[l & 255] = l
        if on:
            k = (f, l); m = ((1 << ((q - pc) >> 1)) - 1) << ((pc & 31) >> 1); use[k] = use.get(k, 0) | m
            if miss: F[f][3] += 1; L[k][2] += 1
        pc = q
print('%d meshes' % n)
nm = lambda f: S[f][2] if f >= 0 else '?'
print('%-34s %6s %6s %6s %7s %6s %6s %6s' % ('function', 'meshes', 'lines', 'bytes', 'B/line', 'miss', 'usual', 'size'))
sel = [f for f in F if not only or nm(f).split('.')[0] in only]
tot = [0, 0, 0]
for f in sorted(sel, key=lambda f: -F[f][1])[:o.top]:
    x = F[f]; k = max(1, x[0]); us = sum(1 for (g, l), v in L.items() if g == f and 2 * v[0] >= x[0]); print('%-34s %6d %6.1f %6.0f %7.1f %6.1f %6d %6d' % (nm(f), x[0], x[1] / k, x[2] / k, x[2] / max(1, x[1]), x[3] / k, us, S[f][1]))
for f in sel: tot = [tot[0] + F[f][1], tot[1] + F[f][2], tot[2] + F[f][3]]
print('all of these, over all %d meshes: %.1f lines, %.0f bytes, %.1f misses' % (n, tot[0] / max(1, n), tot[1] / max(1, n), tot[2] / max(1, n)))
if o.lines:
    K = sorted((k for k in L if k[0] in set(sel)), key=lambda k: (nm(k[0]), k[1]))
    pcs = [max(A[f], l << 5) + 0 if not (m := L[f, l][1]) else (l << 5) + 2 * ((m & -m).bit_length() - 1) for f, l in K]
    src = subprocess.run(['sh-elf-addr2line', '-e', o.elf], input='\n'.join(map(hex, pcs)), capture_output=True, text=True).stdout.splitlines()
    for (f, l), s in zip(K, src): x = L[f, l]; print('%-28s %08x %4.0f%% %3d B  miss %4.0f%%  %s' % (nm(f), l << 5, 100 * x[0] / F[f][0], 2 * bin(x[1]).count('1'), 100 * x[2] / F[f][0], s.rsplit('/', 1)[-1]))
