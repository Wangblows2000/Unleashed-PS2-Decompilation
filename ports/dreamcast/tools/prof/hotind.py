#!/usr/bin/env python3
"""hotind.py ELF SERIAL [SERIAL ...] [--min N] -> src/game/hot_indirect.txt rows (build-xlate/REVIEW.md B56-I).
Translated functions whose computed calls are hot in PROF runs of the ELF's build. Counts samples in mips_resolve,
mips_resolve_w, dc_ic_miss, dc_ic_miss_w and dc_ic_fill by calling function, summed over the runs. The memo-hit path
is a leaf and dc_ic_fill is a tail call, so PR is the call site. A function is kept when its samples reach N
(default 2) per computed-call site, because every site gets an inline cache of about 40 B of code. Functions already
in src/game/hot_indirect.txt are kept while they are still translated, because a working inline cache hides their
samples. Excludes functions linked natively (src/game/sdk_map.txt) and units that are not translated.
Run from ports/dreamcast with sh-elf-nm on PATH and build/game/units.list from a gamelink build (only the unit paths
are used). Taken from build-xlate/b56/hotind.py (one serial, mips_resolve / mips_resolve_w only)."""
import sys, os, collections, bisect
sys.path.insert(0, 'tools/prof'); sys.path.insert(0, 'tools')
import symbolize as S
import mips2c as M
args = sys.argv[1:]
per = 2.0
if '--min' in args:
    i = args.index('--min'); per = float(args[i + 1]); del args[i:i + 2]
if len(args) < 2: raise SystemExit(__doc__)
elf, sers = args[0], args[1:]
pr = collections.Counter()
for ser in sers:
    wins, bad = S.parse_serial(ser)
    for w in wins: pr.update(w['pr'])
addrs, info = S.load_syms(elf)
def fidx(a): return bisect.bisect_right(addrs, a) - 1
res = {k for k in range(len(addrs)) if info[k][1] in ('mips_resolve', 'mips_resolve_w', 'dc_ic_miss', 'dc_ic_miss_w', 'dc_ic_fill')}
sdk = {int(l.split()[0], 16) for l in open('src/game/sdk_map.txt') if l.split() and l.split()[0].startswith('0x')}
units = {}
for l in open('build/game/units.list'):
    p = l.rstrip('\n').split('\t')
    if len(p) == 3: units.setdefault(int(p[2], 16), p[0])
listed = [p[0] for p in (l.split('#')[0].split() for l in open('src/game/hot_indirect.txt')) if p]
c = collections.Counter()
for (pc, r), k in pr.items():
    if fidx(pc) in res and info[fidx(r)][1].startswith('func_'): c[info[fidx(r)][1]] += k
def sites(n):
    a = int(n[5:], 16); u = units.get(a, '')
    if a in sdk or not ('/bin2asm/asm/' in u or '/src/asm/' in u): return 0
    body = [b for f, b in M.parse(open(u, errors='replace').read()) if f == n]
    return sum(1 for b in body[0] if b[0] == 'ins' and (b[1] == 'jalr' or b[1] == 'jr' and b[2] and b[2][0] != 'ra')) if body else 0
out = []
for n in set(c) | set(listed):
    ns = sites(n); k = c.get(n, 0)
    if ns and (k >= per * ns or n in listed): out.append((k, n, ns, n in listed))
for k, n, ns, old in sorted(out, key=lambda x: (-x[0], x[1])):
    print(f'{n}   # {k} samples, {ns} computed-call site{"s" if ns > 1 else ""}{" (listed before)" if old else ""}')
