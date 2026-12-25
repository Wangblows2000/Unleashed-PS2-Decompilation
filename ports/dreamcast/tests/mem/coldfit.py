#!/usr/bin/env python3
"""Cold code order from block logs: the functions every play runs, set on 64 KiB pages so that no stage needs more pages than there are frames.

usage: coldfit.py ELF ORDER_IN ORDER_OUT --objs TABLE LOG.blk [OTHER.elf:LOG.blk ..] [--keep N] [--secs S] [--seeds N] [--leave UNIT[,UNIT]] [--weight UNIT=W[,UNIT=W]] [--loads W]
  ELF, TABLE, LOG.blk   as for coldreplay.py
  --keep    pages a stage may need before it costs (default 21: 25 frames, less some room for code no log saw)
  --loads   the 12 s before each play start count as a play LOG#KL with weight W (default 0: not at all): stage init runs 700-1100 KiB of other code
  --weight  a play counts W times (default 1): coldrepack.py raises it for a play the replay shows worse
  --leave   leave these plays (LOG#K) out: test on a stage the order has not seen
coldall.py asks which stages need a function in every update and puts equal sets side by side; what runs in every tenth update then stays spread
over many pages (mission 105: 43 pages, 16 of them with less than 1.7 KB of code that runs). Here a function counts by the share of a play's 500 ms
windows that run it, a page by its most frequent function, a stage by the sum over its pages, overlay and VU1 pages included; tests/mem/coldfit.c
swaps functions between pages (simulated annealing) until the sums over --keep are as small as they get. Then the pages are ranked:
both kinds of stage -> play, day, night, the rest play2 and, past the VRAM head, next. What no play runs keeps its tier and order."""
import sys, os, collections, subprocess, tempfile
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import read_order
from coldreplay import Layout, load_log, PG, HEAD
HERE = os.path.dirname(os.path.abspath(__file__))

def shares(seg, of, vu_page, win=500):
    """{object: share of the windows that run it}, pages the overlays and the VU1 microcode need on average"""
    ms, u = seg; w = (ms - ms[0]) // win; n = int(w.max()) + 1; obj, other = {}, {}
    for f, k in np.unique(np.stack([u, w]), axis=1).T.tolist():
        if f < 0: other.setdefault(('o', f), set()).add(k)
        elif f in of: obj.setdefault(of[f], set()).add(k)
        else: other.setdefault(('v', vu_page.get(f)), set()).add(k)
    return {o: len(s) / n for o, s in obj.items()}, sum(len(s) for s in other.values()) / n

def fit(a):
    """main(); returns compose(tier, dst): writes the order for {tier: pages in rank order}, and the tiers it chose"""
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, keep, secs, seeds, leave = opt('--objs'), int(opt('--keep', 21)), opt('--secs', '120'), int(opt('--seeds', 2)), set((opt('--leave') or '').split(','))
    heavy = dict(x.split('=') for x in (opt('--weight') or '').split(',') if x)
    loads = float(opt('--loads', 0))
    elf, src, dst, *logs = a; lay = Layout(elf, objs); ng = len(lay.game); of = {k: j for j, g in enumerate(lay.obj) for k in g}
    was, at0 = lay.place(src); vu_page = {k: was[k] for k in range(ng, len(was))}; U = []
    for p in logs:
        for k, (night, ld, pl) in enumerate(load_log(p, lay)):
            n = '%s#%d' % (os.path.basename(p)[:-4], k)
            if len(pl[0]) and pl[0][-1] - pl[0][0] >= 5000 and n not in leave:
                U.append((n, night, *shares(pl, of, vu_page)))
                if loads and len(ld[0]): U.append((n + 'L', night, *shares(ld, of, vu_page)))
    run = sorted({o for u in U for o in u[2]}, key=lambda o: was[lay.obj[o][0]] * 1e6 + lay.obj[o][0]); size = lambda o: lay.size[o] + 3 & ~3
    big = [o for o in run if size(o) > PG]; run = [o for o in run if o not in big]
    np_ = -(-sum(map(size, run)) // (PG - 700)); page, start = [], [0] * np_
    for o in sorted(run, key=lambda o: -size(o)):                              # first fit from the page it lies on now
        w = min(was[lay.obj[o][0]], np_ - 1); q = next(q for q in sorted(range(np_), key=lambda q: abs(q - w)) if start[q] + size(o) <= PG); start[q] += size(o); page.append((o, q))
    page = dict(page); best = None
    print('%d plays (%d night), %d objects run, %.0f KiB: %d pages' % (len(U), sum(bool(u[1]) for u in U), len(run), sum(map(size, run)) / 1024, np_))
    with tempfile.TemporaryDirectory() as t:
        exe = os.path.join(t, 'coldfit'); subprocess.run(['gcc', '-O3', '-march=native', '-w', os.path.join(HERE, 'coldfit.c'), '-o', exe, '-lm'], check=True)
        with open(t + '/in', 'w') as f:
            f.write('%d %d %d %d\n' % (len(run), np_, len(U), keep))
            for o in run: f.write('%d %d %s\n' % (size(o), page[o], ' '.join(str(min(255, int(np.ceil(255 * u[2].get(o, 0))))) for u in U)))
            for u in U: f.write('%d %d\n' % (u[3] * 256, 256 * float(heavy.get(u[0], loads if u[0][-1] == 'L' else 1))))
        P = [subprocess.Popen([exe, t + '/in', '%s/o%d' % (t, k), secs, str(k)], stdout=subprocess.PIPE, text=True) for k in range(seeds)]
        for k, q in enumerate(P):
            s = q.communicate()[0]; c = float(s.split('end ')[1].split(',')[0]); print('seed %d: %s' % (k, s.strip().replace('\n', '; ')))
            if best is None or c < best[0]: best = c, dict(zip(run, map(int, open('%s/o%d' % (t, k)))))
    page = best[1]
    def need(u, pg):
        m = collections.defaultdict(float)
        for o, x in u[2].items(): m[pg(o)] = max(m[pg(o)], x)
        return m
    now = lambda o: was[lay.obj[o][0]]; new = lambda o: page.get(o, 'big%d' % o)
    for u in U: x, y = need(u, now), need(u, new); print('  %-10s %-5s pages at all %2d -> %2d, on average %4.1f -> %4.1f (overlay and VU1 %.1f)' % (u[0], 'night' if u[1] else 'day', len(x), len(y), sum(x.values()) + u[3], sum(y.values()) + u[3], u[3]))
    N = [need(u, new) for u in U]; D = [i for i, u in enumerate(U) if not u[1] and u[0][-1] != 'L']; G = [i for i, u in enumerate(U) if u[1] and u[0][-1] != 'L']
    mean = lambda q, k: sum(N[i][q] for i in k) / max(1, len(k)); tier = {'play': [], 'day': [], 'night': [], 'play2': []}
    for q in range(np_):
        d, n = mean(q, D), mean(q, G); tier['play' if min(d, n) >= .6 else 'day' if d >= .6 else 'night' if n >= .6 else 'play2'].append((-(d + n), q))
    tier = {t: [q for _, q in sorted(l)] for t, l in tier.items()}
    rank = {}; old = read_order(src)
    for _, ns in old:
        for n in ns: rank.setdefault(n, len(rank))
    names = lambda o: sorted((n for n in lay.rankby[o] if n in rank), key=rank.get) or lay.rankby[o][:1]
    lead = {o: min((rank.get(n, 1 << 30) for n in lay.rankby[o]), default=1 << 30) for o in run}
    block = {q: [n for o in sorted((o for o in run if page[o] == q), key=lambda o: (-(size(o) >> 9), lead[o])) for n in names(o)] for q in range(np_)}
    gone = {n for o in run for n in names(o)}; keepers = collections.OrderedDict((t, [n for n in ns if n not in gone]) for t, ns in old if t)
    left = [n for t in ('play', 'day', 'night') for n in keepers[t]]            # in a pinned tier, but no play here runs it
    byname = {n: o for o in range(len(lay.obj)) for n in lay.rankby[o]}; b = lambda ns: sum(size(o) for o in {byname[n] for n in ns if n in byname})
    full = {q: b(l) for q, l in block.items()}; fixed = sum(b(keepers[t]) for t in ('pt', 'menu', 'load'))
    def compose(tier, dst):
        out = collections.OrderedDict((t, list(ns)) for t, ns in keepers.items()); at = {t: [n for q in tier[t] for n in block[q]] for t in tier}
        for t in ('play', 'day', 'night'): out[t] = at[t]
        room = int((HEAD - 0.4) * PG) - fixed - sum(full[q] for t in ('play', 'day', 'night') for q in tier[t]); p2, rest = [], []
        for q in tier['play2']:
            if not rest and full[q] <= room: room -= full[q]; p2 += block[q]
            else: rest += block[q]
        out['next'] = rest + left + out['play2'] + out['next']; out['play2'] = p2
        with open(dst, 'w') as f:
            for t, ns in out.items(): f.write('#tier %s\n' % t + ''.join(x + '\n' for x in dict.fromkeys(ns)))
    compose(tier, dst)
    print('pages: ' + ', '.join('%s %d' % (t, len(l)) for t, l in tier.items()) + '; %.0f KiB of the old pinned tiers run in no play here -> next' % (b(left) / 1024))
    return compose, tier

if __name__ == '__main__': fit(sys.argv[1:])
