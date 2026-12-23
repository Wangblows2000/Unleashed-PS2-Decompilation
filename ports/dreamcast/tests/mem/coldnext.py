#!/usr/bin/env python3
"""The next tier of the cold order: stage play code outside the pinned tiers, side by side; the rare tier by source file.

usage: coldnext.py ELF OBJS_LIST PSDATA ORDER_IN ORDER_OUT --log [OTHER.elf:]FILE.blk ... --fault [OTHER.elf:]SERIAL ...
  ELF, OBJS_LIST, PSDATA   build/unleashed.elf, build/game/objs.list, build/psdata.bin of one build
  FILE.blk, SERIAL         as for coldexec.py (block logs: every function of a play; serials: the page-in lines "cold: pi" and "cold: pl"
                           between "cold: play start" and "cold: play end" name functions no block log saw)
Before (hw-thrash) the warm tier held everything a log saw outside the pinned tiers: 1116 KiB, of which stage play had run 171 KiB, spread over
6 and more of its 19 pages. L2 cannot keep 19 pages through a stage, so stage play read 1-3 of them again from the disc in 9 of 14 stages.
  next   functions of the warm and rare tiers that some stage play ran, what stage loads run too first, then the most common (the tier starts in the VRAM head's rest);
         src/mem/dc_cold.c next_keep keeps these pages in memory during play
  warm   the rest of the old warm tier, in its order: stage loads, talk scenes, hubs
  rare   first what the old order lists there (boot, menus, loads) and the functions of the page-in lines outside play, then the rest in the
         order of the PS2 image, i.e. source file by source file: code no log saw is used class by class (functions seen in one play only,
         as if no log had seen them: 48 pages by PS2 address, 57 along the call graph, 111 at random)
The PS2 address of a function: its object's name (*_XXXXXXXX.cpp.o), the pointer the original data holds where the link has the function
(.fnptr_build), or its own name (func_XXXXXXXX). Run it after coldexec.py. Run on an order that
has a next tier, it keeps that tier and adds what the new logs and serials show; check the result with coldreplay.py."""
import sys, os, re, bisect, struct, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import syms, phases, read_order, NM

def ps2_addresses(elf, objs, psdata, fs, names):
    at, out = collections.defaultdict(set), {}
    for a, _ in fs:
        for n in names[a]: at[n].add(a)
    fl = [f for f in open(objs).read().split() if f.endswith('.o')]
    for i in range(0, len(fl), 400):
        for l in subprocess.run([NM, '--defined-only', '-A'] + fl[i:i + 400], capture_output=True, text=True).stdout.splitlines():
            f, _, r = l.partition(':'); p = r.split(); m = re.search(r'_([0-9A-F]{8})\.\w+\.o$', f)
            if m and len(p) == 3 and p[1] in 'TtWw' and len(at.get(p[2], ())) == 1: out.setdefault(min(at[p[2]]), int(m[1], 16))
    d, ps = open(elf, 'rb').read(), open(psdata, 'rb').read()
    n, ix = struct.unpack_from('<HH', d, 0x30); sh = struct.unpack_from('<I', d, 0x20)[0]
    sec = [struct.unpack_from('<10I', d, sh + 40 * i) for i in range(n)]
    nm = lambda s: d[sec[ix][4] + s[0]:d.index(b'\0', sec[ix][4] + s[0])]
    s = next(s for s in sec if nm(s) == b'.fnptr_build')
    for i in range(0, s[5], 8):
        a, f = struct.unpack_from('<II', d, s[4] + i)
        if 0x600000 <= a < 0x600000 + len(ps) - 3: out.setdefault(f, struct.unpack_from('<I', ps, a - 0x600000)[0])
    for a, _ in fs:
        m = next(filter(None, (re.search(r'func_([0-9A-F]{8})', x) for x in names[a])), None)
        if m: out.setdefault(a, int(m[1], 16))
    return out

def faults(path, fs):
    """(functions of the page-in lines inside stage play, those of the lines outside it: loads, menus, boot).
    An address on the word before a function counts for that function too: seen for first calls (4 of 4 in Cool Edge, 2026-12-23), reason not known"""
    ad, on, out = [f[0] for f in fs], 0, (set(), set()); entry = set(ad)
    for l in open(path, errors='replace'):
        if l.startswith('cold: play start'): on = 1
        elif l.startswith('cold: play end'): on = 0
        elif l.startswith(('cold: pi ', 'cold: pl ')):
            for x in re.findall(r'\b(4[0-9a-f]{7})\b', l):
                pc = int(x, 16); i = bisect.bisect_right(ad, pc) - 1
                if i >= 0 and pc < ad[i] + fs[i][1]: out[not on].add(ad[i])
                if pc + 4 in entry: out[not on].add(pc + 4)
    return out

def main(a):
    if len(a) < 7: sys.exit(__doc__)
    elf, objs, psdata, src, dst, *rest = a
    fs, names = syms(elf); at = {n: x for x, ns in names.items() for n in ns}; size = dict(fs)
    end = next(x for x, ns in names.items() if '__cold_game_end' in ns)
    other, runs, kind, flt = {'': (fs, names)}, collections.Counter(), None, set(); load, lft = set(), set()
    for x in rest:
        if x in ('--log', '--fault'): kind = x[2:]; continue
        e, _, p = x.rpartition(':')
        if e not in other: other[e] = syms(e)
        f2, n2 = other[e]; own = lambda f: next((at[n] for n in n2[f] if n in at), None)
        if kind == 'fault':
            x, y = faults(p, f2); flt |= {own(f) for f in x}; lft |= {own(f) for f in y}
        else:
            for _, ld, pl in phases(p, f2, [f[0] for f in f2]): runs.update({own(f) for f in pl}); load |= {own(f) for f in ld}
    tiers = collections.OrderedDict((t, ns) for t, ns in read_order(src) if t)
    old = tiers.pop('next', [])
    known = lambda ns: list(dict.fromkeys(at[n] for n in ns if n in at and at[n] < end))
    pinned = {f for t, ns in tiers.items() if t not in ('warm', 'rare') for f in known(ns)}
    ps2 = ps2_addresses(elf, objs, psdata, fs, names); key = lambda f: (ps2.get(f, 1 << 32), f)
    was = [f for f in known(old) if f not in pinned]; s = set(was)
    nxt = [f for f, _ in fs if f < end and f not in pinned and f not in s and (runs[f] or f in flt)]
    nxt.sort(key=lambda f: (f not in load, -min(runs[f], 8), key(f)))     # what loads run too stands together: a load pages fewer of them
    nxt = was + nxt; s = set(nxt); warm = [f for f in known(tiers['warm']) if f not in s and f not in pinned]; w = set(warm)
    front = [f for f in known(tiers['rare']) if f not in s and f not in w and f not in pinned]; s.update(front)
    front += sorted((f for f in lft if f and f < end and f not in s and f not in w and f not in pinned), key=key); s.update(front)
    rare = front + sorted((f for f, _ in fs if f < end and f not in pinned and f not in s and f not in w and f in ps2), key=key)
    new, seen = collections.OrderedDict(), set()
    for t, ns in tiers.items():
        if t == 'warm': new['next'] = [n for f in nxt for n in names[f]]
        new[t] = [n for f in (warm if t == 'warm' else rare) for n in names[f]] if t in ('warm', 'rare') else ns
    with open(dst, 'w') as o:
        for t, ns in new.items():
            ns = [n for n in dict.fromkeys(ns) if n not in seen and not n.startswith('__cold_')]; seen.update(ns)
            o.write('#tier %s\n' % t + ''.join(n + '\n' for n in ns))
    kib = lambda q: sum(size[f] for f in q) >> 10
    print('next %d functions, %d KiB (%d by page-in lines alone, %d KiB); warm %d KiB; rare %d KiB listed first, %d KiB by address' % (len(nxt),
          kib(nxt), sum(not runs[f] for f in nxt), kib([f for f in nxt if not runs[f]]), kib(warm), kib(front), kib(rare[len(front):])))
main(sys.argv[1:])
