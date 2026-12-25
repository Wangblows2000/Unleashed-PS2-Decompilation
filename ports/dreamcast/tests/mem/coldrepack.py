#!/usr/bin/env python3
"""A repacked src/mem/cold_order.txt from the block logs there are, taken only if the replay shows no recorded stage worse.

usage: coldrepack.py ELF ORDER_IN ORDER_OUT --objs TABLE [--all] [--rounds N] [--secs S] [--strays N] [--polish S] [--start ORDER] LOG.blk [OTHER.elf:LOG.blk ..]
  ELF linked with ORDER_IN; ELF, TABLE, LOG.blk as for coldreplay.py; the logs may come from an older build (OTHER.elf:LOG.blk), names count
  --all     every stage has a log: first the seats, a search that moves functions between the pages of play, day, night, play2, next and warm with the replay as the judge
            (--polish seconds, three searches side by side, the best written, two rounds more from there), then coldfit.py, which sets all functions anew (N rounds, default 0: it was never better;
            a play that got worse weighs double in the next)
  --polish  seconds for the three rounds of the seats together (default 600), and for the ranks of the fitted pages of each coldfit.py round
  --start   order the search starts from (ORDER_IN stays what it is compared with); every round leaves ORDER_OUT.seatsK, good or not
  --strays  at most N pages of strays (default 3)
Without --all only strays move: what a recorded play runs on pages it hardly uses goes together on 1..N pages of its own, in front of the page where
the next tier starts; functions of the rare tier that no log runs fill the holes, so every other function keeps its neighbours. A stage without a log
then needs at most those N pages more, and loses the pages whose last function moved. Test of that, from two plays on: every play once left out of the
choice and replayed; N pages count only if the plays left out get no dearer in the sum. The pinned tiers (play, day, night, pt) stay as they are.
Every candidate goes through coldreplay.py's replay (--storm --slots 34, the mean of --passes 1 and 3; in C: coldreplay.c). Cost of a stage: a page copy 2.06 ms, a page from the disc 200 ms.
ORDER_OUT = the cheapest candidate with no play dearer by more than 0.05 ms a step and no load dearer by more than 400 ms (a load takes 10-40 s); none: no file, exit 1."""
import sys, os, collections, contextlib, copy, ctypes, io, multiprocessing, random, subprocess, tempfile, time
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import read_order
from coldreplay import Layout, Replay, load_log, PG
from coldfit import shares, fit
COPY, DISC = 2.06, 200.0

short = lambda pl: not len(pl[0]) or pl[0][-1] - pl[0][0] < 5000            # as coldfit.py: no play, and it keeps its number

def cost(lay, path, logs, passes=1):
    """per play: (name, load ms, play ms, steps)"""
    page, at = lay.place(path); out = []
    for p, segs in logs:
        r = Replay(page, at, 25, 34); r.storm, r.passes = True, passes
        for k, (night, ld, pl) in enumerate(segs):
            if short(pl): continue
            r.load(ld); a, b = r.count(); r.play(pl, night); c, d = r.count()
            out.append(('%s#%d' % (p, k), a * COPY + b * DISC, c * COPY + d * DISC, max(len(np.unique(pl[0])), 1)))
    return out

def pack(logs):
    """the logs as coldreplay.c wants them"""
    out = []
    for p, segs in logs:
        g = [(k, s) for k, s in enumerate(segs) if not short(s[2])]; off = np.cumsum([0] + [len(x[0]) for _, s in g for x in s[1:]], dtype=np.int32); c = [x for _, s in g for x in s[1:]]
        i32 = lambda k: np.concatenate([x[k] for x in c]).astype(np.int32) if c else np.zeros(1, np.int32)
        out.append((['%s#%d' % (p, k) for k, _ in g], np.array([bool(s[0]) for _, s in g], np.int32), off, i32(0), i32(1), [max(len(np.unique(s[2][0])), 1) for _, s in g]))
    return out

def cost1(path):
    """cost() by coldreplay.c"""
    return replay_at(*G[0].place(path))

def worth(path, base):
    """one figure for a candidate, small = good: ms a step over the plays, far more for a play or a load that gets dearer"""
    c = cost1(path); v = 0
    for (_, l0, p0, k), (_, l1, p1, _) in zip(base, c): v += p1 / k + max(0, (p1 - p0) / k - .03) * 20 + l1 / 4000 + max(0, l1 - l0 - 300) / 20
    return v

def replay_at(page, at):
    """mean of one and of three passes a step: a 100 ms step holds an update, and at mission 105 the pages go round inside it (measured 6.6-7.2 copies an
    update, one pass says 2.4, three say 6.0)"""
    return [(n, (l1 + l3) / 2, (p1 + p3) / 2, k) for (n, l1, p1, k), (_, l3, p3, _) in zip(replay_n(page, at, 1), replay_n(page, at, 3))]

def replay_n(page, at, passes):
    _, lib, packed = G; out = []; page = np.asarray(page, np.int32); q = lambda x: x.ctypes.data_as(ctypes.POINTER(ctypes.c_int))
    at = np.array([at[k] for k in ('play', 'day', 'night', 'pt', 'menu', 'vu1_play', 'vu1_play_end', 'next', 'rare')], np.int32)
    for names, night, off, ms, u, steps in packed:
        r = np.zeros(4 * len(names) + 1, np.int32); lib.replay(len(names), q(night), q(off), q(ms), q(u), q(page), q(at), 34, passes, q(r))
        out += [(n, r[4 * k] * COPY + r[4 * k + 1] * DISC, r[4 * k + 2] * COPY + r[4 * k + 3] * DISC, steps[k]) for k, n in enumerate(names)]
    return out

class Seats:
    """the functions a log runs, moved between the pages of play, day, night, play2, next and warm; what no log runs makes room and fills the holes in its
    old order. The size of the tiers (so the number of pinned pages), pt, menu, load and the pages two tiers share stay as they are."""
    def __init__(s, lay, src, U):
        s.lay = lay; s.was, s.at = lay.place(src); at = s.at; s.size = [z + 3 & ~3 for z in lay.size]; s.pg0 = [s.was[g[0]] for g in lay.obj]
        up = lambda t: -(-at[t] // PG); s.R = [q for a, b in (('play', 'day'), ('day', 'night'), ('night', 'pt'), ('play2', 'menu'), ('next', 'warm'), ('warm', 'rare')) for q in range(up(a), at[b] // PG)]
        s.home = lambda q: next(t for t in ('warm', 'next', 'play2', 'night', 'day', 'play') if at[t] <= q * PG)
        s.ran = {o for u in U for o in u[2]}; r = set(s.R); count = collections.Counter(x for l in lay.rankby for x in set(l))
        s.mov = [o for o in s.ran if (s.pg0[o] in r or s.pg0[o] >= at['rare'] // PG) and all(count[x] == 1 for x in lay.rankby[o])]   # a name two objects have would pull the other one along
        m = set(s.mov); s.fixed = [o for o in range(len(s.size)) if s.pg0[o] in r and o not in m and (o in s.ran or any(count[x] > 1 for x in lay.rankby[o]))]
        s.old = [(t, list(ns)) for t, ns in read_order(src) if t]; s.rank = {}
        for _, ns in s.old:
            for x in ns: s.rank.setdefault(x, len(s.rank))
        s.key = [min((s.rank[x] for x in ns if x in s.rank), default=1 << 30) for ns in lay.rankby]
        s.runs = [{o for o in u[2]} for u in U]; s.heat = [u[2] for u in U]
    def search(s, base, secs, seed):
        hot = .25 if seed < 3 else .05                                         # the later rounds only repair
        rnd = random.Random(seed); page = np.array(s.was, np.int32); pg = dict((o, s.pg0[o]) for o in s.mov); at = collections.defaultdict(set); fill = collections.Counter(); m = set(s.mov)
        for o, q in pg.items(): at[q].add(o); fill[q] += s.size[o]
        for o in s.fixed: fill[s.pg0[o]] += s.size[o]
        def value():
            v = 0
            for (_, l0, p0, k), (_, l1, p1, _) in zip(base, replay_at(page, s.at)): v += p1 / k + max(0, (p1 - p0) / k + .01) * 60 + l1 / 4000 + max(0, l1 - l0 - 200) / 20
            return v
        def move(o, q):
            a = pg[o]; at[a].discard(o); fill[a] -= s.size[o]; at[q].add(o); fill[q] += s.size[o]; pg[o] = q
            for k in s.lay.obj[o]: page[k] = q
        cur = first = best = value(); keep = dict(pg); t0 = time.time(); n = took = 0; R = set(s.R)
        while time.time() - t0 < secs:
            T = hot * (1 - (time.time() - t0) / secs) ** 2 + 1e-4; u = rnd.randrange(len(s.runs)); run = s.runs[u] & m
            on = collections.defaultdict(list)
            for o in run: on[pg[o]].append(o)
            if len(on) < 2: continue
            a, b = rnd.sample(sorted(on), 2) if rnd.random() < .7 else (rnd.choice(sorted(on)), rnd.choice(s.R))
            if sum(s.size[o] for o in on[a]) > sum(s.size[o] for o in on.get(b, ())) and b in on: a, b = b, a       # the few go to the many
            if b not in R: b = rnd.choice(s.R)
            if a == b: continue
            S = sorted(on[a]); S = S if rnd.random() < .5 else rnd.sample(S, rnd.randint(1, max(1, len(S) // 2))); undo = []
            if sum(s.size[o] for o in S) > 24 << 10: continue
            for o in S: undo.append((o, a)); move(o, b)
            out = [o for o in sorted(at[b]) if o not in run and o not in S]; rnd.shuffle(out)
            for o in out:
                if fill[b] <= PG - 1024: break
                c = a if a in R and fill[a] + s.size[o] <= PG - 1024 else next((q for q in rnd.sample(s.R, len(s.R)) if q != b and fill[q] + s.size[o] <= PG - 1024), None)
                if c is None: break
                undo.append((o, b)); move(o, c)
            ok = fill[b] <= PG - 1024; v = value() if ok else 0; n += 1
            if ok and (v <= cur or rnd.random() < np.exp((cur - v) / T)):
                cur = v; took += 1
                if v < best: best = v; keep = dict(pg)
            else:
                for o, q in reversed(undo): move(o, q)
        print('  seats: %d tries, %d taken, value %.2f -> %.2f, %d of %d functions moved' % (n, took, first, best, sum(keep[o] != s.pg0[o] for o in keep), len(keep)), flush=True)
        return best, keep
    def write(s, keep, dst):
        R = set(s.R); size, key = s.size, s.key; ids = [o for o in range(len(size)) if key[o] < 1 << 30]; m = set(keep); by = collections.defaultdict(list)
        fixed = set(s.fixed)
        for o in ids:
            if o not in m and s.pg0[o] not in R: by[s.pg0[o]].append(o)
        pool = collections.deque(sorted((o for o in ids if o not in m and s.pg0[o] in R and o not in fixed), key=lambda o: (s.pg0[o], key[o])))
        rare = s.at['rare'] // PG; last = max(s.pg0) + 1; seq = []; tail = []
        for q in range(last):
            if q in R:
                l = sorted([o for o in keep if keep[o] == q] + [o for o in fixed if s.pg0[o] == q], key=key.__getitem__); room = PG - sum(map(size.__getitem__, l)); k = 0
                while k < len(pool) and room > 8:
                    if size[pool[k]] <= room: room -= size[pool[k]]; l.append(pool[k]); del pool[k]
                    else: k += 1
                seq += [(q, o) for o in l]
            else: seq += [(q, o) for o in sorted(by[q] + [o for o in keep if keep[o] == q], key=key.__getitem__)]
            if q == s.R[-1]: tail = list(pool); pool.clear()
        names = lambda o: sorted((x for x in s.lay.rankby[o] if x in s.rank), key=s.rank.get)[:1] or s.lay.rankby[o][:1]; tier = {}   # one name an object
        for t, ns in s.old:
            for x in ns: tier.setdefault(x, t)
        T = [t for t, _ in s.old]; out = {t: [] for t in T}
        for q, o in seq:                                                        # a rewritten page belongs to the tier it lies in, the others keep theirs
            t = s.home(q) if q in R else next((tier[x] for x in names(o) if s.rank.get(x) == key[o]), 'rare')
            out[t] += names(o)
        out['rare'] += [x for o in tail for x in names(o)]; have = {x for l in out.values() for x in l}
        live = {x for l in s.lay.rankby for x in l} | {x for a, _ in s.lay.vu for x in s.lay.names[a]}
        for t, ns in s.old: out[t] += [x for x in ns if x in live and x not in have]   # a name ELF does not hold (function now native, dropped by the link)
        #   goes: coldsplit.py kept room for its object, 37 KiB of holes in the pinned tiers of hw-c20
        with open(dst, 'w') as f:
            for t in T: f.write('#tier %s\n' % t + ''.join(x + '\n' for x in dict.fromkeys(out[t])))
        new, at = s.lay.place(dst); off = sum(size[o] for o in keep if new[s.lay.obj[o][0]] != keep[o])
        print('  written: %.0f KiB of %.0f KiB that ran lie on another page than the search had them; tiers %s' % (off / 1024, sum(size[o] for o in keep) / 1024, ', '.join('%s %.2f' % (t, at[t] / PG) for t in T)), flush=True)

def seat1(x): return SEATS.search(*x)

def polish(compose, tier, base, tmp, secs, seed=1):
    """which of the fitted pages are pinned, in the head, first: local search with the replay itself as the judge"""
    rnd = random.Random(seed); T = ('play', 'day', 'night', 'play2')
    def value(t):
        compose(t, tmp); return worth(tmp, base)
    best = value(tier); first = best; t0 = time.time(); tries = 0
    while time.time() - t0 < secs:
        t = copy.deepcopy(tier); tries += 1
        for _ in range(rnd.choice((1, 1, 2))):
            a = rnd.choice([x for x in T if t[x]]); b = rnd.choice(T); q = t[a].pop(rnd.randrange(len(t[a]))); t[b].insert(rnd.randint(0, len(t[b])), q)
        v = value(t)
        if v < best: best, tier = v, t
    compose(tier, tmp); print('  polish: %d tries, value %.2f -> %.2f, pages %s' % (tries, first, best, ', '.join('%s %d' % (x, len(tier[x])) for x in T)))
    return tier

def strays(lay, src, dst, U, n, say=True):
    """order with n pages of strays; the functions moved"""
    was, at = lay.place(src); obj = lambda o: was[lay.obj[o][0]]; size = lambda o: lay.size[o] + 3 & ~3
    free = {q for q in range(at['play2'] // PG + 1, at['game_end'] // PG + 1)}   # not the pinned tiers nor a page they share
    byp = [collections.defaultdict(list) for _ in U]
    for u, b in zip(U, byp):
        for o, x in u[2].items():
            if obj(o) in free: b[obj(o)].append((x, o))
    total = [sum(max(x for x, _ in l) for l in b.values()) + u[3] + at['play2'] / PG for u, b in zip(U, byp)]
    press = [(1.0 if t > 21 else 0.1) for t in total]; moved, room = set(), n * PG - 1024 * n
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
    nx = next(i for i, (_, o) in enumerate(byr) if at['next'] <= obj(o) * PG and i and obj(byr[i - 1][1]) < obj(o) and o not in moved)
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
    objs, rounds, secs, most, tune = opt('--objs'), int(opt('--rounds', 0)), opt('--secs', '120'), int(opt('--strays', 3)), opt('--polish', '600'); begin = opt('--start'); every = '--all' in a
    if every: a.remove('--all')
    elf, src, dst, *paths = a; lay = Layout(elf, objs); of = {k: j for j, g in enumerate(lay.obj) for k in g}
    was, _ = lay.place(src); ng = len(lay.game); vu = {k: was[k] for k in range(ng, len(was))}
    logs = [(os.path.basename(p)[:-4], load_log(p, lay)) for p in paths]; U = []
    for p, segs in logs: U += [('%s#%d' % (p, k), night, *shares(pl, of, vu)) for k, (night, _, pl) in enumerate(segs) if not short(pl)]
    if not U: sys.exit('no play in these logs')
    global G; so = tempfile.mkdtemp() + '/r.so'; subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-w', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'coldreplay.c'), '-o', so], check=True)
    G = (lay, ctypes.CDLL(so), pack(logs)); was1 = cost(lay, src, logs); own = replay_n(*lay.place(src), 1); base = replay_at(*lay.own())   # as ELF is, holes of dropped functions and all
    if [(n, round(a), round(b)) for n, a, b, _ in was1] != [(n, round(a), round(b)) for n, a, b, _ in own]: sys.exit('coldreplay.c and coldreplay.py differ')
    best = None; heavy = {}; idx = {u[0]: k for k, u in enumerate(U)}
    print('%d plays; ms a step now: %s' % (len(U), ', '.join('%s %.2f' % (n, y / k) for n, _, y, k in base)))
    def judge(path, what):
        nonlocal best
        c = cost1(path); bad = [n for (n, _, p0, k), (_, _, p1, _) in zip(base, c) if p1 - p0 > .05 * k] + [n + 'L' for (n, l0, _, _), (_, l1, _, _) in zip(base, c) if l1 - l0 > 400]
        d = {n: (p1 - p0) / k for (n, _, p0, k), (_, _, p1, _) in zip(base, c)}; d.update({n + 'L': l1 - l0 for (n, l0, _, _), (_, l1, _, _) in zip(base, c)})
        t = sum(y / k for _, _, y, k in c); print('%-9s sum over the plays %7.2f -> %7.2f ms a step, load %6.0f -> %6.0f ms, worse (L: load): %s' % (what, sum(y / k for _, _, y, k in base), t, sum(x[1] for x in base), sum(x[1] for x in c), ' '.join(n + ' %+.2f' % d[n] for n in bad) or 'none'), flush=True)
        if not bad and t < sum(y / k for _, _, y, k in base) and (best is None or t < best[0]): best = t, open(path).read(), what, c
        return bad
    tmp = dst + '.try'
    for n in range(1, most + 1):
        if not every and len(U) > 1:
            h = []
            for u, b in zip(U, base):
                strays(lay, src, tmp, [v for v in U if v is not u], n, False); c = next(x for x in cost1(tmp) if x[0] == u[0]); h.append((u[0], b[2] / b[3], c[2] / c[3]))
            print('strays %d, each play left out of the choice: %s' % (n, ', '.join('%s %.2f -> %.2f' % x for x in h)), flush=True)
            if sum(x[2] - x[1] for x in h) > 0: print('  not taken'); break
        if strays(lay, src, tmp, U, n): judge(tmp, 'strays %d' % n)
    if every:
        global SEATS; run = lambda pl, ld: {o: max(pl.get(o, 0), ld.get(o, 0)) for o in {**pl, **ld}}
        W = [(n, None, run(shares(pl, of, vu)[0], shares(ld, of, vu)[0] if len(ld[0]) else {})) for (p, segs) in logs for n, ld, pl in [('', l, q) for _, l, q in segs if not short(q)]]
        at = begin or src
        for k, share in enumerate((.4, .2, .2, .05, .05, .05, .05)):            # a search takes up the order the last one wrote: some KiB land beside their page
            if k > 2 and not bad: break                                         # the short rounds only repair
            SEATS = Seats(lay, at, W)
            with multiprocessing.get_context('fork').Pool(3) as pool: found = pool.map(seat1, [(base, float(tune) * share, 3 * k + x) for x in range(3)])
            SEATS.write(min(found, key=lambda x: x[0])[1], tmp); bad = judge(tmp, 'seats %d' % (k + 1)); at = dst + '.seats%d' % (k + 1); os.replace(tmp, at)   # kept: a start for another run
    for r in range(rounds if every else 0):
        w = ['--weight', ','.join('%s=%g' % x for x in heavy.items())] if heavy else []; o = io.StringIO()
        with contextlib.redirect_stdout(o): compose, tier = fit([elf, src, tmp, '--objs', objs, '--secs', secs, '--loads', '0.3', *w, *paths])
        judge(tmp, 'fit %d' % (r + 1)); polish(compose, tier, base, tmp, float(tune), r)
        bad = judge(tmp, 'polished %d' % (r + 1))
        if not bad: break
        for n in bad: heavy[n] = heavy.get(n, .3 if n[-1] == 'L' else 1) * 2
    if os.path.exists(tmp): os.remove(tmp)
    if not best: print('no candidate without a stage that gets worse: nothing written'); sys.exit(1)
    open(dst, 'w').write(best[1]); print('%s -> %s' % (best[2], dst))
    for (n, l0, p0, k), (_, l1, p1, _) in zip(base, best[3]): print('  %-10s %-5s load %5.0f -> %5.0f ms   play %6.2f -> %6.2f ms a step' % (n, 'night' if U[idx[n]][1] else 'day', l0, l1, p0 / k, p1 / k))

if __name__ == '__main__': main()
