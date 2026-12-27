#!/usr/bin/env python3
"""Tier "event" of src/mem/cold_order.txt: code that a stage may call for the first time in the middle of play, from the program alone.

usage: cold_event.py ELF ORDER_IN ORDER_OUT --objs TABLE --psdata build/psdata.bin --sets DIR [--pages N] [--learn [OTHER.elf:]RUN ..] [--check [OTHER.elf:]RUN ..]
  ELF     a linked port (any layout; functions count by name), TABLE: coldreplay.py --table build/game/objs.list TABLE
  DIR     the unpacked files of the disc with the stages' object lists (set_stageNNN.one.d/*/area_*.set)
  RUN     a serial (page-ins from the disc in play) or a block log (.blk). --learn: what ran there in play and lies in the tier rare comes first;
          --check: only counted

A spring, a homing attack or an enemy's first hit runs functions no log has: 1-8 pages of the tier rare, each a seek of 0.12-0.2 s on
the faulting thread. dc_cold.c next_keep reads the tier in the background of a play instead.
First what the runs of --learn name, then the roots, the likely ones first:
  0  springs, dash rings, quick step, homing attack: classes and messages by name
  1  the player: state, posture and message classes, by their names (naming of the PS2 program: config/symbols.txt, RTTI)
  2  the object types of the stages' lists (the table of types in the PS2 data names three functions a type), by the number of stages that
     have the type; classes of objects and enemies by name
From the roots DEPTH steps: a call (address in the caller's literal pool), or a table in the PS2 data whose address the caller holds
(.fnptr_build: which function stands in which word). Order: group, then steps, then stages. Objects of the tiers before rare stay where they
are. Cut after N pages. One list for all stages: each of the 45 with a list of objects has something on all 12 pages, and the Werehog's own
code is 111 KiB. The order goes with a dc_cold.c that knows __cold_tier_event (without it the load reads the tier with warm). Printed: size, and the page-ins of every RUN that the tier covers."""
import sys, os, re, bisect, collections, glob, struct
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../tests/mem'))
from coldexec import syms, read_order, stages, LO, HI
from coldreplay import Layout, PG
DEPTH = 3                                                                        # 4: 13 pages for 49 of 58, 3: 12 pages for 47
MOVES = re.compile(r'Spring|DashCircle|DashRing|QuickStep|HomingAttack')
PLAYER = re.compile(r'CPlayerSpeed|CSonic|CSSonic|CEvil|Message_Msg')
OBJECT = re.compile(r'(?<![A-Za-z])(?:Gim|Enm)[A-Z]|\d(?:Gim|Enm)[A-Z]|_(?:Gim|Enm)[A-Z]')
TYPES, TYPE_N, TYPE_SIZE, PS2 = 0x7BFE10, 145, 0x54, 0x600000                    # table of object types: +0x44 id, +0x48 three functions, +0x58 name

def program(elf, lay):
    """(calls: unit -> units, held: unit -> table addresses, words: [(PS2 data address, unit)] sorted)"""
    d = open(elf, 'rb').read(); n, ix = struct.unpack_from('<HH', d, 0x30); sh = struct.unpack_from('<I', d, 0x20)[0]
    sec = [struct.unpack_from('<10I', d, sh + 40 * i) for i in range(n)]; name = lambda s: d[sec[ix][4] + s[0]:d.index(b'\0', sec[ix][4] + s[0])]
    S = {name(s): s for s in sec}; at = {a: k for k, (a, _) in enumerate(lay.game)}; c = S[b'.cold']; calls, held = {}, {}
    for k, (a, z) in enumerate(lay.game):
        b, e = c[4] + a - c[3] + 3 & ~3, c[4] + a - c[3] + z + 3 & ~3; w = struct.unpack_from('<%dI' % ((e - b) // 4), d, b)
        calls[k] = {at[x] for x in w if x in at} - {k}; held[k] = [x for x in w if PS2 <= x < 0x9A6980]
    s = S[b'.fnptr_build']; return calls, held, sorted((a, at[f]) for a, f in struct.iter_unpack('<II', d[s[4]:s[4] + s[5]]) if f in at)

def types(psdata, sets):
    """{type name: (three places in the PS2 data, the stages that have it)}"""
    d = open(psdata, 'rb').read(); T, ids = {}, {}
    for i in range(TYPE_N):
        r = TYPES + TYPE_SIZE * i; nm = d[r + 0x58 - PS2:r + 0x88 - PS2].split(b'\0')[0].decode('latin1'); ids[struct.unpack_from('<I', d, r + 0x44 - PS2)[0]] = nm; T[nm] = r + 0x48
    has = collections.defaultdict(set)
    for f in glob.glob(os.path.join(sets, '**/set_stage*.one.d/*/area_*.set'), recursive=True):
        b = open(f, 'rb').read(); no = re.search(r'set_stage(\w+)\.one', f)[1]
        for k in range(struct.unpack_from('<I', b, 0)[0] >> 8 & 0xffff):
            q = struct.unpack_from('<I', b, 16 + 8 * k)[0]; has[ids.get(struct.unpack_from('<I', b, q + 4)[0], '?')].add(no)
    return {n: (r, has[n]) for n, r in T.items()}

def reach(roots, calls, held, words):
    """{unit: steps from the roots}"""
    ad = [a for a, _ in words]; seen = {k: 0 for k in roots}; edge = list(seen)
    def table(x):
        i, out = bisect.bisect_left(ad, x), []
        while i < len(ad) and ad[i] - x <= 16: out.append(words[i][1]); x = ad[i]; i += 1       # a table ends where four words hold no function
        return out
    for n in range(1, DEPTH + 1):
        new = [y for k in edge for y in list(calls[k]) + [f for x in held[k] for f in table(x)]]; edge = []
        for y in new:
            if y not in seen: seen[y] = n; edge.append(y)
    return seen

def main(a):
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, psd, sets, most = opt('--objs'), opt('--psdata'), opt('--sets'), int(opt('--pages', 13)); runs = []
    if '--check' in a: i = a.index('--check'); runs = a[i + 1:]; del a[i:]
    learn = []
    if '--learn' in a: i = a.index('--learn'); learn = a[i + 1:]; del a[i:]
    if len(a) != 3 or not (objs and psd and sets): sys.exit(__doc__)
    elf, src, dst = a; lay = Layout(elf, objs); ng = len(lay.game); of = {k: j for j, g in enumerate(lay.obj) for k in g}
    calls, held, words = program(elf, lay); T = types(psd, sets); nst = {x for _, v in T.values() for x in v}; at = dict(words)
    order = [(t, list(ns)) for t, ns in read_order(src) if t]; tier, rank = {}, {}
    for t, ns in order:
        for n in ns: tier.setdefault(n, t); rank.setdefault(n, len(rank))
    home = lambda o: min(((rank[n], tier[n]) for n in lay.rankby[o] if n in rank), default=(1 << 30, None))[1]
    size = lambda o: lay.size[o] + 3 & ~3; names = {k: lay.names[a_] for k, (a_, _) in enumerate(lay.game)}
    by = lambda r: {k for k in range(ng) if any(r.search(n) for n in names[k])}
    groups = [(0, by(MOVES), nst), (0, by(PLAYER), nst)] + [(-len(v), {at[r + 4 * i] for i in range(3) if r + 4 * i in at}, v) for r, v in T.values() if v] + [(-1, by(OBJECT), nst)]
    print('%d stages, %d object types in use, %d functions of player classes, %d of object classes' % (len(nst), len(groups) - 3, len(groups[1][1]), len(groups[-1][1])))
    S = {}
    def ran(r):
        """units a run names in play: every page-in of a serial, the set of a block log"""
        e, _, p = r.rpartition(':'); e = e or elf
        if e not in S: fs, nm = syms(e); S[e] = [x for x, _ in fs], [next((lay.unit[n] for n in nm[x] if n in lay.unit), None) for x, _ in fs]
        ad, un = S[e]; f = lambda pc: un[bisect.bisect_right(ad, pc) - 1]
        if p.endswith('.blk'):
            b = np.fromfile(p, np.uint32); b = b[:len(b) & ~1].reshape(-1, 2); need = set()
            for t0, p0, p1, _ in stages(p[:-4]): need |= {f(int(x)) for x in np.unique(b[(b[:, 1] >= p0) & (b[:, 1] < p1), 0]) if LO <= x < HI}
            return need
        play, need = 0, []
        for l in open(p, errors='replace'):
            l = re.sub(r'^\d+\t', '', l); play = 1 if l.startswith('cold: play start') else 0 if l.startswith('cold: play end') else play
            m = re.match(r'cold: pi \d+ ([0-9a-f]{8}) disc', l)
            if m and play: need.append(f(int(m[1], 16)))
        return need
    best, where = {}, collections.defaultdict(set)
    for g, (n, roots, v) in enumerate(groups):
        for k, s in reach(roots, calls, held, words).items():
            q = (min(g, 2), s, n); o = of[k]
            if home(o) in ('rare', 'event', None): best[o] = min(q, best.get(o, q)); where[o] |= v
    for r in learn:
        for k in ran(r):
            if k is not None and k < ng and home(of[k]) in ('rare', 'event', None): best[of[k]] = (-1, 0, 0); where[of[k]] |= nst
    print('learned: %d objects, %.0f KiB; moves: %.0f KiB' % (sum(v[0] < 0 for v in best.values()), sum(size(o) for o, v in best.items() if v[0] < 0) / 1024, sum(size(o) for o, v in best.items() if v[0] == 0) / 1024))
    pick = sorted(best, key=lambda o: (best[o], min(lay.obj[o]))); room = most * PG; tierset = []
    for o in pick:
        if size(o) <= room: tierset.append(o); room -= size(o)
    print('reached: %d objects, %.0f KiB; tier event: %d objects, %.0f KiB, %d pages' % (len(pick), sum(map(size, pick)) / 1024, len(tierset), most * 64 - room / 1024, -(-(most * PG - room) // PG)))
    pos, z = {}, 0
    for o in tierset: pos[o] = z // PG; z += size(o)
    need = [len({pos[o] for o in tierset if x in where[o]}) for x in nst]; print('pages of the tier that hold something for a stage: %d-%d, mean %.1f' % (min(need), max(need), sum(need) / len(need)))
    late = lambda n: tier.get(n) in ('rare', 'event')                             # a name an earlier tier holds stays there (weak: another object has it too)
    name = lambda o: sorted((n for n in lay.rankby[o] if late(n)), key=rank.get) or lay.rankby[o][:1]
    ev = {n for o in tierset for n in lay.rankby[o] if late(n)}
    with open(dst, 'w') as w:
        for t, ns in order:
            if t == 'event': continue
            if t == 'rare': w.write('#tier event\n' + ''.join(n + '\n' for n in dict.fromkeys(n for o in tierset for n in name(o))))
            w.write('#tier %s\n' % t + ''.join(n + '\n' for n in ns if n not in ev))
    cum = {}; z = 0
    for o in pick: z += size(o); cum[o] = z
    TOT = []
    for r in runs:
        p = r.rpartition(':')[2]; need = ran(r)
        u = [of[k] for k in need if k is not None and k < ng]; u = [o for o in u if home(o) in ('rare', 'event', None)]; u = u if isinstance(need, list) else sorted(set(u))
        print('  %-44s of tier rare %3d, %s' % ('/'.join(p.split('/')[-2:])[-44:], len(u), ' '.join('%d:%d' % (q, sum(cum.get(o, 1 << 30) <= q * PG for o in u)) for q in (2, 4, 6, 8, 10, 12, 13, 16, 20, 40))))
        if not p.endswith('.blk'): TOT.append((len(u), [sum(cum.get(o, 1 << 30) <= q * PG for o in u) for q in (2, 4, 6, 8, 10, 12, 13, 16, 20, 40)]))
    print('all serials', sum(x for x, _ in TOT), [sum(v[i] for _, v in TOT) for i in range(10)])

if __name__ == '__main__': main(sys.argv[1:])
