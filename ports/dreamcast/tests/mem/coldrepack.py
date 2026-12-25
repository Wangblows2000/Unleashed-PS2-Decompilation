#!/usr/bin/env python3
"""A repacked src/mem/cold_order.txt from the block logs there are, taken only if the replay shows no recorded stage worse.

usage: coldrepack.py ELF ORDER_IN ORDER_OUT --objs TABLE [--all] [--rounds N] [--secs S] [--strays N] LOG.blk [OTHER.elf:LOG.blk ..]
  ELF, TABLE, LOG.blk   as for coldreplay.py; the logs may come from an older build (OTHER.elf:LOG.blk), names count
  --all     every stage has a log: coldfit.py may set all functions anew (N rounds, a play that got worse weighs double in the next)
  --strays  at most N pages of strays (default 3)
Without --all only strays move: what a recorded play runs on pages it hardly uses goes together on 1..N pages of its own, in front of the page where
the next tier starts; functions of the rare tier that no log runs fill the holes, so every other function keeps its neighbours. A stage without a log
then needs at most those N pages more, and loses the pages whose last function moved. Test of that, from two plays on: every play once left out of the
choice and replayed; N pages count only if the plays left out get no dearer in the sum. The pinned tiers (play, day, night, pt) stay as they are.
Every candidate goes through coldreplay.py's replay (--storm --slots 34). Cost of a stage: a page copy 2.06 ms, a page from the disc 200 ms.
ORDER_OUT = the cheapest candidate with no play dearer by more than 0.05 ms a step and no load dearer by more than 200 ms (a load takes 10-40 s); none: no file, exit 1."""
import sys, os, collections, subprocess
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import read_order
from coldreplay import Layout, Replay, load_log, PG
from coldfit import shares
HERE = os.path.dirname(os.path.abspath(__file__)); COPY, DISC = 2.06, 200.0

short = lambda pl: not len(pl[0]) or pl[0][-1] - pl[0][0] < 5000            # as coldfit.py: no play, and it keeps its number

def cost(lay, path, logs, only=None):
    """per play: (name, load ms, play ms, steps)"""
    page, at = lay.place(path); out = []
    for p, segs in logs:
        r = Replay(page, at, 25, 34); r.storm, r.passes = True, 1
        for k, (night, ld, pl) in enumerate(segs):
            if short(pl) or only and only != '%s#%d' % (p, k): continue
            r.load(ld); a, b = r.count(); r.play(pl, night); c, d = r.count()
            out.append(('%s#%d' % (p, k), a * COPY + b * DISC, c * COPY + d * DISC, max(len(np.unique(pl[0])), 1)))
    return out

def strays(lay, src, dst, U, n, say=True):
    """order with n pages of strays; the functions moved"""
    was, at = lay.place(src); obj = lambda o: was[lay.obj[o][0]]; size = lambda o: lay.size[o] + 3 & ~3
    free = {q for q in range(at['play2'] // PG + 1, at['game_end'] // PG + 1)}   # not the pinned tiers nor a page they share
    byp = [collections.defaultdict(list) for _ in U]
    for u, b in zip(U, byp):
        for o, x in u[2].items():
            if obj(o) in free: b[obj(o)].append((x, o))
    total = [sum(max(x for x, _ in l) for l in b.values()) + u[3] + at['play2'] / PG for u, b in zip(U, byp)]
    press = [1.0 if t > 21 else 0.1 for t in total]; moved, room = set(), n * PG - 1024 * n
    gain = lambda S, q: sum(w * (max((x for x, o in b[q] if o not in moved), default=0) - max((x for x, o in b[q] if o not in moved and o not in S), default=0)) for w, b in zip(press, byp) if q in b)
    cand = {}
    for b in byp:
        for q, l in b.items(): cand.setdefault((q, frozenset(o for _, o in l)))
    for q in free:
        s = frozenset(o for b in byp for _, o in b.get(q, ()))
        if s: cand.setdefault((q, s))
    def worth(c):
        S = c[1] - moved; z = sum(map(size, S))
        return (gain(S, c[0]) / max(z, 64), z) if S and z <= room else (0, 0)
    live = {c: worth(c) for c in cand}
    while live:
        c = max(live, key=lambda c: live[c][0]); g, z = live[c]
        if g <= 0: break
        room -= z; moved |= c[1]; live = {k: (worth(k) if k[0] == c[0] or v[1] > room else v) for k, v in live.items() if k != c}
    if not moved:
        open(dst, 'w').write(open(src).read()); return moved
    old = [(t, list(ns)) for t, ns in read_order(src) if t]; rank = {}
    for _, ns in old:
        for x in ns: rank.setdefault(x, len(rank))
    names = lambda o: sorted((x for x in lay.rankby[o] if x in rank), key=rank.get) or lay.rankby[o][:1]
    key = {o: min((rank[x] for x in lay.rankby[o] if x in rank), default=1 << 30) for o in range(len(lay.obj))}
    ran = {o for u in U for o in u[2]}; rare = {x for t, ns in old if t == 'rare' for x in ns}
    spare = sorted((o for o in key if o not in ran and any(rank.get(x) == key[o] and x in rare for x in lay.rankby[o])), key=lambda o: -size(o))
    count = collections.Counter(x for l in lay.rankby for x in l)
    spare = [o for o in spare if all(count[x] == 1 for x in lay.rankby[o])]    # a name two objects have would pull the other one along
    sizes = [size(o) for o in spare]; gone = set()
    def fill(d):
        """rare objects of at most d bytes together"""
        out = []
        for i, z in enumerate(sizes):
            if d < 32: break
            if z <= d and i not in gone: gone.add(i); out.append(spare[i]); d -= z
        return out, d
    put, rest = {}, 0                                                           # name in whose place the fillers stand
    for o in sorted(moved, key=key.get):
        f, rest = fill(size(o) + rest); put[names(o)[0]] = [x for y in f for x in names(y)]
    block = sorted(moved, key=key.get); f, _ = fill(n * PG - sum(map(size, block)) - 256 * n)
    blk = [x for o in block + f for x in names(o)]; taken = {x for o in list(moved) + [spare[i] for i in gone] for x in names(o)}
    byr = sorted((k, o) for o, k in key.items() if k < 1 << 30)                 # first object of next that starts a page
    nx = next(i for i, (_, o) in enumerate(byr) if at[('next')] <= obj(o) * PG and obj(byr[i - 1][1]) < obj(o) and o not in moved)
    lead = next(x for x in names(byr[nx][1]))
    with open(dst, 'w') as w:
        for t, ns in old:
            w.write('#tier %s\n' % t)
            for x in dict.fromkeys(ns):
                if x == lead: w.write(''.join(y + '\n' for y in dict.fromkeys(blk)))
                if x in put: w.write(''.join(y + '\n' for y in put[x]))
                elif x not in taken: w.write(x + '\n')
    new, _ = lay.place(dst); cut = obj(byr[nx][1]); off = collections.Counter()
    for o in range(len(lay.obj)):
        if o not in moved and obj(o) * PG < at['rare']: off[new[lay.obj[o][0]] - obj(o) - (n if obj(o) >= cut else 0)] += size(o)
    if say: print('  strays: %d objects, %.1f KiB on %d pages; code before the rare tier that left its neighbours (pages): %s' % (len(moved), sum(map(size, moved)) / 1024, n, ', '.join('%+d: %.0f KiB' % (k, v / 1024) for k, v in sorted(off.items()) if k and v > 2048) or 'none'))
    return moved

def main():
    a = sys.argv[1:]
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, rounds, secs, most = opt('--objs'), int(opt('--rounds', 3)), opt('--secs', '120'), int(opt('--strays', 3)); every = '--all' in a
    if every: a.remove('--all')
    elf, src, dst, *paths = a; lay = Layout(elf, objs); of = {k: j for j, g in enumerate(lay.obj) for k in g}
    was, _ = lay.place(src); ng = len(lay.game); vu = {k: was[k] for k in range(ng, len(was))}
    logs = [(os.path.basename(p)[:-4], load_log(p, lay)) for p in paths]; U = []
    for p, segs in logs: U += [('%s#%d' % (p, k), night, *shares(pl, of, vu)) for k, (night, _, pl) in enumerate(segs) if not short(pl)]
    if not U: sys.exit('no play in these logs')
    base = cost(lay, src, logs); best = None; heavy = {}; idx = {u[0]: k for k, u in enumerate(U)}
    print('%d plays; ms a step now: %s' % (len(U), ', '.join('%s %.2f' % (n, y / k) for n, _, y, k in base)))
    def judge(path, what):
        nonlocal best
        c = cost(lay, path, logs); bad = [n for (n, _, p0, k), (_, _, p1, _) in zip(base, c) if p1 - p0 > .05 * k] + [n + 'L' for (n, l0, _, _), (_, l1, _, _) in zip(base, c) if l1 - l0 > 200]
        t = sum(y / k for _, _, y, k in c); print('%-9s sum over the plays %7.2f -> %7.2f ms a step, load %6.0f -> %6.0f ms, worse (L: load): %s' % (what, sum(y / k for _, _, y, k in base), t, sum(x[1] for x in base), sum(x[1] for x in c), ' '.join(bad) or 'none'), flush=True)
        if not bad and t < sum(y / k for _, _, y, k in base) and (best is None or t < best[0]): best = t, open(path).read(), what, c
        return bad
    tmp = dst + '.try'
    for n in range(1, most + 1):
        if not every and len(U) > 1:
            h = []
            for u, b in zip(U, base):
                strays(lay, src, tmp, [v for v in U if v is not u], n, False); c = cost(lay, tmp, logs, u[0])[0]; h.append((u[0], b[2] / b[3], c[2] / c[3]))
            print('strays %d, each play left out of the choice: %s' % (n, ', '.join('%s %.2f -> %.2f' % x for x in h)), flush=True)
            if sum(x[2] - x[1] for x in h) > 0: print('  not taken'); break
        if strays(lay, src, tmp, U, n): judge(tmp, 'strays %d' % n)
    for r in range(rounds if every else 0):
        w = ['--weight', ','.join('%s=%g' % x for x in heavy.items())] if heavy else []
        q = subprocess.run([sys.executable, os.path.join(HERE, 'coldfit.py'), elf, src, tmp, '--objs', objs, '--secs', secs, '--loads', '0.3', *w, *paths], capture_output=True, text=True)
        if q.returncode: print(q.stdout + q.stderr); break
        bad = judge(tmp, 'fit %d' % (r + 1))
        if not bad: break
        for n in bad: heavy[n] = heavy.get(n, .3 if n[-1] == 'L' else 1) * 2
    if os.path.exists(tmp): os.remove(tmp)
    if not best: print('no candidate without a stage that gets worse: nothing written'); sys.exit(1)
    open(dst, 'w').write(best[1]); print('%s -> %s' % (best[2], dst))
    for (n, l0, p0, k), (_, l1, p1, _) in zip(base, best[3]): print('  %-10s %-5s load %5.0f -> %5.0f ms   play %6.2f -> %6.2f ms a step' % (n, 'night' if U[idx[n]][1] else 'day', l0, l1, p0 / k, p1 / k))

if __name__ == '__main__': main()
