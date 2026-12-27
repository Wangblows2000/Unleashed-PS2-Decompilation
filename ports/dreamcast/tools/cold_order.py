#!/usr/bin/env python3
"""src/mem/cold_order.txt brought up to date with what recorded runs did: code that runs together on the same pages.

usage: cold_order.py ELF ORDER_IN ORDER_OUT --objs TABLE [--holdout RUN ..] RUN [RUN ..]
  ELF     any build of these sources (function sizes); TABLE: tests/mem/coldreplay.py --table build/game/objs.list TABLE, in its build tree
  RUN     [OTHER.elf:]FILE.blk     block log, its run_script.py directory beside it (tests/mem/coldreplay.py), or
          [OTHER.elf:]SERIAL.txt   serial log (serial.txt, serial_fields.txt): the lines "cold: pi N ADDRESS disc", one function a page-in
          OTHER.elf = the ELF that ran, when it is not ELF; functions are matched by name
Only adds. play, day, night, pt, play2, menu and load stay as they are, and so does the order inside every tier: most logs those were learned
from are gone, a new fit would lose the stages nobody records again. What moves goes to whole new pages in front of the last page of next, in this order:
  next   objects of warm, rare or no tier that stage play ran; one of warm only when a block log has it (warm is in VRAM in play, a page-in there is
         cheap, and taking a function from its neighbours for one line of a serial made the boss of stage 0x2E copy 26 % more pages in the replay)
  warm   objects of rare or no tier that ran outside play again and again: in two loads, or in two page-ins and more of a run;
         then the others that ran outside play, those of the same runs side by side, as far as the page has room; the rest leads the rare tier
Objects that no run named fill the last new page and the places that become free, so every other page keeps what it holds. Before that (all of
it at the tier boundary, 0.3 page into a page) the replay of the boss of stage 0x2E had 29 % more page copies, and most stages have no log left to
see such a thing in.
Printed: pages of the tiers (next + warm past the VRAM head: at most LIMIT, dc_cold.c next_try), then per serial, old order against new, the page-ins
left when the recorded sequence of functions goes through FRAMES page frames (LRU, the head from VRAM). A serial names only the function that
faulted, not what else ran on that page: the counts compare two orders, they are no forecast. --holdout RUN: counted, not learned from.
Then compare block logs with tests/mem/coldreplay.py --storm --stages."""
import sys, os, re, bisect, collections
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../tests/mem'))
from coldexec import syms, read_order, phases
from coldreplay import Layout, HEAD, PG
LIMIT, FRAMES, MOVES = 20, 10, ('next', 'warm', 'rare')

def serial(path, at):
    """[(in play, unit)] of the page-ins from the disc, in order; at(address) -> unit or None"""
    out, play = [], 0
    for l in open(path, errors='replace'):
        l = re.sub(r'^\d+\t', '', l)
        if l.startswith('cold: play start'): play = 1
        elif l.startswith('cold: play end'): play = 0
        m = re.match(r'cold: pi \d+ ([0-9a-f]{8}) disc', l); u = at(int(m[1], 16)) if m else None
        if u is not None: out.append((play, u))
    return out

def misses(seq, page):
    lru, n = collections.OrderedDict(), [0, 0]
    for play, u in seq:
        p = page[u]
        if p < HEAD: continue
        if p not in lru: n[play] += 1
        lru[p] = 1; lru.move_to_end(p)
        if len(lru) > FRAMES: lru.popitem(last=False)
    return n

def main(a):
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, held = opt('--objs'), []
    while '--holdout' in a: held.append(opt('--holdout'))
    if len(a) < 4 or not objs: sys.exit(__doc__)
    elf, src, dst, *runs = a; lay = Layout(elf, objs); S = {}
    def of(e):
        if e not in S: S[e] = syms(e)
        fs, names = S[e]; ad = [x for x, _ in fs]
        unit = {x: next((lay.unit[n] for n in names[x] if n in lay.unit), None) for x in ad}
        def at(pc):
            i = bisect.bisect_right(ad, pc) - 1
            return unit[ad[i]] if i >= 0 and pc < ad[i] + fs[i][1] else None
        return fs, ad, unit, at
    order = [(t, list(ns)) for t, ns in read_order(src) if t]; tier = {}
    for t, ns in order:
        for n in ns: tier.setdefault(n, t)
    play, logged, loads, again, seen, first, seqs = set(), set(), collections.Counter(), set(), collections.defaultdict(set), {}, []
    for k, r in enumerate(runs + held):
        e, _, p = r.rpartition(':'); fs, ad, unit, at = of(e or elf); learn = k < len(runs)
        if p.endswith('.blk'):
            if not learn: sys.exit('--holdout takes serials; block logs: tests/mem/coldreplay.py')
            for _, ld, pl in phases(p, fs, ad):
                for f in sorted(ld): u = unit[f]; loads[u] += 1; seen[u].add(k); first.setdefault(u, (k, f))
                for f in sorted(pl): u = unit[f]; play.add(u); logged.add(u); seen[u].add(k); first.setdefault(u, (k, f))
            continue
        q = serial(p, at); seqs.append((p, learn, q))
        if not learn: continue
        c = collections.Counter(u for pl, u in q if not pl)
        for i, (pl, u) in enumerate(q): seen[u].add(k); first.setdefault(u, (k, i)); play.update([u] if pl else [])
        again.update(u for u, n in c.items() if n >= 2)
    (p0, a0) = lay.place(src); of = {k: j for j, g in enumerate(lay.obj) for k in g}; rank, count = {}, collections.Counter(n for l in lay.rankby for n in set(l))
    for _, ns in order:
        for n in ns: rank.setdefault(n, len(rank))
    home = lambda o: min(((rank[n], tier[n]) for n in lay.rankby[o] if n in rank), default=(1 << 30, None))
    size = lambda o: lay.size[o] + 3 & ~3
    runs_of, start, played, back, sure = collections.defaultdict(set), {}, set(), set(), set()
    for u in seen:                                                               # units -> objects (coldsplit.py moves whole objects)
        if u is None or u >= len(lay.game): continue
        o = of[u]; runs_of[o] |= seen[u]; start[o] = min(start.get(o, first[u]), first[u])
        if u in play: played.add(o)
        if u in logged: sure.add(o)
        if u in again or loads[u] >= 2: back.add(o)
    new = {t: [] for t in MOVES}
    for o in runs_of:
        h = home(o)[1]
        if h not in (None, 'warm', 'rare'): continue
        t = 'next' if o in (sure if h == 'warm' else played) else None if h == 'warm' else 'warm' if o in back else 'rare'
        if t: new[t].append(o)
    for t in new: new[t].sort(key=lambda o: (-len(runs_of[o]), sorted(runs_of[o]), start[o]))
    gone = {o for l in new.values() for o in l}
    idle = [o for o in range(len(lay.obj)) if home(o)[1] == 'rare' and o not in runs_of and all(count[n] == 1 for n in lay.rankby[o])]
    idle.sort(key=lambda o: (-size(o), o)); used = set()
    def fill(room):
        """idle objects of at most room bytes"""
        out = []
        for o in idle:
            if room < 16: break
            if o not in used and size(o) <= room: used.add(o); out.append(o); room -= size(o)
        return out
    names = lambda o: sorted((n for n in lay.rankby[o] if n in rank), key=rank.get) or lay.rankby[o][:1]
    move = new['next'] + new['warm']; z = sum(map(size, move)); room = -z % PG; part = []
    for o in list(new['rare']):
        if size(o) <= room: part.append(o); new['rare'].remove(o); room -= size(o)
    new['warm'] += part; new['idle'] = fill(room) if z else []
    put = {}                                                                     # name in whose place idle ones stand
    for o in sorted((o for o in gone if home(o)[1] == 'warm'), key=home): put[names(o)[0]] = [n for x in fill(size(o)) for n in names(x)]
    taken = {n for o in gone | used for n in lay.rankby[o]}
    last = a0['warm'] // PG; spot = min((home(o) for o in range(len(lay.obj)) if p0[lay.obj[o][0]] == last and home(o)[1] == 'next'), default=(None,))[0]
    block = [n for o in new['next'] + new['warm'] + new['idle'] for n in names(o)]; lead = [n for o in new['rare'] for n in names(o)]
    with open(dst, 'w') as w:
        for t, ns in order:
            out = list(lead) if t == 'rare' else []
            for n in ns:
                if rank[n] == spot: out += block
                if n in put: out += put[n]
                elif n not in taken: out.append(n)
            if t == 'next' and spot is None: out += block
            w.writelines(n + '\n' for n in ['#tier ' + t] + list(dict.fromkeys(out)))
    p1, a1 = lay.place(dst)
    for w, x in (('old', a0), ('new', a1)): print('%s: tiers at page %s; next + warm: %d pages past the head' % (w, ', '.join('%s %.2f' % (t, x[t] / PG) for t, _ in order), (x['rare'] - 1) // PG + 1 - HEAD))
    print('moved: %s' % ', '.join('%d objects, %.1f KiB %s' % (len(l), sum(map(size, l)) / 1024, {'idle': 'as filler'}.get(t, 'to ' + t)) for t, l in new.items()))
    for p, learn, q in seqs:
        m, n = misses(q, p0), misses(q, p1)
        print('  %-44s %s outside play %4d -> %3d, in play %3d -> %3d' % ('/'.join(p.split('/')[-3:-1]), 'learned ' if learn else 'held out', m[0], n[0], m[1], n[1]))
    if a1['next'] > HEAD * PG: sys.exit('the tiers before next do not fit the VRAM head')
    if (a1['rare'] - 1) // PG + 1 - HEAD > LIMIT: sys.exit('next + warm take more than %d pages past the head' % LIMIT)

if __name__ == '__main__': main(sys.argv[1:])
